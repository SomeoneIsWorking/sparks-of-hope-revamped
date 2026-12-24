#include "chooser/stage.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace sparks::chooser {

namespace {

inline constexpr std::size_t kTexel = 4;
inline constexpr std::size_t kAlpha = 3;

/// All of these are shares of the window's height.
inline constexpr float kBandHeight = 0.16F;
inline constexpr float kNameSize = 0.044F;
inline constexpr float kNameTop = 0.875F;
inline constexpr float kHintSize = 0.032F;
inline constexpr float kHintTop = 0.94F;
inline constexpr float kHintGap = 0.012F;
inline constexpr float kWordmarkHeight = 0.24F;
inline constexpr float kWordmarkMiddle = 0.7F;
inline constexpr float kSeamWidth = 0.007F;

/// How much of the clear width between the seams a wordmark takes.
inline constexpr float kWordmarkShare = 0.9F;
inline constexpr float kGreyBrightness = 0.55F;
inline constexpr float kQuietName = 0.55F;
inline constexpr float kBandDark = 0.86F;
inline constexpr SDL_FColor kPlainTile{0.10F, 0.12F, 0.18F, 1};
/// SDL's own renderer, for hosts without a graphics driver, leaves out larger triangles.
inline constexpr float kMostArea = 150'000;
/// An alpha that counts as part of a wordmark and not of its glow.
inline constexpr std::uint8_t kSolid = 200;

/// The colour of a picture drawn with this brightness and alpha.
SDL_FColor tint(float brightness, float alpha) {
  return {brightness * alpha, brightness * alpha, brightness * alpha, alpha};
}

std::uint8_t scaled(std::uint8_t value, std::uint8_t by) {
  return static_cast<std::uint8_t>((value * by + 127) / 255);
}

/// The same picture without its colours.
snowdrop::Picture greyed(snowdrop::Picture picture) {
  for (std::size_t at = 0; at < picture.texels.size(); at += kTexel) {
    std::uint8_t *texel = picture.texels.data() + at;
    const auto light = static_cast<std::uint8_t>((texel[0] * 54 + texel[1] * 183 + texel[2] * 19) / 256);
    std::fill_n(texel, kAlpha, light);
  }
  return picture;
}

/// Half as wide and high, each texel the mean of four. The colours count by their alpha.
snowdrop::Picture halved(const snowdrop::Picture &picture) {
  snowdrop::Picture half{.width = picture.width / 2, .height = picture.height / 2, .texels = {}};
  half.texels.resize(std::size_t{half.width} * half.height * kTexel);
  const std::size_t row_bytes = std::size_t{picture.width} * kTexel;
  for (std::size_t y = 0; y < half.height; ++y) {
    for (std::size_t x = 0; x < half.width; ++x) {
      const std::uint8_t *from = picture.texels.data() + (y * 2 * row_bytes) + (x * 2 * kTexel);
      const std::array corners{from, from + kTexel, from + row_bytes, from + row_bytes + kTexel};
      unsigned alpha = 0;
      std::array<unsigned, kAlpha> colour{};
      for (const std::uint8_t *corner : corners) {
        alpha += corner[kAlpha];
        for (std::size_t part = 0; part < kAlpha; ++part) {
          colour[part] += static_cast<unsigned>(corner[part]) * corner[kAlpha];
        }
      }
      std::uint8_t *to = half.texels.data() + (((y * half.width) + x) * kTexel);
      for (std::size_t part = 0; part < kAlpha; ++part) {
        to[part] = static_cast<std::uint8_t>(alpha == 0 ? 0 : colour[part] / alpha);
      }
      to[kAlpha] = static_cast<std::uint8_t>(alpha / corners.size());
    }
  }
  return half;
}

/// Cuts a shape with straight sides along one seam and keeps what is on the wanted side.
std::vector<SDL_FPoint>
cut_along(const std::vector<SDL_FPoint> &shape, float top, float foot, float height, bool keep_right) {
  const auto inside = [&](const SDL_FPoint &point) {
    const float distance = point.x - std::lerp(top, foot, point.y / height);
    return keep_right ? distance : -distance;
  };
  std::vector<SDL_FPoint> kept;
  for (std::size_t index = 0; index < shape.size(); ++index) {
    const SDL_FPoint &from = shape[index];
    const SDL_FPoint &to = shape[(index + 1) % shape.size()];
    const float from_side = inside(from);
    const float to_side = inside(to);
    if (from_side >= 0) {
      kept.push_back(from);
    }
    if ((from_side >= 0) != (to_side >= 0)) {
      const float share = from_side / (from_side - to_side);
      kept.push_back({std::lerp(from.x, to.x, share), std::lerp(from.y, to.y, share)});
    }
  }
  return kept;
}

} // namespace

