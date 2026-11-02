#include "toys/ToysSubString.h"
#include "toys/ToysMsgConsts.h"
#include "util/TStringConversion.h"
#include "util/TBufStream.h"
#include "util/TParse.h"
#include "util/TSjis.h"
#include "exception/TGenericException.h"
#include <iostream>

using namespace BlackT;

namespace Psx {


ToysSubString::ToysSubString()
  : visible(false),
    portrait(-1) { }


}
