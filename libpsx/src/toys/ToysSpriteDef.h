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


class ToysSpriteDef {
public:
/*
  - 4b numentries
  - entry header list:
    - 4b count of subcomponents
      - entries with 1 here are 16 bytes, 2 = 32, etc.?
    - 4b src offset within file
  - entry format (spaced 16 bytes apart regardless of actual size?):
    - 2b x-offset? signed
    - 2b y-offset? signed
    - 2b texpage?
        GP0(E1h) - Draw Mode setting (aka "Texpage")

        0-3   Texture page X Base   (N*64) (ie. in 64-halfword steps)    ;GPUSTAT.0-3
        4     Texture page Y Base   (N*256) (ie. 0 or 256)               ;GPUSTAT.4
        5-6   Semi Transparency     (0=B/2+F/2, 1=B+F, 2=B-F, 3=B+F/4)   ;GPUSTAT.5-6
        7-8   Texture page colors   (0=4bit, 1=8bit, 2=15bit, 3=Reserved);GPUSTAT.7-8
        9     Dither 24bit to 15bit (0=Off/strip LSBs, 1=Dither Enabled) ;GPUSTAT.9
        10    Drawing to display area (0=Prohibited, 1=Allowed)          ;GPUSTAT.10
        11    Texture Disable (0=Normal, 1=Disable if GP1(09h).Bit0=1)   ;GPUSTAT.15
                (Above might be chipselect for (absent) second VRAM chip?)
        12    Textured Rectangle X-Flip   (BIOS does set this bit on power-up...?)
        13    Textured Rectangle Y-Flip   (BIOS does set it equal to GPUSTAT.13...?)
        14-23 Not used (should be 0)
        24-31 Command  (E1h)
    - 2b clut src addr
    - 1b src x within target texture page?
    - 1b src y within target texture page?
    - 1b width?
    - 1b height?*/
  struct Component {
    int dstXOffset;
    int dstYOffset;
    int texpage;
    int clut;
    int srcX;
    int srcY;
    int w;
    int h;
    int dummy;
    
    Component();
    
    void read(BlackT::TStream& ifs);
    void write(BlackT::TStream& ifs) const;
    void save(std::ostream& oss) const;
  };
  
  typedef std::vector<Component> ComponentCollection;
  
  ToysSpriteDef();
  
  void load(std::string baseName);
  void save(std::string baseName) const;
  void read(BlackT::TStream& ifs, int componentCount);
  void write(BlackT::TStream& ofs) const;
  
  ComponentCollection components;
  
protected:
  
};


}
