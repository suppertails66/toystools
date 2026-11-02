#include "toys/ToysSpriteSheetDef.h"
#include "util/TStringConversion.h"
#include "util/TBufStream.h"
#include "util/TParse.h"
#include "util/TFileManip.h"
#include "util/TIniFile.h"
#include "util/TGraphic.h"
#include "util/TPngConversion.h"
#include "exception/TGenericException.h"
#include <iostream>
#include <fstream>

using namespace BlackT;

namespace Psx {


ToysSpriteSheetDef::ToysSpriteSheetDef() { }

void ToysSpriteSheetDef::load(std::string baseName) {
  TIniFile ini;
  ini.readFile(baseName + "index.txt");
  
  int index = 0;
  while (true) {
    std::string sectionName = std::string("Def_")
      + TStringConversion::intToString(index);
    if (!ini.hasSection(sectionName)) break;
    
    std::string name = ini.valueOfKey(sectionName, "name");
    std::string file = baseName + name;
    
    ToysSpriteDef def;
    def.load(file);
    defs.push_back(def);
    
    ++index;
  }
}

void ToysSpriteSheetDef::save(std::string baseName) const {
  std::ostringstream oss;
  oss << "[Properties]" << std::endl;
  oss << "numDefs=" << defs.size() << std::endl;
  oss << std::endl;
  
  int index = 0;
  for (auto def: defs) {
    std::string filenameBase = std::string("item")
      + TStringConversion::intToString(index, TStringConversion::baseDec)
      + ".txt";
    std::string filenameFull = baseName + filenameBase;
    oss << "[Def_"
      << TStringConversion::intToString(index, TStringConversion::baseDec)
      << "]" << std::endl;
    oss << "name="
      << filenameBase << std::endl;
    oss << std::endl;
    
    TFileManip::createDirectoryForFile(filenameFull);
    def.save(filenameFull);
    
    ++index;
  }
  
  TBufStream ofs;
  ofs.writeString(oss.str());
  TFileManip::createDirectoryForFile(baseName + "index.txt");
  ofs.save((baseName + "index.txt").c_str());
}

void ToysSpriteSheetDef::read(BlackT::TStream& ifs) {
  int numEntries = ifs.readu32le();
  
  int basePos = ifs.tell();
  for (int i = 0; i < numEntries; i++) {
    ifs.seek(basePos + (i * 8));
    int componentCount = ifs.readu32le();
    int addr = ifs.readu32le();
    
    ifs.seek(addr);
    ToysSpriteDef def;
    def.read(ifs, componentCount);
    defs.push_back(def);
  }
}

void ToysSpriteSheetDef::write(BlackT::TStream& ofs) const {
  int headerSize = 4 + (defs.size() * 8);
  TBufStream headerOfs;
  TBufStream dataOfs;
  
  headerOfs.writeu32le(defs.size());
  for (int i = 0; i < defs.size(); i++) {
    const ToysSpriteDef& def = defs.at(i);
    
    headerOfs.writeu32le(def.components.size());
    headerOfs.writeu32le(dataOfs.tell() + headerSize);
    
    def.write(dataOfs);
  }
  
  headerOfs.seek(0);
  dataOfs.seek(0);
  
  ofs.write(headerOfs.data().data(), headerOfs.size());
  ofs.write(dataOfs.data().data(), dataOfs.size());
}


}
