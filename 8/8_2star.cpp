#include <iostream>
#include <string>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cinttypes>

typedef __int128 ll;

const std::string SEED_PREFIX = "Seed: ";
const std::string START_PREFIX = "Password start: ";
const std::string LENGTH_PREFIX = "Password length: ";
const ll ADD = 100000000000000LL;
const ll N_MIN = 0LL;
const ll N_MAX = 1000000000000000LL;

void get_input(std::string&, ll&, ll&);
ll get_added_chars(const ll&);
ll get_N_from_index(const std::string&, const ll&, ll&);
std::string get_password(const std::string&, const ll&, const ll&);
void solve();

std::string to_string(ll value) {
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

int main(int argc, char** argv){

  solve();

  return 0;
}

void get_input(std::string& seed, ll& start, ll& length){

  std::string line;

  std::getline(std::cin, line);
  seed = line.substr(SEED_PREFIX.size(), line.size());
  std::getline(std::cin, line);
  start = std::stoll(line.substr(START_PREFIX.size(), line.size()));
  std::getline(std::cin, line);
  length = std::stoll(line.substr(LENGTH_PREFIX.size(), line.size()));

}

ll get_added_chars(const ll& N){

  return (((N)*(N + 1LL)) >> 1);
}

ll get_N_from_index(
    const std::string& seed,
    const ll& index,
    ll& generated_string_size
) {
    const ll seedsize = static_cast<ll>(seed.size());

    ll left = N_MIN;
    ll right = N_MAX;

    while (left < right) {
        const ll mid = left + (right - left) / 2LL;
        const ll size = seedsize + get_added_chars(mid);

        if (size > index) {
            right = mid;
        }
        else {
            left = mid + 1LL;
        }
    }

    generated_string_size =
        seedsize + get_added_chars(left);

    return left;
}

std::string get_password(const std::string& seed, const ll& start, const ll& length){

  std::vector<ll> indices;
  std::vector<ll> final_indices;
  for(ll i = 0; i < length; i++) indices.push_back(start + i);

  for(ll i = 0; i < length; i++){

    ll index = indices[i];
    ll ssize;
    ll N = get_N_from_index(seed, index, ssize);

    while (N > 0LL){

      ll offset = N - 1LL;
      ll diff = (ssize - index - 1LL);

      index = offset + diff;

      N = get_N_from_index(seed, index, ssize);

    }
    final_indices.push_back(index);

  }

  std::string back;

  for (const ll& idx : final_indices){
    back += seed[idx];
  }
  return back;

}

void solve(){

  std::string seed;
  ll start, length;

  get_input(seed, start, length);
  start--; //to get correct indices
  start += ADD;

  ll k;
  std::cout << get_password(seed, start, length) << "\n";

}
