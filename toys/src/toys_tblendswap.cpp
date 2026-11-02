#include "util/TThingyTable.h"
#include "util/TStringConversion.h"
#include "util/TIfstream.h"
#include "util/TOfstream.h"
#include "util/TBufStream.h"
#include "util/TOpt.h"
#include "exception/TGenericException.h"
#include <string>
#include <fstream>
#include <iostream>

using namespace std;
using namespace BlackT;

std::string getNumStr(int num) {
  std::string str = TStringConversion::intToString(num);
  while (str.size() < 2) str = string("0") + str;
  return str;
}

std::string getHexByteNumStr(int num) {
  std::string str = TStringConversion::intToString(num,
    TStringConversion::baseHex).substr(2, string::npos);
  while (str.size() < 2) str = string("0") + str;
//  return string("$") + str;
  return str;
}

std::string getHexWordNumStr(int num) {
  std::string str = TStringConversion::intToString(num,
    TStringConversion::baseHex).substr(2, string::npos);
  while (str.size() < 4) str = string("0") + str;
//  return string("$") + str;
  return str;
}

int main(int argc, char* argv[]) {
  if (argc < 2) return 1;
  TBufStream ifs;
//  ifs.open("table/orig/toys.tbl");
  ifs.open(argv[1]);
  
  while (!ifs.eof()) {
    std::string line;
    ifs.getLine(line);
    std::string idStr = std::string("0x") + line.substr(0, 4);
    int id = TStringConversion::stringToInt(idStr);
    id = ((id & 0x00FF) << 8) | ((id & 0xFF00) >> 8);
    std::cout << getHexWordNumStr(id) << line.substr(4, std::string::npos)
      << std::endl;
  }
  
  return 0; 
}
