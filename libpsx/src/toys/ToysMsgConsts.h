#pragma once


#include "util/TStream.h"
#include <string>
#include <vector>
#include <map>

namespace Psx {


class ToysMsgConsts {
public:
  const static int opcodeBase = 0xF000;
  const static int opcodeRangeEnd = 0x10000;
  const static int new_opcodeBase = 0x00;
  const static int new_opcodeRangeEnd = 0x10;
  // IDs = 000-088
//  const static int numMaps = 89;
  // IDs = 001-087
//  const static int numTalks = 87;
  
  enum Mode {
    mode_raw = 0,
    mode_scene
  };
  
  // some aspects of the encoding differ depending on the font, so we have to
  // track this
  enum Font {
    font_12x16 = 0,
    font_8x8,
    font_8x16
  };
  
  // 1b sjis sequences are converted to either hiragana or katakana based on
  // this setting (but only for 12x16 and 8x16 fonts)
  enum ShortKanaType {
    shortKanaType_hiragana = 0,
    shortKanaType_katakana,
  };
  
  // shared opcodes that need to be referenced elsewhere
  const static int opcode_F000 = 0xF000;
  const static int opcode_br = 0xF001;
  const static int opcode_clear = 0xF002;
  const static int opcode_speed = 0xF003;
  const static int opcode_wait = 0xF004;
  const static int opcode_pos = 0xF005;
  const static int opcode_color = 0xF006;
  const static int opcode_F007 = 0xF007;
  const static int opcode_portrait = 0xF008;
  const static int opcode_end = 0xFFFF;
  
  const static int transOp_setFont_std = 0xF009;
  const static int transOp_setFont_stdNarrow = 0xF00A;
  const static int transOp_setFont_stdItalic = 0xF00B;
  const static int transOp_setFont_stdBold = 0xF00C;
  
  // HACK: only used for font prerendering.
  // saves me having to set up a separate handling system for "scene mode".
  const static int transOp_setFont_scene = 0xFFFE;
  const static int transOp_setFont_sceneItalic = 0xFFFD;
  
/*  const static int opcode_textModeFull = 0x04;
  const static int opcode_textMode8x8 = 0x05;
  const static int opcode_textModeHalf = 0x06;
  // not truly shared, but we can treat it as such for some purposes
  const static int opcode_restoreTextMode = 0x07;
  const static int opcode_clear = 0x0C;
  const static int opcode_printModeKatakana = 0x0E;
  const static int opcode_printModeHiragana = 0x0F;
  const static int opcode_wait = 0x12;*/
  // only apply to non-system text
//  const static int opcode_wait = 0x40;
//  const static int opcode_space4px = 0x5F;
  
/*  const static int transOp_redirect_FFXXXX = 0x02;
  const static int transOp_redirect_20XXXX = 0x03;
  const static int transOp_redirect_21XXXX = 0x04;
  const static int transOp_redirect_22XXXX = 0x05;
  const static int transOp_redirect_23XXXX = 0x06;
  // reassigning these to non-ascii characters for translation to (hopefully)
  // make life easier
  const static int transOp_wait = 0x0B;
  const static int transOp_br4px = 0x0C;
  const static int transOp_overwriteMode = 0x0E;
  const static int transOp_resetX = 0x0F;
  const static int transOp_setFont = 0x10;
  const static int transOp_setFont_std = 0x1000;
  const static int transOp_setFont_stdItalic = 0x1001;
  const static int transOp_setFont_stdNarrow = 0x1002;*/
  
  static int getOpArgsSize(Mode mode, int opcode);
  static int numDismPreOpLinebreaks(Mode mode, int opcode);
  static int numDismPostOpLinebreaks(Mode mode, int opcode);
  static bool isOp(Mode mode, int opcode);
  static bool isInlineableOp(Mode mode, int opcode);
  
  static Mode modeNameToValue(std::string name);
protected:
  
};


}

