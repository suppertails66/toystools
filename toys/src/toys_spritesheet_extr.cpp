#include "util/TBufStream.h"
#include "util/TIfstream.h"
#include "util/TOfstream.h"
#include "util/TStringConversion.h"
#include "util/TFileManip.h"
#include "util/TGraphic.h"
#include "util/TPngConversion.h"
#include "toys/ToysGrpPack.h"
#include "toys/ToysSpriteSheetDef.h"
#include "toys/ToysSceneSubInfo.h"
#include <cmath>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>

using namespace std;
using namespace BlackT;
using namespace Psx;



// keep this as lazy as possible by doing separate prerendered 4bpp/8bpp
// grayscale versions of the target graphic
TGraphic grp_4bpp;
TGraphic grp_8bpp;



std::string asHex(int value) {
  std::string str = TStringConversion::intToString(value,
    TStringConversion::baseHex);
  str = str.substr(2, std::string::npos);
  return str;
}

std::string as1bHex(int value) {
  std::string str = TStringConversion::intToString(value,
    TStringConversion::baseHex);
  str = str.substr(2, std::string::npos);
  while (str.size() < 2) str = std::string("0") + str;
  return str;
}

string as1bHexPrefix(int num) {
  return "$" + as1bHex(num) + "";
}

string as2bHex(int num) {
  string str = TStringConversion::intToString(num,
                  TStringConversion::baseHex).substr(2, string::npos);
  while (str.size() < 4) str = string("0") + str;
  
//  return "<$" + str + ">";
  return str;
}

string as2bHexPrefix(int num) {
  return "$" + as2bHex(num) + "";
}



void renderVram(ToysGrpPack& src, TGraphic& dst, PsxBitmap::Format fmt) {
  int outW = 4096;
  if (fmt == PsxBitmap::format_8bit) outW = 2048;
  else if (fmt == PsxBitmap::format_rgb) outW = 1024;
  
  dst.resize(outW, 512);
  dst.clearTransparent();
  
  for (const auto& dat: src.graphics) {
    int y = dat.gpuDstHi;
    int x = dat.gpuDstLo;
    
    if (fmt == PsxBitmap::format_4bit) x *= 4;
    else if (fmt == PsxBitmap::format_8bit) x *= 2;
    
    TGraphic grp;
//    dat.bitmapData.toGrayscaleGraphic(grp);
    
    TBufStream temp;
    dat.bitmapData.writePixelData(temp);
    
    int inBpp = 4;
    int outBpp = (fmt == PsxBitmap::format_4bit) ? 4 : 8;
    
    double scale = (double)inBpp / (double)outBpp;
    int newW = (double)dat.bitmapData.w() * scale;
    
    temp.seek(0);
    PsxBitmap bitmap;
    bitmap.readPixelData(temp, fmt, newW, dat.bitmapData.h());
    
    bitmap.toGrayscaleGraphic(grp);
    
    dst.copy(grp, TRect(x, y, 0, 0));
  }
}

void renderPreviewGrp(ToysSpriteDef& def, ToysSpriteDef::Component& component,
    ToysGrpPack& pack, TGraphic& dst) {
//  for (const auto& component: def.components) {
    // 7-8   Texture page colors   (0=4bit, 1=8bit, 2=15bit, 3=Reserved)
    int bppFlags = (component.texpage & 0x0180) >> 7;
    PsxBitmap::Format fmt;
    if (bppFlags == 0) fmt = PsxBitmap::format_4bit;
    else if (bppFlags == 1) fmt = PsxBitmap::format_8bit;
    else fmt = PsxBitmap::format_rgb;
    
    int page = (component.texpage & 0x001F);
    int pageY = ((page & 0x10) >> 4) * 256;
    int pageX = (page & 0x0F) * 256;
    
    if (fmt == PsxBitmap::format_8bit) pageX /= 2;
    else if (fmt == PsxBitmap::format_rgb) pageX /= 4;
    
    const PsxPalette* palP = NULL;
    int palX = (component.clut & 0x003F) * 16;
    int palY = (component.clut & 0x7FC0) >> 6;
    int palNum = 0;
    for (const auto& pal: pack.palettes) {
      if ((pal.gpuDstLo == palX) && (pal.gpuDstHi == palY)) {
        std::cout << "  palNum: " << palNum << std::endl;
        palP = &(pal.paletteData);
        break;
      }
      
      ++palNum;
    }
    
    int x = pageX + component.srcX;
    int y = pageY + component.srcY;
    int w = component.w;
    int h = component.h;
    
//    if (fmt == PsxBitmap::format_8bit) w *= 2;
//    else if (fmt == PsxBitmap::format_8bit) w *= 4;
    
//    std::cerr << x << " " << y << " " << w << " " << h << " " << fmt << std::endl;
    
//    dst.resize(w, h);
    
    TGraphic src;
    src.resize(component.w, component.h);
    src.copy(((fmt == PsxBitmap::format_4bit) ? grp_4bpp : grp_8bpp),
      TRect(0, 0, 0, 0),
      TRect(x, y, w, h));
    
    PsxBitmap bitmap;
    bitmap.setFormat(fmt);
    bitmap.fromGrayscaleGraphic(src);
    
    if (palP == NULL) {
      bitmap.toGrayscaleGraphic(dst);
    }
    else {
      bitmap.setPalette(*palP);
      bitmap.toGraphic(dst, true, false);
    }
    
//  }
}


