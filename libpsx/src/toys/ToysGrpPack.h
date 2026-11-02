#pragma once


#include "util/TStream.h"
#include "psx/PsxBitmap.h"
#include "psx/PsxPalette.h"
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <fstream>

namespace Psx {


class ToysGrpPack {
public:
/*- 2b count of contained graphics?
- 2b count of contained palettes?
- item identifier list.
  graphics come first, then palettes, all using the same specifier format.
  each entry is:
  - 2b gpu dst lo ("low halfword = offset within line in halfwords? (e.g. 0x200 = 0x400 bytes)")
  - 2b gpu dst hi ("top halfword = line number (0x800-byte "page")?")
  - 2b pitch (width/2 for 8bpp, width/4 for 4bpp)
  - 2b height
  - 4b src bitmap offset within file*/
  struct Item {
    enum Type {
      type_grp,
      type_palette
    };
    
    Type type;
    int gpuDstLo;
    int gpuDstHi;
    int pitch;
    int height;
    
    PsxBitmap bitmapData;
    PsxPalette paletteData;
    
    void readHeader(BlackT::TStream& ifs);
    void writeHeader(BlackT::TStream& ifs) const;
    void saveHeader(std::ostream& oss) const;
    
    void readData(BlackT::TStream& ifs);
  };
  
  typedef std::vector<Item> ItemCollection;
  
  ToysGrpPack();
  
  void load(std::string baseName);
  void save(std::string baseName) const;
  void read(BlackT::TStream& ifs);
  void write(BlackT::TStream& ofs) const;
  
  ItemCollection graphics;
  ItemCollection palettes;
  
protected:
  
};


}
