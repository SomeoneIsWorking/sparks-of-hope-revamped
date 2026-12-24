#include "snowdrop/button_pictures.h"

#include <span>
#include <utility>

namespace sparks::snowdrop {

ButtonPictures::ButtonPictures(switchport::Game &game, std::vector<ButtonPicture> pictures)
    : pictures_(game.graphics().redrawn()) {
  for (ButtonPicture &picture : pictures) {
    pictures_.add({.block_width = picture.block,
                   .block_height = picture.block,
                   .width = picture.size,
                   .height = picture.size,
                   .content = picture.content,
                   .redraw = [this, largest = picture.size, redraw = std::move(picture.redraw)](
                                 std::span<std::uint8_t> texels, std::uint32_t width, std::uint32_t /*height*/) {
                     ButtonSheet sheet(texels, width, largest);
                     redraw(sheet, shown_);
                   }});
  }
}

void ButtonPictures::show(ShownButtons shown) {
  if (shown_.exchange(shown) != shown) {
    pictures_.redraw();
  }
}

} // namespace sparks::snowdrop