int main(int argc, char* argv[]) {
  // TEST
/*  ToysSceneSubInfo::InfoCollection sceneList = ToysSceneSubInfo::getSceneList();
  for (ToysSceneSubInfo::InfoCollection::size_type i = 0; i < sceneList.size(); i++) {
    std::cerr << "scene " << i << std::endl;
    
    ToysSceneSubInfo::Info info = sceneList.at(i);
    
    ToysGrpPack grpPack;
    ToysSpriteSheetDef defSheet;
    
    {
      TBufStream ifs;
      ifs.open((std::string("rsrc_raw/FILELINK/")
        + TStringConversion::intToString(info.grpPackId)
        + ".bin").c_str());
      grpPack.read(ifs);
    }
    
    {
      TBufStream ifs;
      ifs.open((std::string("rsrc_raw/FILELINK/")
        + TStringConversion::intToString(info.spriteSheetDefId)
        + ".bin").c_str());
      defSheet.read(ifs);
    }
    
    renderVram(grpPack, grp_4bpp, PsxBitmap::format_4bit);
    renderVram(grpPack, grp_8bpp, PsxBitmap::format_8bit);
    
    // all scenes put subtitle graphics in second graphic, except one(?) that
    // bundles all graphics into a single blob
    int targetGrpIndex = 1;
    if (grpPack.graphics.size() < 2) targetGrpIndex = 0;
    
    std::string outBase = "test_scenespr/";
    outBase += TStringConversion::intToString(i);
    outBase += "/";
  
    for (unsigned int i = 0; i < defSheet.defs.size(); i++) {
      ToysSpriteDef& def = defSheet.defs.at(i);
      int componentNum = 0;
      for (auto& component: def.components) {
        std::string filename = outBase + "prev/prev_"
          + TStringConversion::intToString(i)
          + "-"
          + TStringConversion::intToString(componentNum)
          + ".png";
        
        TGraphic grp;
        renderPreviewGrp(def, component, grpPack, grp);
        
        std::cerr << i << " " << componentNum << " " << component.w << std::endl;
        
        TFileManip::createDirectoryForFile(filename);
        TPngConversion::graphicToRGBAPng(filename, grp);
        
        ++componentNum;
      }
    }
    
    defSheet.save(outBase);
  
    {
      std::string outName = outBase + "preview_vram_4bpp.png";
      TFileManip::createDirectoryForFile(outName);
      TPngConversion::graphicToRGBAPng(outName, grp_4bpp);
    }
  }
  
  return 0;*/

  if (argc < 4) {
    std::cout << "Toys Dream sprite sheet extractor" << std::endl;
    std::cout << "Usage: " << argv[0] << " <spritedeffile> <grpfile> <outprefix>" << std::endl;
    return 0;
  }
  
  std::string spriteDefFileName(argv[1]);
  std::string grpFileName(argv[2]);
  std::string outPrefix(argv[3]);
  
  ToysGrpPack grpPack;
  {
    TBufStream ifs;
    ifs.open(grpFileName.c_str());
    grpPack.read(ifs);
  }
  
  ToysSpriteSheetDef defSheet;
  {
    TBufStream ifs;
    ifs.open(spriteDefFileName.c_str());
    defSheet.read(ifs);
  }
  
  renderVram(grpPack, grp_4bpp, PsxBitmap::format_4bit);
  renderVram(grpPack, grp_8bpp, PsxBitmap::format_8bit);
  
  for (unsigned int i = 0; i < defSheet.defs.size(); i++) {
    std::cout << "sprite " << i << std::endl;
//    TGraphic grp;
//    renderPreviewGrp(def.defs.at(i), grpPack, grp);
    ToysSpriteDef& def = defSheet.defs.at(i);
    int componentNum = 0;
    for (auto& component: def.components) {
      std::cout << "  == component " << componentNum << " == " << std::endl;
      
      std::string filename = outPrefix + "prev/prev_"
        + TStringConversion::intToString(i)
        + "-"
        + TStringConversion::intToString(componentNum)
        + ".png";
      
      TGraphic grp;
      renderPreviewGrp(def, component, grpPack, grp);
      
      TFileManip::createDirectoryForFile(filename);
      TPngConversion::graphicToRGBAPng(filename, grp);
      
      ++componentNum;
    }
    
    std::cout << std::endl;
  }
  
  defSheet.save(outPrefix);
  
  {
    std::string outName = outPrefix + "preview_vram_4bpp.png";
    TFileManip::createDirectoryForFile(outName);
    TPngConversion::graphicToRGBAPng(outName, grp_4bpp);
  }
  
//  {
//    std::string outName = outPrefix + "preview_vram_8bpp.png";
//    TFileManip::createDirectoryForFile(outName);
//    TPngConversion::graphicToRGBAPng(outName, grp_8bpp);
//  }
  
  return 0;
}
