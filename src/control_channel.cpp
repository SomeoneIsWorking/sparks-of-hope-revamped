#include "control_channel.h"

#include <lucent/log.h>

#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>
#include <stdexcept>

namespace sparks {

namespace {

using switchport::input::ControllerState;

struct NamedButton {
  std::string_view name;
  std::uint64_t bit;
};

constexpr std::array<NamedButton, 16> kButtons = {{{"a", switchport::input::kA},
                                                   {"b", switchport::input::kB},
                                                   {"x", switchport::input::kX},
                                                   {"y", switchport::input::kY},
                                                   {"l", switchport::input::kL},
                                                   {"r", switchport::input::kR},
                                                   {"zl", switchport::input::kZL},
                                                   {"zr", switchport::input::kZR},
                                                   {"plus", switchport::input::kPlus},
                                                   {"minus", switchport::input::kMinus},
                                                   {"left", switchport::input::kLeft},
                                                   {"up", switchport::input::kUp},
                                                   {"right", switchport::input::kRight},
                                                   {"down", switchport::input::kDown},
                                                   {"stickl", switchport::input::kStickL},
                                                   {"stickr", switchport::input::kStickR}}};

std::int32_t axis(std::string_view text) {
  float value = 0;
  std::from_chars(text.data(), text.data() + text.size(), value);
  return static_cast<std::int32_t>(std::lround(std::clamp(value, -1.0F, 1.0F) * switchport::input::kStickRange));
}

/// "a=1&lx=0.5": the buttons and stick positions held from now on.
ControllerState parse_controller(std::string_view query) {
  ControllerState state{.connected = true};
  std::vector<lucent::http::FormField> fields;
  std::string error;
  lucent::http::parse_form_urlencoded(query, fields, error);
  for (const auto &field : fields) {
    for (const NamedButton &button : kButtons) {
      state.buttons |= field.name == button.name ? button.bit : 0;
    }
    if (field.name == "lx") {
      state.left.x = axis(field.value);
    } else if (field.name == "ly") {
      state.left.y = axis(field.value);
    } else if (field.name == "rx") {
      state.right.x = axis(field.value);
    } else if (field.name == "ry") {
      state.right.y = axis(field.value);
    }
  }
  return state;
}

/// A 32-bit BMP: the simplest file every viewer opens.
std::string write_bitmap(const switchport::nvn::Frame &frame) {
  constexpr std::uint32_t kHeaderBytes = 54;
  std::string file(kHeaderBytes + frame.pixels.size(), '\0');
  // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): place, value, width
  const auto put = [&file](std::size_t at, std::uint32_t value, std::size_t bytes) {
    for (std::size_t i = 0; i < bytes; ++i) {
      file[at + i] = static_cast<char>(value >> (8 * i));
    }
  };
  file[0] = 'B';
  file[1] = 'M';
  put(2, static_cast<std::uint32_t>(file.size()), 4);
  put(10, kHeaderBytes, 4);
  put(14, 40, 4);
  put(18, frame.width, 4);
  put(22, 0U - frame.height, 4);
  put(26, 1, 2);
  put(28, 32, 2);
  for (std::size_t i = 0; i < frame.pixels.size(); i += 4) {
    const std::uint8_t *pixel = frame.pixels.data() + i;
    put(kHeaderBytes + i, std::uint32_t{pixel[2]} | std::uint32_t{pixel[1]} << 8U | std::uint32_t{pixel[0]} << 16U, 4);
  }
  return file;
}

/// "at=10d07aae00&before=ebc269bd9e819d14&layer=1": a texture's place in the game's memory, the shader before whose
/// first use it is read, and the layer; only the first is needed. All in hexadecimal.
switchport::nvn::TextureRequest parse_texture(std::string_view query) {
  std::vector<lucent::http::FormField> fields;
  std::string error;
  lucent::http::parse_form_urlencoded(query, fields, error);
  switchport::nvn::TextureRequest request;
  for (const auto &field : fields) {
    const auto read = [&text = field.value](auto &value) {
      std::from_chars(text.data(), text.data() + text.size(), value, 16);
    };
    if (field.name == "at") {
      read(request.storage);
    } else if (field.name == "before") {
      read(request.before_shader);
    } else if (field.name == "layer") {
      read(request.layer);
    }
  }
  return request;
}

/// "at=ffff8001029bad00&bytes=100": a stretch of the graphics card's memory, in hexadecimal.
std::pair<std::uint64_t, std::size_t> parse_memory(std::string_view query) {
  std::vector<lucent::http::FormField> fields;
  std::string error;
  lucent::http::parse_form_urlencoded(query, fields, error);
  std::pair<std::uint64_t, std::size_t> range;
  for (const auto &field : fields) {
    auto &value = field.name == "at" ? range.first : range.second;
    std::from_chars(field.value.data(), field.value.data() + field.value.size(), value, 16);
  }
  return range;
}

/// A line with the width, the height and the Vulkan format, then the texels.
std::string write_raw(const switchport::nvn::RawPicture &picture) {
  std::string file = std::format("{} {} {}\n", picture.width, picture.height, picture.format);
  file.append(picture.bytes.begin(), picture.bytes.end());
  return file;
}

} // namespace

ControlChannel::ControlChannel(std::uint16_t port,
                               switchport::Game &game,
                               ScriptedController &controller,
                               TitlePart &title,
                               switchport::input::VirtualPad *pad,
                               Updates *updates)
    : game_(game), controller_(controller), title_(title), pad_(pad), updates_(updates),
      server_({.port = port}, [this](const lucent::http::Request &request) {
        return answer(request);
      }) {
  if (!server_.start()) {
    throw std::runtime_error("the control port is in use");
  }
  lucent::info("control", "listening on http://127.0.0.1:{}", server_.port());
}

lucent::http::Response ControlChannel::answer(const lucent::http::Request &request) {
  using lucent::http::Response;
  const std::string_view path = request.path();
  if (path == "/threads") {
    return Response::text(200, "OK", game_.process().describe());
  }
  if (path == "/state") {
    return Response::text(200, "OK", std::format("{}\n", title_.stage()));
  }
  if (path == "/start-file") {
    std::uint32_t file = 0;
    const std::string_view query = request.query();
    std::from_chars(query.data(), query.data() + query.size(), file);
    return title_.start_file(file) ? Response::text(200, "OK", "started\n")
                                   : Response::text(409, "Conflict", "the game is not at its main menu\n");
  }
  if (path == "/controller") {
    controller_.hold(parse_controller(request.query()));
    return Response::text(200, "OK", "held\n");
  }
  if (path == "/pad") {
    return move_pad(request.query());
  }
  if (path == "/update") {
    return update(request.query());
  }
  if (path == "/frame-limit") {
    float limit = 0;
    const std::string_view query = request.query();
    if (std::from_chars(query.data(), query.data() + query.size(), limit).ec != std::errc() || limit < 30) {
      return Response::text(400, "Bad Request", "/frame-limit?60, at least 30\n");
    }
    title_.limit_frames(limit);
    return Response::text(200, "OK", "set\n");
  }
  if (path == "/free-cores") {
    game_.process().scheduler().set_free_cores(request.query() != "0");
    return Response::text(200, "OK", "set\n");
  }
  if (path == "/timeline") {
    return Response::text(200, "OK", game_.process().timeline().describe());
  }
  if (path == "/graphics") {
    return Response::text(200, "OK", game_.graphics().describe());
  }
  if (path == "/frame") {
    const auto frame = game_.graphics().capture(std::chrono::seconds(5));
    return frame ? Response::binary(200, "OK", "image/bmp", write_bitmap(*frame))
                 : Response::text(503, "Service Unavailable", "no picture came\n");
  }
  if (path == "/draws") {
    return Response::text(
        200, "OK", game_.graphics().trace_frame(std::chrono::seconds(20)).value_or("no frame came\n"));
  }
  if (path == "/memory") {
    const auto [address, bytes] = parse_memory(request.query());
    const std::vector<std::uint8_t> data = game_.graphics().read_memory(address, bytes);
    return data.empty() ? Response::text(404, "Not Found", "no such memory\n")
                        : Response::binary(200, "OK", "application/octet-stream", {data.begin(), data.end()});
  }
  if (path == "/texture") {
    const auto picture = game_.graphics().capture_texture(parse_texture(request.query()), std::chrono::seconds(20));
    return picture ? Response::binary(200, "OK", "application/octet-stream", write_raw(*picture))
                   : Response::text(404, "Not Found", "no texture there\n");
  }
  if (path == "/lose-graphics") {
    game_.graphics().lose_card();
    return Response::text(200, "OK", "the graphics card is lost\n");
  }
  if (path == "/quit") {
    lucent::info("control", "asked to stop");
    game_.process().stop();
    return Response::text(200, "OK", "stopping\n");
  }
  return Response::text(
      404,
      "Not Found",
      "/state /start-file?0 /threads /timeline /graphics /frame /draws /texture?at=10d07aae00 "
      "/memory?at=ffff8001029bad00&bytes=100 "
      "/controller?a=1&lx=0.5 /pad?a=1&leftx=0.5 /frame-limit?60 /free-cores?0 /update?next /lose-graphics /quit\n");
}

lucent::http::Response ControlChannel::update(std::string_view query) const {
  using lucent::http::Response;
  if (updates_ == nullptr) {
    return Response::text(404, "Not Found", "this run does not update itself\n");
  }
  if (query == "next") {
    updates_->advance();
  }
  return Response::text(
      200, "OK", std::format("{}\n{}\n{}\n", updates_->next_step(), updates_->name(), updates_->description()));
}

lucent::http::Response ControlChannel::move_pad(std::string_view query) const {
  using lucent::http::Response;
  if (pad_ == nullptr) {
    return Response::text(404, "Not Found", "started without SPARKS_VIRTUAL_PAD=1\n");
  }
  std::vector<lucent::http::FormField> fields;
  std::string error;
  lucent::http::parse_form_urlencoded(query, fields, error);
  pad_->release();
  for (const auto &field : fields) {
    float value = 0;
    std::from_chars(field.value.data(), field.value.data() + field.value.size(), value);
    if (!pad_->move(field.name, value)) {
      return Response::text(400, "Bad Request", "no button or axis is called " + field.name + "\n");
    }
  }
  return Response::text(200, "OK", "held\n");
}

} // namespace sparks
