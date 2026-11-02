#pragma once


#include "util/TStream.h"
#include "util/TGraphic.h"
#include "util/TBitmapFont.h"
#include "util/TThingyTable.h"
#include <string>
#include <vector>
#include <map>
#include <iostream>
#include <fstream>

namespace Psx {


class ToysSceneSubRender {
public:
  struct FontInput {
    enum FontType {
      fontType_std,
      fontType_italic
    };
    
    BlackT::TBitmapFont font_std;
    BlackT::TBitmapFont font_italic;
    
    BlackT::TBitmapFont& getTargetFont(FontType type);
  };
  
  static void render(FontInput& fonts, BlackT::TStream& ifs,
    BlackT::TThingyTable& table, BlackT::TGraphic& dst);
protected:
  const static int lineH = 20;
  
  struct StringSeg {
    FontInput::FontType fontType;
    std::string content;
  };
  
  typedef std::vector<StringSeg> StringSegCollection;
  typedef std::vector<StringSegCollection> LineCollection;
};


}
