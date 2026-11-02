#pragma once


#include "util/TStream.h"
#include "psx/PsxBitmap.h"
#include "psx/PsxPalette.h"
#include "toys/ToysSpriteDef.h"
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <fstream>

namespace Psx {


class ToysSpriteSheetDef {
public:
/*
  - 4b numentries
  - entry header list:
    - 4b count of subcomponents
      - entries with 1 here are 16 bytes, 2 = 32, etc.?
    - 4b src offset within file*/
  
  typedef std::vector<ToysSpriteDef> DefCollection;
  
  ToysSpriteSheetDef();
  
  void load(std::string baseName);
  void save(std::string baseName) const;
  void read(BlackT::TStream& ifs);
  void write(BlackT::TStream& ofs) const;
  
  DefCollection defs;
  
protected:
  
};


}
