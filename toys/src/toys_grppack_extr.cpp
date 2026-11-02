#include "util/TBufStream.h"
#include "util/TIfstream.h"
#include "util/TOfstream.h"
#include "util/TStringConversion.h"
#include "util/TFileManip.h"
#include "toys/ToysGrpPack.h"
#include <cmath>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>

using namespace std;
using namespace BlackT;
using namespace Psx;

std::string asHex(int value) {
  std::string str = TStringConversion::intToString(value,
    TStringConversion::baseHex);
  str = str.substr(2, std::string::npos);
  return str;
}

std::string as1bHex(int value) {
  std::string str = TStringConversion::intToString(value,
    TStringConversion::baseHex);
  str = str.substr(2, std::string::npos);
  while (str.size() < 2) str = std::string("0") + str;
  return str;
}

string as1bHexPrefix(int num) {
  return "$" + as1bHex(num) + "";
}

string as2bHex(int num) {
  string str = TStringConversion::intToString(num,
                  TStringConversion::baseHex).substr(2, string::npos);
  while (str.size() < 4) str = string("0") + str;
  
//  return "<$" + str + ">";
  return str;
}

string as2bHexPrefix(int num) {
  return "$" + as2bHex(num) + "";
}



int main(int argc, char* argv[]) {
  if (argc < 3) {
    std::cout << "Toys Dream graphic pack extractor" << std::endl;
    std::cout << "Usage: " << argv[0] << " <infile> <outprefix>" << std::endl;
    return 0;
  }
  
  std::string inFileName(argv[1]);
  std::string outPrefix(argv[2]);
  
  ToysGrpPack grp;
  TBufStream ifs;
  ifs.open(inFileName.c_str());
  grp.read(ifs);
  
  grp.save(outPrefix);
  
  return 0;
}
