// Runs the real Utf8CommandLineArgs::ReplaceArgv and checks argv[1] against the
// expected UTF-8 bytes (uppercase hex) given in argv[2].
#include <cstdio>
#include <cstdlib>
#include <string>

#include "ray/util/windows_utf8.h"

int main(int argc, char **argv) {
  // Review question: does the CRT fill __wargv in a program that starts from main()?
  std::printf("__wargv is %s\n", __wargv == nullptr ? "NULL" : "set");
  ray::Utf8CommandLineArgs utf8_args;
  utf8_args.ReplaceArgv(&argc, &argv);
  if (argc != 3) {
    std::printf("expected 2 arguments, got %d\n", argc - 1);
    return 2;
  }
  std::string hex;
  char byte[3];
  for (const unsigned char *p = reinterpret_cast<const unsigned char *>(argv[1]); *p;
       ++p) {
    std::snprintf(byte, sizeof(byte), "%02X", *p);
    hex += byte;
  }
  std::printf("argv[1] bytes: %s\nexpected:      %s\n", hex.c_str(), argv[2]);
  return hex == argv[2] ? 0 : 1;
}
