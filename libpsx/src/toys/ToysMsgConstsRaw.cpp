#include "toys/ToysMsgConstsRaw.h"
#include "toys/ToysMsgDismException.h"
#include "toys/ToysMsgConsts.h"
#include "util/TStringConversion.h"
#include "util/TBufStream.h"
#include "util/TParse.h"
#include <iostream>

using namespace BlackT;

namespace Psx {


int ToysMsgConstsRaw::getOpArgsSize(int opcode) {
//  if ((opcode < opcodeBase) || (opcode >= opcodeRangeEnd)) {
  if (!isOp(opcode)) {
    throw ToysMsgDismException(T_SRCANDLINE,
                                "ToysMsgConstsRaw::getOpArgsSize()",
                                std::string("invalid opcode: ")
                                  + TStringConversion::intToString(opcode,
                                      TStringConversion::baseHex));
  }
  
  switch (opcode) {
  case ToysMsgConsts::opcode_speed:
  case ToysMsgConsts::opcode_color:
    return 2;
    break;
  case ToysMsgConsts::opcode_pos:
  case ToysMsgConsts::opcode_portrait:
    return 4;
    break;
  default:
    return 0;
    break;
  }
}

int ToysMsgConstsRaw::numDismPreOpLinebreaks(int opcode) {
  if (!isOp(opcode)) {
    throw ToysMsgDismException(T_SRCANDLINE,
                                "ToysMsgConstsRaw::getOpArgsSize()",
                                std::string("invalid opcode: ")
                                  + TStringConversion::intToString(opcode,
                                      TStringConversion::baseHex));
  }
  
  switch (opcode) {
  default:
    return 0;
    break;
  }
}

int ToysMsgConstsRaw::numDismPostOpLinebreaks(int opcode) {
  if (!isOp(opcode)) {
    throw ToysMsgDismException(T_SRCANDLINE,
                                "ToysMsgConstsRaw::getOpArgsSize()",
                                std::string("invalid opcode: ")
                                  + TStringConversion::intToString(opcode,
                                      TStringConversion::baseHex));
  }
  
  switch (opcode) {
  case ToysMsgConsts::opcode_br:
    return 1;
    break;
  case ToysMsgConsts::opcode_clear:
  case ToysMsgConsts::opcode_pos:
    return 2;
    break;
  default:
    return 0;
    break;
  }
}

bool ToysMsgConstsRaw::isOp(int opcode) {
//  if ((opcode == transOp_setFont_std)
//      || (opcode == transOp_setFont_stdItalic)
//      || (opcode == transOp_setFont_stdNarrow)) return true;
  if ((opcode >= ToysMsgConsts::opcodeBase)
      && (opcode < ToysMsgConsts::opcodeRangeEnd)) return true;
  
  return false;
}

bool ToysMsgConstsRaw::isInlineableOp(int opcode) {
  switch (opcode) {
  case ToysMsgConsts::opcode_F000:
  case ToysMsgConsts::opcode_br:
  case ToysMsgConsts::opcode_speed:
//  case ToysMsgConsts::opcode_wait:
  case ToysMsgConsts::opcode_pos:
  case ToysMsgConsts::opcode_color:
  case ToysMsgConsts::opcode_F007:
//  case ToysMsgConsts::opcode_portrait:
    return true;
    break;
  default:
    return false;
    break;
  }
}


}
