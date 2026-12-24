#pragma once

#include "chooser/panels.h"
#include "chooser/typeface.h"
#include "snowdrop/title_art.h"

#include <SDL3/SDL_render.h>

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace sparks::chooser {

/// A game as the stage shows it. Without art its panel is a plain tile.
struct Shown {
  std::string_view name;
  std::optional<snowdrop::LoadedArt> art;
  float focus_x = 0.5F;
  float focus_y = 0.5F;
};

/// A piece of the line that says what the buttons do: a square picture, or words when there is none.
struct Hint {
  std::span<const std::uint32_t> picture;
  std::string_view words;
};

/// Draws the games' panels and the band below them. Pictures are drawn with their colours times their alpha.
class Stage {
public:
  /// `renderer` and `games` outlive this.
  Stage(SDL_Renderer *renderer, std::span<const Shown> games);

  /// `band` is how much of the band shows, from 0 to 1.
  void draw(const Panels &panels, std::span<const Hint> hints, float band);

private:
  struct DestroyTexture {
    void operator()(SDL_Texture *texture) const;
  };
  using Texture = std::unique_ptr<SDL_Texture, DestroyTexture>;

  struct Tile {
    Texture colour;
    Texture grey;
  };
  /// The visible part of a wordmark within its picture.
  struct Bounds {
    float x = 0;
    float y = 0;
    float width = 0;
    float height = 0;
  };
  struct Game {
    const Shown *shown = nullptr;
    Tile scene;
    snowdrop::Picture wordmark_picture;
    Bounds wordmark_bounds;
    Tile wordmark;
    float wordmark_scale = 0;
  };

  void fit(const Panels &panels);
  void draw_panel(const Panels &panels, std::size_t index);
  void draw_seam(const Panel &left);
  void draw_band(const Panels &panels, std::span<const Hint> hints, float share);
  void draw_hints(std::span<const Hint> hints, float share);

  [[nodiscard]] Texture make_texture(const snowdrop::Picture &picture) const;
  [[nodiscard]] Tile make_tile(const snowdrop::Picture &picture) const;
  static Bounds bounds_of(const snowdrop::Picture &picture);
  /// The texture of a line of text, white; null without a typeface.
  SDL_Texture *words(std::string_view text, std::uint32_t size);
  SDL_Texture *button(std::span<const std::uint32_t> picture);

  /// What of `where` lies within the panel.
  void draw_within(const Panel &panel, SDL_Texture *texture, const SDL_FRect &where, float brightness, float alpha);
  void draw_picture(SDL_Texture *texture, const SDL_FRect &where, float brightness, float alpha);
  void draw_shape(SDL_Texture *texture, std::span<const SDL_Vertex> corners);

  SDL_Renderer *renderer_;
  std::vector<Game> games_;
  std::optional<Typeface> typeface_;
  std::map<std::pair<std::string, std::uint32_t>, Texture, std::less<>> words_;
  std::map<const std::uint32_t *, Texture> buttons_;
  float width_ = 0;
  float height_ = 0;
};

} // namespace sparks::chooser
