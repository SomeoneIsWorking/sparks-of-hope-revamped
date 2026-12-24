#include "help.h"

#include <iostream>

#ifdef _WIN32
#include <windows.h>

#include <fstream>
#endif

namespace sparks {

void print_help(std::string_view text) {
#ifdef _WIN32
  if (GetFileType(GetStdHandle(STD_OUTPUT_HANDLE)) == FILE_TYPE_UNKNOWN && AttachConsole(ATTACH_PARENT_PROCESS) != 0) {
    std::ofstream("CONOUT$") << '\n' << text;
    return;
  }
#endif
  std::cout << text;
}

} // namespace sparks