void Stage::DestroyTexture::operator()(SDL_Texture *texture) const {
  SDL_DestroyTexture(texture);
}

Stage::Stage(SDL_Renderer *renderer, std::span<const Shown> games) : renderer_(renderer) {
  for (const Shown &shown : games) {
    Game game{.shown = &shown, .scene = {}, .wordmark_picture = {}, .wordmark_bounds = {}, .wordmark = {}};
    if (shown.art) {
      game.scene = make_tile(shown.art->scene);
      game.wordmark_bounds = bounds_of(shown.art->wordmark);
      if (!typeface_) {
        typeface_.emplace(shown.art->typeface);
      }
    }
    games_.push_back(std::move(game));
  }
}

Stage::Texture Stage::make_texture(const snowdrop::Picture &picture) const {
  std::vector<std::uint8_t> texels = picture.texels;
  for (std::size_t at = 0; at < texels.size(); at += kTexel) {
    for (std::size_t part = 0; part < kAlpha; ++part) {
      texels[at + part] = scaled(texels[at + part], texels[at + kAlpha]);
    }
  }
  Texture texture(SDL_CreateTexture(renderer_,
                                    SDL_PIXELFORMAT_RGBA32,
                                    SDL_TEXTUREACCESS_STATIC,
                                    static_cast<int>(picture.width),
                                    static_cast<int>(picture.height)));
  if (texture == nullptr ||
      !SDL_UpdateTexture(
          texture.get(), nullptr, texels.data(), static_cast<int>(std::size_t{picture.width} * kTexel))) {
    throw std::runtime_error(std::string("a picture of the choice of games cannot be made: ") + SDL_GetError());
  }
  SDL_SetTextureBlendMode(texture.get(), SDL_BLENDMODE_BLEND_PREMULTIPLIED);
  SDL_SetTextureScaleMode(texture.get(), SDL_SCALEMODE_LINEAR);
  return texture;
}

Stage::Tile Stage::make_tile(const snowdrop::Picture &picture) const {
  return {.colour = make_texture(picture), .grey = make_texture(greyed(picture))};
}

Stage::Bounds Stage::bounds_of(const snowdrop::Picture &picture) {
  std::uint32_t left = picture.width;
  std::uint32_t top = picture.height;
  std::uint32_t right = 0;
  std::uint32_t foot = 0;
  for (std::uint32_t y = 0; y < picture.height; ++y) {
    for (std::uint32_t x = 0; x < picture.width; ++x) {
      if (picture.texels[(((std::size_t{y} * picture.width) + x) * kTexel) + kAlpha] >= kSolid) {
        left = std::min(left, x);
        right = std::max(right, x + 1);
        top = std::min(top, y);
        foot = std::max(foot, y + 1);
      }
    }
  }
  if (right <= left) {
    throw std::runtime_error("a game's wordmark is empty");
  }
  return {.x = static_cast<float>(left),
          .y = static_cast<float>(top),
          .width = static_cast<float>(right - left),
          .height = static_cast<float>(foot - top)};
}

void Stage::fit(const Panels &panels) {
  int width = 0;
  int height = 0;
  SDL_GetCurrentRenderOutputSize(renderer_, &width, &height);
  if (width_ == static_cast<float>(width) && height_ == static_cast<float>(height)) {
    return;
  }
  width_ = static_cast<float>(width);
  height_ = static_cast<float>(height);
  words_.clear();
  for (Game &game : games_) {
    const std::optional<snowdrop::LoadedArt> &art = game.shown->art;
    if (!art) {
      continue;
    }
    const Bounds &bounds = game.wordmark_bounds;
    game.wordmark_scale =
        std::min(panels.narrow_clear() * kWordmarkShare / bounds.width, height_ * kWordmarkHeight / bounds.height);
    // Drawing takes four texels for a pixel, so a picture more than twice too large would flicker.
    snowdrop::Picture picture = art->wordmark;
    float scale = game.wordmark_scale;
    while (scale < 0.5F) {
      picture = halved(picture);
      scale *= 2;
    }
    game.wordmark = make_tile(picture);
  }
}

void Stage::draw(const Panels &panels, std::span<const Hint> hints, float band) {
  fit(panels);
  SDL_SetRenderDrawColor(renderer_, 0, 0, 0, SDL_ALPHA_OPAQUE);
  SDL_RenderClear(renderer_);
  for (std::size_t index = 0; index < games_.size(); ++index) {
    draw_panel(panels, index);
  }
  for (std::size_t index = 0; index + 1 < games_.size(); ++index) {
    draw_seam(panels.panel(index));
  }
  if (band > 0) {
    draw_band(panels, hints, band);
  }
}

