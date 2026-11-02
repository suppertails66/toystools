#include "toys/ToysSceneSubRender.h"
#include "util/TStringConversion.h"
#include "util/TBufStream.h"
#include "util/TParse.h"
#include "util/TFileManip.h"
#include "exception/TGenericException.h"
#include <iostream>
#include <fstream>

using namespace BlackT;

namespace Psx {


BlackT::TBitmapFont& ToysSceneSubRender::FontInput::getTargetFont(FontType type) {
  switch (type) {
  case fontType_std:
  default:
    return font_std;
    break;
  case fontType_italic:
    return font_italic;
    break;
  }
}

void ToysSceneSubRender::render(FontInput& fonts, BlackT::TStream& ifs,
    BlackT::TThingyTable& table, BlackT::TGraphic& dst) {
  // parse input into lines consisting of segments targeting a particular font
  LineCollection lines;
  StringSeg currentStringSeg;
  currentStringSeg.fontType = FontInput::fontType_std;
  while (!ifs.eof()) {
    StringSegCollection stringSegs;
    
    std::string entry;
    
    currentStringSeg.content.clear();
    currentStringSeg.fontType = FontInput::fontType_std;
    while (!ifs.eof()) {
      TThingyTable::MatchResult result = table.matchId(ifs);
      if (result.id == -1) {
        throw TGenericException(T_SRCANDLINE,
                                "ToysSceneSubRender::render()",
                                std::string("Unknown character at ")
                                + TStringConversion::intToString(ifs.tell()));
      }
      
      entry = table.getEntry(result.id);
      
      if (entry.compare("[end]") == 0) break;
      if (entry.compare("\\n") == 0) break;
      
      if ((entry.compare("[scene_i]") == 0)) {
        stringSegs.push_back(currentStringSeg);
        currentStringSeg.content.clear();
        currentStringSeg.fontType = FontInput::fontType_italic;
      }
      else if ((entry.compare("[/scene_font]") == 0)) {
        stringSegs.push_back(currentStringSeg);
        currentStringSeg.content.clear();
        currentStringSeg.fontType = FontInput::fontType_std;
      }
      else {
        currentStringSeg.content += entry;
//        fonts.getTargetFont(currentStringSeg.fontType).getGlyphSymbolTable().getEntry(
      }
    }
    
    if (!currentStringSeg.content.empty()) {
      stringSegs.push_back(currentStringSeg);
    }
    
    // NOTE: this check means that lines can't be totally blank
//    if (stringSegs.size() > 0) lines.push_back(stringSegs);
    
    if (entry.compare("[end]") == 0) break;
    lines.push_back(stringSegs);
  }
  
  // render each line
  std::vector<TGraphic> lineGrps;
  int longestLineLen = 0;
  for (const auto& line: lines) {
    TGraphic lineGrp(0, lineH);
    
    int lastChar = -1;
    for (const auto& seg: line) {
      TBitmapFont& font = fonts.getTargetFont(seg.fontType);
      
      TBufStream ifs;
      ifs.writeString(seg.content);
      
      // get first and last characters of segment
      // HACK: very lazy, would more optimally be done in the previous step
      // where we had to scan the strings anyway
      
      ifs.seek(0);
      int firstChar = -1;
      if (ifs.size() > 0) {
//        firstChar = font.getGlyphSymbolTable().matchId(ifs).id;
        int id = font.getGlyphSymbolTable().matchTableEntry(ifs).id;
        if (id == -1) {
          throw TGenericException(T_SRCANDLINE,
                                  "ToysSceneSubRender::render()",
                                  std::string("Unknown firstChar character at ")
                                  + TStringConversion::intToString(ifs.tell()));
        }
        firstChar = id;
      }
      
      int newLastChar = -1;
      while (!ifs.eof()) {
//        newLastChar = font.getGlyphSymbolTable().matchId(ifs).id;
        int id = font.getGlyphSymbolTable().matchTableEntry(ifs).id;
        if (id == -1) {
          throw TGenericException(T_SRCANDLINE,
                                  "ToysSceneSubRender::render()",
                                  std::string("Unknown newLastChar character at ")
                                  + TStringConversion::intToString(ifs.tell())
                                  + " ("
                                  + seg.content
                                  + ")");
        }
        newLastChar = id;
      }
      
      // render content
      
      ifs.seek(0);
      TGraphic grp;
//      std::cerr << "  here: " << seg.content << std::endl;
      font.render(grp, ifs, font.getGlyphSymbolTable());
      
      // apply kerning between last char of prev segment and first char of new
      // one, if possible
      int xOffset = 0;
      if ((lastChar != -1) && (firstChar != -1)) {
        xOffset = font.getKerning(lastChar, firstChar);
      }
      
      // merge the line segments
      TGraphic newLineGrp(lineGrp.w() + grp.w() + xOffset, lineH);
      newLineGrp.clearTransparent();
      // copy existing line content
      newLineGrp.copy(lineGrp, TRect(0, 0, lineGrp.w(), lineGrp.h()));
      // place new content at target location
      grp.regenerateTransparencyModel();
      newLineGrp.blit(grp, TRect(lineGrp.w() + xOffset, 0, grp.w(), grp.h()));
      lineGrp = newLineGrp;
      
      if (lineGrp.w() > longestLineLen) longestLineLen = lineGrp.w();
      if (newLastChar != -1) lastChar = newLastChar;
    }
    
//    if (lineGrp.w() > 0) {
      lineGrps.push_back(lineGrp);
//    }
  }
  
  // merge rendered lines into final output graphic
  dst.resize(longestLineLen, lineGrps.size() * lineH);
  dst.clearTransparent();
  int lineNum = 0;
  for (const auto& lineGrp: lineGrps) {
    dst.copy(lineGrp, TRect(0, (lineNum * lineH), lineGrp.w(), lineGrp.h()));
    ++lineNum;
  }
}


}
