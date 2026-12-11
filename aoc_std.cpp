
#include "aoc_std.h"


namespace aoc{

  std::string __int128_to_string(__int128 value) {
    
      if (value == 0) {
          return "0";
      }

      bool negative = value < 0;

      unsigned __int128 n = negative
          ? -(value + 1) + 1
          : value;

      std::string result;

      while (n > 0) {
          result += '0' + static_cast<int>(n % 10);
          n /= 10;
      }

      if (negative) {
          result += '-';
      }

      std::reverse(result.begin(), result.end());
      return result;
  }

}
