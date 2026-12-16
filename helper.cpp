#include "helper.h"
#include <chrono>

uint64_t Helper::GetUnixTimestampMs() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now().time_since_epoch())
      .count();
}
