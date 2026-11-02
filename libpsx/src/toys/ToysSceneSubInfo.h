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


class ToysSceneSubInfo {
public:
  struct Info {
    int grpPackId;
    int spriteSheetDefId;
    int targetGrpIndex;
    int basePage;
    int numPages;
    int baseGrpX;
    
    Info();
    Info(int grpPackId, int spriteSheetDefId);
    Info(int grpPackId, int spriteSheetDefId, int targetGrpIndex,
         int basePage, int numPages, int baseGrpX);
  };
  
  typedef std::vector<Info> InfoCollection;
  
  static InfoCollection getSceneList();
protected:
  
};


}
