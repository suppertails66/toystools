#include "util/TBufStream.h"
#include "util/TIfstream.h"
#include "util/TOfstream.h"
#include "util/TStringConversion.h"
#include "util/TThingyTable.h"
#include "util/TStringSearch.h"
#include "util/TStringSearchAdv.h"
#include "util/TFileManip.h"
#include "util/TGraphic.h"
#include "util/TPngConversion.h"
#include "toys/ToysSceneSubInfo.h"
#include "toys/ToysGrpPack.h"
#include "toys/ToysSpriteSheetDef.h"
#include <cmath>
#include <vector>
#include <string>
#include <iostream>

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



const static int charsPerRow = 16;
const static int charW = 12;
const static int charH = 12;

int main(int argc, char* argv[]) {
/*  TGraphic grp;
  TPngConversion::RGBAPngToGraphic("rsrc_raw/test_font_color_bg.png", grp);
  
  TBufStream ifs;
  ifs.open("rsrc_raw/FILELINK/11.bin");
  ifs.seek(4);
  int totalChars = (ifs.remaining() / 4);
  int totalRows = (totalChars / charsPerRow);
  if ((totalChars % charsPerRow) != 0) ++totalRows;
  
  TGraphic out(charsPerRow * charW, totalRows * charH);
  out.clearTransparent();
  
  int index = 0;
  while (!ifs.eof()) {
    int texpage = ifs.readu16le();
    int pageX = ifs.readu8();
    int pageY = ifs.readu8();
    
    int srcX = (((texpage & 0x0F) - 0xB) * 256) + pageX;
    int srcY = pageY;
    
    int dstX = (index % charsPerRow) * charW;
    int dstY = (index / charsPerRow) * charH;
    
    TGraphic temp;
    out.copy(grp,
             TRect(dstX, dstY, -1, -1),
             TRect(srcX, srcY, charW, charH));
    
    ++index;
  }
  
  TPngConversion::graphicToRGBAPng("test_font_ordered.png", out);*/
  
/*  for (int i = 0; i < 0x700; i++) {
    std::cout << as2bHex(i) << "=" << std::endl;
  }*/
  
/*  for (int i = 0; i < 1777; i++) {
    TBufStream ifs;
    ifs.open((std::string("rsrc_raw/FILELINK/")
      + TStringConversion::intToString(i)
      + ".bin").c_str());
    
    int firstEntry = ifs.readu32le();
    if ((firstEntry == 0)
        || ((firstEntry % 4) != 0)
        || (firstEntry >= ifs.size())) continue;
    
    int numEntries = (firstEntry / 4);
    int prevEntry = 0;
    for (int i = 0; i < numEntries; i++) {
      ifs.seek(i * 4);
      int entry = ifs.readu32le();
      if ((entry % 2) != 0) goto loopEnd;
      if (entry >= ifs.size()) goto loopEnd;
//      if (entry < prevEntry) goto loopEnd;
      prevEntry = entry;
    }
    
    {
      std::cout << "addScriptFile(" << i << ", streamAll);" << std::endl;
    }
    
    loopEnd:
    { }
  }*/
  
/*  for (int i = 0; i < 1777; i++) {
    TBufStream ifs;
    ifs.open((std::string("rsrc_raw/FILELINK/")
      + TStringConversion::intToString(i)
      + ".bin").c_str());
    
    int numGrp = ifs.readu16le();
    int numPal = ifs.readu16le();
    
    int numHeaders = numGrp + numPal;
    if (numHeaders == 0) continue;
    
    int headerEnd = (numHeaders * 12) + 4;
    if (headerEnd > ifs.size()) continue;
    
    for (int i = 0; i < numHeaders; i++) {
      int gpuDstLo = ifs.readu16le();
      // TODO: is this the correct limit?
      if (gpuDstLo >= 0x400) goto loopEnd;
      
      int gpuDstHi = ifs.readu16le();
      if (gpuDstHi >= 0x200) goto loopEnd;
      
      int pitch = ifs.readu16le();
      if (pitch > 0x400) goto loopEnd;
      
      int height = ifs.readu16le();
      if (height > 0x200) goto loopEnd;
      
      int offset = ifs.readu32le();
      if ((offset % 2) != 0) goto loopEnd;
      if (offset >= ifs.size()) goto loopEnd;
      if (offset < headerEnd) goto loopEnd;
    }
    
    {
      std::cout << "./toys_grppack_extr \"rsrc_raw/FILELINK/" << i << ".bin\" \"rsrc_raw/grppack/" << i << "\"" << std::endl;
    }
    
    loopEnd:
    { }
  }*/
  
/*  ToysSceneSubInfo::InfoCollection sceneList = ToysSceneSubInfo::getSceneList();
  for (ToysSceneSubInfo::InfoCollection::size_type i = 0; i < sceneList.size(); i++) {
    ToysSceneSubInfo::Info info = sceneList.at(i);
    
    ToysGrpPack grpPack;
    ToysSpriteSheetDef def;
    
    {
      TBufStream ifs;
      ifs.open((std::string("rsrc_raw/FILELINK/")
        + TStringConversion::intToString(info.grpPackId)
        + ".bin").c_str());
      grpPack.read(ifs);
    }
    
    {
      TBufStream ifs;
      ifs.open((std::string("rsrc_raw/FILELINK/")
        + TStringConversion::intToString(info.spriteSheetDefId)
        + ".bin").c_str());
      def.read(ifs);
    }
    
    // all scenes put subtitle graphics in second graphic, except some that
    // bundle all graphics into a single blob:
    // - 5
    // - 9 (which notably includes both sprites and subtitles in same graphic,
    //      something no other scene does)
    // - 27
    // - 32
    // - 34
    // - 35
    // - 36
    // - 39
    // - 41
    // - 43
    // - 46
    // - 48
    // - 49
    // - 50
    // - 51
    // - 54
    // - 60
    // - 62
    // - 63
    int targetGrpIndex = 1;
    if (grpPack.graphics.size() < 2) targetGrpIndex = 0;
    
    ToysGrpPack::Item item = grpPack.graphics.at(targetGrpIndex);
    
    int targetVramX = item.gpuDstLo * 4;
    int targetVramY = item.gpuDstHi;
    
    int basePage = (targetVramX / 256) + ((targetVramY / 256) * 0x10);
    int numPages = item.pitch / 0x40;
    int baseGrpX = 0;
    
    // hardcoded exception for scene 9
    if (i == 9) {
      basePage = 0x19;
      numPages = 2;
      baseGrpX = 1016;
    }
    
//    std::cerr << std::dec << i << ": " << targetGrpIndex << " / " << std::hex << basePage << " / " << numPages << std::endl;
    std::cout << "result.push_back(Info("
      << info.grpPackId
      << ", " << info.spriteSheetDefId
      << ", " << targetGrpIndex
      << ", " << TStringConversion::intToString(basePage, TStringConversion::baseHex)
      << ", " << numPages
      << ", " << baseGrpX
      << "));"
      << " // " << i
      << std::endl;
//    std::cout << "./toys_spritesheet_extr "
//      << "\"rsrc_raw/FILELINK/" << info.spriteSheetDefId << ".bin\""
//      << " \"rsrc_raw/FILELINK/" << info.grpPackId << ".bin\""
//      << " \"rsrc/orig/scene" << i << "/\""
//      << std::endl;
  }*/
  
  for (int i = 0; i < 76; i++) {
    std::cout << "    outputAreaNameLength(areaNameLength_" << i << ")" << std::endl;
  }
  
  return 0;
}
