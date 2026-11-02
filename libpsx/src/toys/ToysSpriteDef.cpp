#include "toys/ToysSpriteDef.h"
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


ToysSpriteDef::Component::Component()
  : dstXOffset(0),
    dstYOffset(0),
    texpage(0),
    clut(0),
    srcX(0),
    srcY(0),
    w(0),
    h(0),
    dummy(0) { }
    
void ToysSpriteDef::Component::read(BlackT::TStream& ifs) {
  dstXOffset = ifs.reads16le();
  dstYOffset = ifs.reads16le();
  texpage = ifs.readu16le();
  clut = ifs.readu16le();
  srcX = ifs.readu8();
  srcY = ifs.readu8();
  w = ifs.readu8();
  h = ifs.readu8();
  dummy = ifs.readu32le();
}

void ToysSpriteDef::Component::write(BlackT::TStream& ifs) const {
  ifs.writeu16le(dstXOffset);
  ifs.writeu16le(dstYOffset);
  ifs.writeu16le(texpage);
  ifs.writeu16le(clut);
  ifs.writeu8(srcX);
  ifs.writeu8(srcY);
  ifs.writeu8(w);
  ifs.writeu8(h);
  ifs.writeu32le(dummy);
}

void ToysSpriteDef::Component::save(std::ostream& oss) const {
  oss << "dstXOffset="
    << TStringConversion::intToString(dstXOffset, TStringConversion::baseDec)
    << std::endl;
  oss << "dstYOffset="
    << TStringConversion::intToString(dstYOffset, TStringConversion::baseDec)
    << std::endl;
  oss << "w="
    << TStringConversion::intToString(w, TStringConversion::baseDec)
    << std::endl;
  oss << "h="
    << TStringConversion::intToString(h, TStringConversion::baseDec)
    << std::endl;
  oss << "texpage="
    << TStringConversion::intToString(texpage, TStringConversion::baseHex)
    << std::endl;
  oss << "clut="
    << TStringConversion::intToString(clut, TStringConversion::baseHex)
    << std::endl;
  oss << "srcX="
    << TStringConversion::intToString(srcX, TStringConversion::baseHex)
    << std::endl;
  oss << "srcY="
    << TStringConversion::intToString(srcY, TStringConversion::baseHex)
    << std::endl;
  oss << "dummy="
    << TStringConversion::intToString(dummy, TStringConversion::baseHex)
    << std::endl;
  oss << std::endl;
}

ToysSpriteDef::ToysSpriteDef() { }

void ToysSpriteDef::load(std::string baseName) {
  TIniFile ini;
  ini.readFile(baseName);
  
  int index = 0;
  while (true) {
    std::string sectionName = std::string("Component_")
      + TStringConversion::intToString(index);
    if (!ini.hasSection(sectionName)) break;
    
    Component component;
    component.dstXOffset = TStringConversion::stringToInt(ini.valueOfKey(sectionName, "dstXOffset"));
    component.dstYOffset = TStringConversion::stringToInt(ini.valueOfKey(sectionName, "dstYOffset"));
    component.texpage = TStringConversion::stringToInt(ini.valueOfKey(sectionName, "texpage"));
    component.clut = TStringConversion::stringToInt(ini.valueOfKey(sectionName, "clut"));
    component.srcX = TStringConversion::stringToInt(ini.valueOfKey(sectionName, "srcX"));
    component.srcY = TStringConversion::stringToInt(ini.valueOfKey(sectionName, "srcY"));
    component.w = TStringConversion::stringToInt(ini.valueOfKey(sectionName, "w"));
    component.h = TStringConversion::stringToInt(ini.valueOfKey(sectionName, "h"));
    component.dummy = TStringConversion::stringToInt(ini.valueOfKey(sectionName, "dummy"));
    
    components.push_back(component);
    
    ++index;
  }
}

void ToysSpriteDef::save(std::string baseName) const {
  std::ostringstream oss;
  for (int index = 0; index < components.size(); index++) {
    oss << "[Component_"
      << TStringConversion::intToString(index)
      << "]"
      << std::endl;
    components.at(index).save(oss);
  }
  TBufStream ofs;
  ofs.writeString(oss.str());
  ofs.save(baseName.c_str());
}

void ToysSpriteDef::read(BlackT::TStream& ifs, int componentCount) {
  for (int i = 0; i < componentCount; i++) {
    Component component;
    component.read(ifs);
    components.push_back(component);
  }
}

void ToysSpriteDef::write(BlackT::TStream& ofs) const {
  for (int index = 0; index < components.size(); index++) {
    components.at(index).write(ofs);
  }
}


}
