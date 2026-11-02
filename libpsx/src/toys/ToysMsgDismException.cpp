#include "toys/ToysMsgDismException.h"

using namespace BlackT;

namespace Psx {


ToysMsgDismException::ToysMsgDismException()
  : TException() { };

ToysMsgDismException::ToysMsgDismException(
    const char* nameOfSourceFile__,
    int lineNum__,
    const std::string& source__)
  : TException(nameOfSourceFile__,
               lineNum__,
               source__) { };

ToysMsgDismException::ToysMsgDismException(
    const char* nameOfSourceFile__,
    int lineNum__,
    const std::string& source__,
    const std::string& problem__)
  : TException(nameOfSourceFile__,
               lineNum__,
               source__),
    problem_(problem__) { };

std::string ToysMsgDismException::problem() const {
  return problem_;
}


} 
