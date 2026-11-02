#include "toys/ToysMsgConsts.h"
#include "toys/ToysMsgConstsRaw.h"
#include "toys/ToysMsgDismException.h"
#include "util/TStringConversion.h"
#include "util/TBufStream.h"
#include "util/TParse.h"
#include "exception/TGenericException.h"
#include <iostream>

using namespace BlackT;

namespace Psx {


int ToysMsgConsts::getOpArgsSize(Mode mode, int opcode) {
  switch (mode) {
  case mode_raw:
    return ToysMsgConstsRaw::getOpArgsSize(opcode);
    break;
//  case mode_prep:
//    return ToysMsgConstsPrep::getOpArgsSize(opcode);
//    break;
  case mode_scene:
    // HACK: we just need this so toys_scriptbuild's dictionary compressor
    // can handle linebreaks correctly, so always return 0
    return 0;
    break;
  default:
    throw ToysMsgDismException(T_SRCANDLINE,
                                "ToysMsgConsts::getOpArgsSize()",
                                std::string("invalid mode: ")
                                  + TStringConversion::intToString(mode,
                                      TStringConversion::baseHex));
    break;
  }
}

int ToysMsgConsts::numDismPreOpLinebreaks(Mode mode, int opcode) {
  switch (mode) {
  case mode_raw:
    return ToysMsgConstsRaw::numDismPreOpLinebreaks(opcode);
    break;
  default:
    throw ToysMsgDismException(T_SRCANDLINE,
                                "ToysMsgConsts::numDismPreOpLinebreaks()",
                                std::string("invalid mode: ")
                                  + TStringConversion::intToString(mode,
                                      TStringConversion::baseHex));
    break;
  }
}

int ToysMsgConsts::numDismPostOpLinebreaks(Mode mode, int opcode) {
  switch (mode) {
  case mode_raw:
    return ToysMsgConstsRaw::numDismPostOpLinebreaks(opcode);
    break;
  default:
    throw ToysMsgDismException(T_SRCANDLINE,
                                "ToysMsgConsts::numDismPostOpLinebreaks()",
                                std::string("invalid mode: ")
                                  + TStringConversion::intToString(mode,
                                      TStringConversion::baseHex));
    break;
  }
}

bool ToysMsgConsts::isOp(Mode mode, int opcode) {
  switch (mode) {
  case mode_raw:
    return ToysMsgConstsRaw::isOp(opcode);
    break;
  case mode_scene:
    // HACK
    return (opcode < 0x20);
    break;
  default:
    throw ToysMsgDismException(T_SRCANDLINE,
                                "ToysMsgConsts::isOp()",
                                std::string("invalid mode: ")
                                  + TStringConversion::intToString(mode,
                                      TStringConversion::baseHex));
    break;
  }
}

bool ToysMsgConsts::isInlineableOp(Mode mode, int opcode) {
  switch (mode) {
  case mode_raw:
    return ToysMsgConstsRaw::isInlineableOp(opcode);
    break;
  default:
    throw ToysMsgDismException(T_SRCANDLINE,
                                "ToysMsgConsts::isInlineableOp()",
                                std::string("invalid mode: ")
                                  + TStringConversion::intToString(mode,
                                      TStringConversion::baseHex));
    break;
  }
}

ToysMsgConsts::Mode ToysMsgConsts::modeNameToValue(std::string name) {
  if (name.compare("raw") == 0) return mode_raw;
  else if (name.compare("scene") == 0) return mode_scene;
  else {
    throw TGenericException(T_SRCANDLINE,
                            "ToysMsgConsts::modeNameToValue()",
                            std::string("Invalid mode name: ")
                              + name);
  }
  
  return mode_raw;
}




}
