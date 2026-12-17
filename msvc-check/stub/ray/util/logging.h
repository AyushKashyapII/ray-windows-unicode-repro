// Minimal stand-in for Ray's logging.h: just enough RAY_CHECK for windows_utf8.cc,
// so it can be compiled without the rest of Ray's build.
#pragma once

#include <cstdlib>
#include <iostream>

namespace stub {
struct CheckFailure {
  bool failed;
  ~CheckFailure() {
    if (failed) {
      std::cerr << std::endl;
      std::abort();
    }
  }
  template <typename T>
  CheckFailure &operator<<(const T &value) {
    if (failed) {
      std::cerr << value;
    }
    return *this;
  }
};
}  // namespace stub

#define RAY_CHECK(cond) ::stub::CheckFailure{!(cond)} << "Check failed: " #cond " "
#define RAY_CHECK_LE(a, b) RAY_CHECK((a) <= (b))
#define RAY_CHECK_GT(a, b) RAY_CHECK((a) > (b))
