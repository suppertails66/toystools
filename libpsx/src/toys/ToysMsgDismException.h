#ifndef TOYSMSGDISMEXCEPTION_H
#define TOYSMSGDISMEXCEPTION_H


#include "exception/TException.h"
#include <exception>
#include <string>

namespace Psx {


class ToysMsgDismException : public BlackT::TException {
public:
  
  ToysMsgDismException();
  
  ToysMsgDismException(const char* nameOfSourceFile__,
                              int lineNum__,
                              const std::string& source__);
  
  ToysMsgDismException(const char* nameOfSourceFile__,
                              int lineNum__,
                              const std::string& source__,
                              const std::string& problem__);
  
  std::string problem() const;
  
protected:
  
  std::string problem_;
  
};


}


#endif
