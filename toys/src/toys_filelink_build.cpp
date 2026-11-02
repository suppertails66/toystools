#include "util/TBufStream.h"
#include "util/TIfstream.h"
#include "util/TOfstream.h"
#include "util/TStringConversion.h"
#include "util/TThingyTable.h"
#include "util/TStringSearch.h"
#include "util/TStringSearchAdv.h"
#include "util/TFileManip.h"
#include "util/TParse.h"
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
    std::cout << "Toys Dream FILELINK builder" << std::endl;
    std::cout << "Usage: " << argv[0] << " <indir> <outfile>" << std::endl;
    return 0;
  }
  
  std::string inDirName(argv[1]);
  std::string outFileName(argv[2]);
  
  TBufStream ifs;
  ifs.open((inDirName + "files.txt").c_str());
  
  TBufStream headerOfs;
  TBufStream dataOfs;
  
//  int outputNum = 0;
  while (!ifs.eof()) {
    TParse::skipSpace(ifs);
    if (ifs.eof()) break;
    
    int fileNum = TParse::matchInt(ifs);
    int subfileNum = TParse::matchInt(ifs);
    std::string filenameSub = TParse::matchString(ifs);
    std::string filename = inDirName + filenameSub;
    
    TBufStream fileIfs;
    fileIfs.open(filename.c_str());
    
    headerOfs.writeu32le(dataOfs.tell());
    headerOfs.writeu32le(((fileIfs.size() + 3) / 4) * 4);
//    headerOfs.writeu32le(fileIfs.size());
    headerOfs.writeu32le(subfileNum);
    dataOfs.writeFrom(fileIfs, fileIfs.remaining());
    // this is required for correct file loading -- if size is not a word
    // multiple, trailing bytes to the next word boundary will be dropped
    dataOfs.alignToBoundary(4);
  }
  
  TBufStream finalOfs;
  // size of this header?
  finalOfs.writeu32le(12);
  // start of file content
  int outputBase = headerOfs.size() + 12;
  finalOfs.writeu32le(outputBase);
  // file count
  finalOfs.writeu32le(headerOfs.size() / 12);
  
  headerOfs.seek(0);
  while (!headerOfs.eof()) {
    int pos = headerOfs.readu32le();
    finalOfs.writeu32le(pos + outputBase);
    finalOfs.writeu32le(headerOfs.readu32le());
    finalOfs.writeu32le(headerOfs.readu32le());
  }
  
  dataOfs.seek(0);
  finalOfs.writeFrom(dataOfs, dataOfs.remaining());
  finalOfs.save(outFileName.c_str());
  
  return 0;
}
