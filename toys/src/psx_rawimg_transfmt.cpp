#include "util/TBufStream.h"
#include "util/TIfstream.h"
#include "util/TOfstream.h"
#include "util/TStringConversion.h"
#include "util/TFileManip.h"
#include "util/TSort.h"
#include "util/TGraphic.h"
#include "util/TPngConversion.h"
#include "util/TOpt.h"
#include "exception/TException.h"
#include "exception/TGenericException.h"
#include "psx/PsxBitmap.h"
#include <algorithm>
#include <vector>
#include <string>
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;
using namespace BlackT;
//using namespace Discaster;
using namespace Psx;

string as3bHex(int num) {
  string str = TStringConversion::intToString(num,
                  TStringConversion::baseHex).substr(2, string::npos);
  while (str.size() < 3) str = string("0") + str;
  
//  return "<$" + str + ">";
  return str;
}

string as2bHex(int num) {
  string str = TStringConversion::intToString(num,
                  TStringConversion::baseHex).substr(2, string::npos);
  while (str.size() < 2) str = string("0") + str;
  
//  return "<$" + str + ">";
  return str;
}

string as2bHexPrefix(int num) {
  return "$" + as2bHex(num) + "";
}

PsxBitmap::Format getFormatOfNumber(int num) {
  switch (num) {
  case 16:
    return PsxBitmap::format_rgb;
    break;
  case 2:
    return PsxBitmap::format_2bit;
    break;
  case 4:
    return PsxBitmap::format_4bit;
    break;
  case 8:
    return PsxBitmap::format_8bit;
    break;
  default:
    throw TGenericException(T_SRCANDLINE,
                            "getFormatOfNumber()",
                            std::string("Unknown format code: ")
                            + TStringConversion::intToString(num));
    break;
  }
}

int main(int argc, char* argv[]) {
  if (argc < 5) {
    cout << "PlayStation grayscale graphic format converter" << endl;
    cout << "Converts an existing PNG image between pixel formats." << endl;
    cout << "Usage: " << argv[0] << " <infile> <outfile>"
      << " <inbpp> <outbpp>" << endl;
    cout << "Supported BPP values are 2, 4, 8, and 16 (RGB)." << endl;
//    cout << "Options:" << endl;
//    cout << "  -i   Ignore first N bytes of input" << endl;
    
    return 0;
  }
  
  string inFile(argv[1]);
  string outFile(argv[2]);
//  int w = TStringConversion::stringToInt(std::string(argv[3]));
//  int h = TStringConversion::stringToInt(std::string(argv[4]));
  int inBpp = TStringConversion::stringToInt(std::string(argv[3]));
  int outBpp = TStringConversion::stringToInt(std::string(argv[4]));
  
  PsxBitmap::Format inFormat = getFormatOfNumber(inBpp);
  PsxBitmap::Format outFormat = getFormatOfNumber(outBpp);
  
  TGraphic grp;
  TPngConversion::RGBAPngToGraphic(inFile, grp);
  
  PsxBitmap img;
  img.setFormat(inFormat);
  
  TGraphic outGrp;
  if (inFormat == PsxBitmap::format_rgb) {
    img.fromGraphic(grp, true);
  }
  else {
    img.fromGrayscaleGraphic(grp);
  }
  
  TBufStream ofs;
  img.writePixelData(ofs);
  
  double scale = (double)inBpp / (double)outBpp;
  int newW = (double)img.w() * scale;
  
  PsxBitmap outImg;
  ofs.seek(0);
  outImg.readPixelData(ofs, outFormat, newW, img.h());
  
  if (outFormat == PsxBitmap::format_rgb) {
    outImg.toGraphic(outGrp, true, false);
  }
  else {
    outImg.toGrayscaleGraphic(outGrp);
  }
  
  TFileManip::createDirectoryForFile(outFile);
  TPngConversion::graphicToRGBAPng(outFile, outGrp);
  
  return 0;
}
