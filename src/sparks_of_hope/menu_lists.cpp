#include "menu_lists.h"

#include <format>

namespace sparks::sparks_of_hope {

namespace {

/// Notes for the game's makers.
inline constexpr std::string_view kNote = "contextComment = \\\"";
inline constexpr std::string_view kNoteEnd = "\\\", ";
inline constexpr std::string_view kWords = "text = \\\"";
inline constexpr std::string_view kWordsEnd = "\\\"\"";

/// Empties what stands between `before` and `after` from the start of a text to `end`, until the text fits.
void leave_out(
    std::string &text, std::size_t size, std::string_view before, std::string_view after, std::string_view end) {
  for (std::size_t at = 0; text.size() > size;) {
    at = text.find(before, at);
    if (at >= (end.empty() ? std::string::npos : text.find(end))) {
      return;
    }
    at += before.size();
    text.erase(at, text.find(after, at) - at);
  }
}

} // namespace

std::string menu_text(const GameText::Identifier &text) {
  return std::format(
      R"("contextComment = \"\", enabled = true, guid = #{:016X}{:016X}, lineVersion = 0, maxLength = 9, )"
      R"(sectionId = 0, text = \"\"")",
      text.first,
      text.second);
}

void shorten_texts(std::string &text, std::size_t size, std::string_view end) {
  leave_out(text, size, kNote, kNoteEnd, {});
  leave_out(text, size, kWords, kWordsEnd, end);
}

} // namespace sparks::sparks_of_hope
