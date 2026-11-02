#include "util/TBufStream.h"
#include "util/TIfstream.h"
#include "util/TOfstream.h"
#include "util/TStringConversion.h"
#include "util/TThingyTable.h"
#include "util/TStringSearch.h"
#include "util/TStringSearchAdv.h"
#include "util/TFileManip.h"
#include <cmath>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>

using namespace std;
using namespace BlackT;
//using namespace Psx;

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

std::string getNumStr(int num) {
  std::string str = TStringConversion::intToString(num);
  while (str.size() < 2) str = string("0") + str;
  return str;
}

std::string getHexByteNumStr(int num) {
  std::string str = TStringConversion::intToString(num,
    TStringConversion::baseHex).substr(2, string::npos);
  while (str.size() < 2) str = string("0") + str;
  return string("$") + str;
}

std::string getHexWordNumStr(int num) {
  std::string str = TStringConversion::intToString(num,
    TStringConversion::baseHex).substr(2, string::npos);
  while (str.size() < 4) str = string("0") + str;
  return string("$") + str;
}

void binToDcw(TStream& ifs, std::ostream& ofs) {
  int constsPerLine = 8;
  
  while (true) {
    if (ifs.eof()) break;
    
    ofs << "    dc.w ";
    
    for (int i = 0; i < constsPerLine; i++) {
      if (ifs.eof()) break;
      
//      TByte next = ifs.get();
      int next = ifs.readu16be();
      ofs << as2bHexPrefix(next);
      if (!ifs.eof() && (i != constsPerLine - 1)) ofs << ",";
    }
    
    ofs << std::endl;
  }
}



int main(int argc, char* argv[]) {
  if (argc < 3) {
    std::cout << "Toys Dream FILELINK extractor" << std::endl;
    std::cout << "Usage: " << argv[0] << " <infile> <outdir>" << std::endl;
    return 0;
  }
  
  std::string inFileName(argv[1]);
  std::string outDirName(argv[2]);
  
  std::ostringstream repOfs;
  TBufStream ifs;
  ifs.open(inFileName.c_str());
  
  int headerEntrySize = ifs.readu32le();
  int headerSize = ifs.readu32le();
  int headerEntryCount = ifs.readu32le();
  
  int entryNum = 0;
  while (true) {
//    int nextHeaderPos = entryNum * 0xC;
//    if (nextHeaderPos >= headerSize) break;
    if (entryNum >= headerEntryCount) break;
    
    ifs.seek(0xC + (entryNum * 0xC));
    
    int pos = ifs.readu32le();
    int size = ifs.readu32le();
    int unk = ifs.readu32le();
    
    TBufStream ofs;
    ifs.seek(pos);
    ofs.writeFrom(ifs, size);
    
    std::string fileNumStr = TStringConversion::intToString(entryNum);
    std::string outFileNameBase = fileNumStr + ".bin";
    std::string outFileName = outDirName + "/" + outFileNameBase;
    TFileManip::createDirectoryForFile(outFileName);
    ofs.save(outFileName.c_str());
    
    repOfs << entryNum << " " << unk << " \"" << outFileNameBase << "\"" << std::endl;
    
    ++entryNum;
  }
  
  {
    TBufStream ofs;
    ofs.writeString(repOfs.str());
    std::string repFileName = outDirName + "/" + "files.txt";
    TFileManip::createDirectoryForFile(repFileName);
    ofs.save(repFileName.c_str());
  }
  
  return 0;
}
