#include <iostream>
#include <string>
#include <vector>
#include <map>

typedef long long int ll;

const ll ADD = 100000000000000LL;

const std::string SEED_PREFIX = "Seed: ";
const std::string START_PREFIX = "Password start: ";
const std::string LENGTH_PREFIX = "Password length: ";


void get_input(std::string&, int&, int&);
void get_password(std::string&, const std::string&, int, int);
void get_password2(std::string&, const std::string&, int, int);
void solve();
void solve2();

int main(int argc, char** argv){

  solve2();

  return 0;
}

void get_input(std::string& seed, int& start, int& length){

  std::string line;

  std::getline(std::cin, line);
  seed = line.substr(SEED_PREFIX.size(), line.size());
  std::getline(std::cin, line);
  start = std::stoll( line.substr(START_PREFIX.size(), line.size()) );
  std::getline(std::cin, line);
  length = std::stoll( line.substr(LENGTH_PREFIX.size(), line.size()) );
}

void get_password(std::string& password, const std::string& seed, int start, int length){

  std::vector<char> pstring;
  for(const char c : seed){
    pstring.push_back(c);
  }

  int N = 1;
  int offset = 0;
  while (pstring.size() < (start - 1 + length)){

    pstring.resize(pstring.size() + N, 0);
    int insert_index = pstring.size() - 1;

    for (int x = offset; x < offset + N; x++){

      pstring[insert_index] = pstring[x];

      insert_index--;
    }

    offset += 1;
    N++;
  }

  password = "";
  for(int x = start-1; x < start + length - 1; x++){
    password += pstring[x];
  }

  std::map<std::string, std::vector<int>> M;
  std::string line;
  for(int i = 0; i < pstring.size(); i++){

    if (i != 0 &&  (i % seed.size()) == 0){

      if (!M.contains(line)){
        std::vector<int> v;
        M[line] = v;
      }

      M[line].push_back(i-seed.size());
      line = "";
    }

    line += pstring[i];

  }

  for(auto p : M){
    std::cout << p.first << ": " << p.second.size();

    std::cout << "\n";
  }

}

void solve(){

  std::string seed;
  int start;
  int length;

  get_input(seed, start, length);

  std::string password;

  get_password(password, seed, start, length);

  std::cout << password << "\n";

}

void get_password2(std::string& password, const std::string& seed, int start, int length){

  ll flength = static_cast<ll>(length);
  ll fstart = static_cast<ll>(start);
  fstart += ADD - 1LL;

  ll sum = 0LL;
  ll N = 0LL;
  ll ssize = 0LL;

  while ((sum + seed.size()) <= flength + fstart){

    N++;
    sum = (N * (N + 1LL)) >> 1;

  }

  ssize = sum + static_cast<ll>(seed.size());

  //getting an initial password
  std::string base = seed;

  ll bn = 1LL;
  ll offset = 0LL;
  while (base.size() < 2 * length){

    for(ll i = offset + bn; i > offset; i--){
      base += base[i-1];
    }

    offset++;
    bn++;

  }

  ll Nsave = N;
  ll ssize_save = ssize;

  std::vector<ll> pwd;

  for(ll i = 0; i < flength; i++){
    pwd.push_back(fstart + i);
  }

  std::vector<ll> rwd;
  for (ll& x: pwd){

    ll nx = x;
    N = Nsave;
    ssize = ssize_save;

    while (nx >= base.size()){

      offset = N - 1LL;

      //getting the index at which it was added
      ll aindex = (ssize - nx - 1LL);
      nx = offset + aindex;

      while (ssize >= (nx)){
        N--;
        ssize = static_cast<ll>(seed.size()) + (((N)*(N + 1LL)) >> 1);
      }
      N++;
    }

    rwd.push_back(nx);

  }


  for(ll i = 0; i < flength; i++){
    std::cout << base[rwd[i]];
  }
  std::cout << "\n";

}

void solve2(){

  std::string seed;
  int start;
  int length;

  get_input(seed, start, length);

  std::string password;

  get_password2(password, seed, start, length);

  std::cout << password << "\n";

}