void Stage::draw_panel(const Panels &panels, std::size_t index) {
  const Game &game = games_[index];
  const Panel panel = panels.panel(index);
  const float left = std::min(panel.left_top, panel.left_foot);
  const float cover = std::max(panel.right_top, panel.right_foot) - left;
  if (!game.shown->art) {
    const std::array corners{
        SDL_Vertex{.position = {panel.left_top, 0}, .color = kPlainTile, .tex_coord = {}},
        SDL_Vertex{.position = {panel.right_top, 0}, .color = kPlainTile, .tex_coord = {}},
        SDL_Vertex{.position = {panel.right_foot, height_}, .color = kPlainTile, .tex_coord = {}},
        SDL_Vertex{.position = {panel.left_foot, height_}, .color = kPlainTile, .tex_coord = {}},
    };
    draw_shape(nullptr, corners);
    return;
  }
  const float lit = panels.lit(index);
  const auto draw_both = [&](const Tile &tile, const SDL_FRect &where, float grey_brightness) {
    draw_within(panel, tile.grey.get(), where, grey_brightness, 1);
    draw_within(panel, tile.colour.get(), where, 1, lit);
  };
  // The size that covers a chosen panel, and more only while that one opens to the whole window.
  const snowdrop::Picture &scene = game.shown->art->scene;
  const auto scene_width = static_cast<float>(scene.width);
  const auto scene_height = static_cast<float>(scene.height);
  const float scale = std::max(std::max(cover, panels.widest_cover()) / scene_width, height_ / scene_height);
  const SDL_FRect where{
      std::clamp(
          left + (cover / 2) - (game.shown->focus_x * scene_width * scale), left + cover - (scene_width * scale), left),
      std::clamp((height_ / 2) - (game.shown->focus_y * scene_height * scale), height_ - (scene_height * scale), 0.0F),
      scene_width * scale,
      scene_height * scale};
  draw_both(game.scene, where, kGreyBrightness);

  const Bounds &bounds = game.wordmark_bounds;
  const float size = game.wordmark_scale;
  const float middle =
      std::lerp(panel.left_top + panel.right_top, panel.left_foot + panel.right_foot, kWordmarkMiddle) / 2;
  const snowdrop::Picture &wordmark = game.shown->art->wordmark;
  draw_both(game.wordmark,
            {middle - ((bounds.x + (bounds.width / 2)) * size),
             (height_ * kWordmarkMiddle) - ((bounds.y + (bounds.height / 2)) * size),
             static_cast<float>(wordmark.width) * size,
             static_cast<float>(wordmark.height) * size},
            kGreyBrightness);
}

void Stage::draw_within(
    const Panel &panel, SDL_Texture *texture, const SDL_FRect &where, float brightness, float alpha) {
  if (alpha <= 0) {
    return;
  }
  const float left = std::max(where.x, 0.0F);
  const float right = std::min(where.x + where.w, width_);
  const float top = std::max(where.y, 0.0F);
  const float foot = std::min(where.y + where.h, height_);
  if (left >= right || top >= foot) {
    return;
  }
  const int slices = static_cast<int>((right - left) * (foot - top) / kMostArea) + 1;
  const auto edge = [&](int slice) {
    return std::round(std::lerp(top, foot, static_cast<float>(slice) / static_cast<float>(slices)));
  };
  for (int slice = 0; slice < slices; ++slice) {
    const float from = edge(slice);
    const float to = edge(slice + 1);
    std::vector<SDL_FPoint> shape{{left, from}, {right, from}, {right, to}, {left, to}};
    shape = cut_along(shape, panel.left_top, panel.left_foot, height_, true);
    shape = cut_along(shape, panel.right_top, panel.right_foot, height_, false);
    std::vector<SDL_Vertex> corners;
    corners.reserve(shape.size());
    for (const SDL_FPoint &point : shape) {
      corners.push_back({.position = point,
                         .color = tint(brightness, alpha),
                         .tex_coord = {(point.x - where.x) / where.w, (point.y - where.y) / where.h}});
    }
    draw_shape(texture, corners);
  }
}

void Stage::draw_shape(SDL_Texture *texture, std::span<const SDL_Vertex> corners) {
  std::vector<int> order;
  for (int corner = 2; corner < static_cast<int>(corners.size()); ++corner) {
    order.insert(order.end(), {0, corner - 1, corner});
  }
  if (!order.empty()) {
    SDL_RenderGeometry(renderer_,
                       texture,
                       corners.data(),
                       static_cast<int>(corners.size()),
                       order.data(),
                       static_cast<int>(order.size()));
  }
}

void Stage::draw_seam(const Panel &left) {
  const float half = std::max(height_ * kSeamWidth / 2, 1.0F);
  constexpr float kSoft = 1.5F;
  struct Edge {
    float at;
    float alpha;
  };
  const std::array edges{Edge{.at = -half - kSoft, .alpha = 0},
                         Edge{.at = -half, .alpha = 1},
                         Edge{.at = half, .alpha = 1},
                         Edge{.at = half + kSoft, .alpha = 0}};
  SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND_PREMULTIPLIED);
  for (std::size_t index = 0; index + 1 < edges.size(); ++index) {
    const Edge &from = edges[index];
    const Edge &to = edges[index + 1];
    const std::array corners{
        SDL_Vertex{.position = {left.right_top + from.at, 0}, .color = tint(1, from.alpha), .tex_coord = {}},
        SDL_Vertex{.position = {left.right_top + to.at, 0}, .color = tint(1, to.alpha), .tex_coord = {}},
        SDL_Vertex{.position = {left.right_foot + to.at, height_}, .color = tint(1, to.alpha), .tex_coord = {}},
        SDL_Vertex{.position = {left.right_foot + from.at, height_}, .color = tint(1, from.alpha), .tex_coord = {}},
    };
    draw_shape(nullptr, corners);
  }
}

void Stage::draw_picture(SDL_Texture *texture, const SDL_FRect &where, float brightness, float alpha) {
  SDL_SetTextureColorModFloat(texture, brightness * alpha, brightness * alpha, brightness * alpha);
  SDL_SetTextureAlphaModFloat(texture, alpha);
  SDL_RenderTexture(renderer_, texture, nullptr, &where);
}

void Stage::draw_band(const Panels &panels, std::span<const Hint> hints, float share) {
  SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND_PREMULTIPLIED);
  SDL_SetRenderDrawColorFloat(renderer_, 0, 0, 0, kBandDark * share);
  const SDL_FRect band{0, height_ * (1 - kBandHeight), width_, height_ * kBandHeight};
  SDL_RenderFillRect(renderer_, &band);
  const auto name_size = static_cast<std::uint32_t>(height_ * kNameSize);
  for (std::size_t index = 0; index < games_.size(); ++index) {
    SDL_Texture *name = words(games_[index].shown->name, name_size);
    if (name == nullptr) {
      continue;
    }
    const Panel panel = panels.panel(index);
    const float middle = std::lerp(panel.left_top + panel.right_top, panel.left_foot + panel.right_foot, kNameTop) / 2;
    draw_picture(name,
                 {std::round(middle - (static_cast<float>(name->w) / 2)),
                  std::round(height_ * kNameTop) - (static_cast<float>(name->h) / 4),
                  static_cast<float>(name->w),
                  static_cast<float>(name->h)},
                 std::lerp(kQuietName, 1.0F, panels.lit(index)),
                 share);
  }
  draw_hints(hints, share);
}

void Stage::draw_hints(std::span<const Hint> hints, float share) {
  const auto size = static_cast<std::uint32_t>(height_ * kHintSize);
  struct Placed {
    SDL_Texture *texture;
    float width;
  };
  std::vector<Placed> line;
  float width = 0;
  for (const Hint &hint : hints) {
    SDL_Texture *texture = hint.picture.empty() ? words(hint.words, size) : button(hint.picture);
    if (texture == nullptr) {
      return;
    }
    line.push_back({.texture = texture,
                    .width = hint.picture.empty() ? static_cast<float>(texture->w) : static_cast<float>(size)});
    width += line.back().width + (height_ * kHintGap);
  }
  float x = std::round((width_ - width) / 2);
  for (const Placed &placed : line) {
    draw_picture(
        placed.texture, {x, std::round(height_ * kHintTop), placed.width, static_cast<float>(size)}, 0.85F, share);
    x += std::round(placed.width + (height_ * kHintGap));
  }
}

SDL_Texture *Stage::words(std::string_view text, std::uint32_t size) {
  if (!typeface_) {
    return nullptr;
  }
  Texture &texture = words_[{std::string(text), size}];
  if (texture == nullptr) {
    texture = make_texture(typeface_->line(text, size));
  }
  return texture.get();
}

SDL_Texture *Stage::button(std::span<const std::uint32_t> picture) {
  Texture &texture = buttons_[picture.data()];
  if (texture == nullptr) {
    const auto *bytes = reinterpret_cast<const std::uint8_t *>(picture.data());
    const auto side = static_cast<std::uint32_t>(std::lround(std::sqrt(static_cast<float>(picture.size()))));
    texture =
        make_texture(halved({.width = side, .height = side, .texels = {bytes, bytes + (picture.size() * kTexel)}}));
  }
  return texture.get();
}

} // namespace sparks::chooser
