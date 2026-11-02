#include "toys/ToysGrpPack.h"
#include "util/TStringConversion.h"
#include "util/TBufStream.h"
#include "util/TParse.h"
#include "util/TFileManip.h"
#include "util/TIniFile.h"
#include "util/TGraphic.h"
#include "util/TPngConversion.h"
#include "exception/TGenericException.h"
#include <iostream>
#include <fstream>

using namespace BlackT;

namespace Psx {


void ToysGrpPack::Item::readHeader(TStream& ifs) {
  gpuDstLo = ifs.readu16le();
  gpuDstHi = ifs.readu16le();
  pitch = ifs.readu16le();
  height = ifs.readu16le();
}

void ToysGrpPack::Item::writeHeader(TStream& ifs) const {
  ifs.writeu16le(gpuDstLo);
  ifs.writeu16le(gpuDstHi);
  ifs.writeu16le(pitch);
  ifs.writeu16le(height);
}

void ToysGrpPack::Item::saveHeader(std::ostream& oss) const {
  oss << "gpuDstLo=" << gpuDstLo << std::endl;
  oss << "gpuDstHi=" << gpuDstHi << std::endl;
  oss << "pitch=" << pitch << std::endl;
  oss << "height=" << height << std::endl;
  oss << "format=";
  if (type == type_palette) {
    oss << "rgb";
  }
  else {
    oss << "4bpp";
  }
  oss << std::endl;
}

void ToysGrpPack::Item::readData(TStream& ifs) {
//  int size = pitch * height;
  
  if (type == type_palette) {
//    bitmapData.setFormat(PsxBitmap::format_rgb);
//    bitmapData.readPixelData(ifs, PsxBitmap::format_rgb, pitch, height);
    int pos = ifs.tell();
    paletteData.read(ifs, pitch * height);
    // for preview image
    ifs.seek(pos);
//    std::cerr << std::hex << pos << std::dec << " " << pitch << " " << height << std::endl;
    bitmapData.readPixelData(ifs, PsxBitmap::format_rgb, pitch, height);
  }
  else {
    bitmapData.readPixelData(ifs, PsxBitmap::format_4bit, pitch * 4, height);
  }
  
  
}

ToysGrpPack::ToysGrpPack()
   { }

void ToysGrpPack::load(std::string baseName) {
  TIniFile ini;
  std::string indexFileName = (baseName + "/index.txt");
  ini.readFile(indexFileName);
  
  for (int j = 0; j < 2; j++) {
    ItemCollection& dst = ((j == 0) ? graphics : palettes);
    std::string baseSrc = baseName;
    if (j == 0) baseSrc += "/grp/";
    else baseSrc += "/pal/";
    
    int idNum = 0;
    while (true) {
      std::string sectionName;
      if (j == 0) sectionName += "Graphic_";
      else sectionName += "Palette_";
      std::string sectionIdString = TStringConversion::intToString(idNum);
      while (sectionIdString.size() < 3)
        sectionIdString = std::string("0") + sectionIdString;
      
      sectionName += sectionIdString;
      
      if (!ini.hasSection(sectionName)) break;
      
      ToysGrpPack::Item newItem;
      newItem.type = ((j == 0) ? Item::type_grp : Item::type_palette);
      
      std::string filename = ini.valueOfKey(sectionName, "filename");
      filename = baseName + "/" + filename;
      
      std::string formatStr = ini.valueOfKey(sectionName, "format");
      PsxBitmap::Format format;
      if (formatStr.compare("rgb") == 0) {
        format = PsxBitmap::format_rgb;
      }
      else if (formatStr.compare("4bpp") == 0) {
        format = PsxBitmap::format_4bit;
      }
      else if (formatStr.compare("8bpp") == 0) {
        format = PsxBitmap::format_8bit;
      }
      else {
        throw TGenericException(T_SRCANDLINE,
                                "ToysGrpPack::load()",
                                std::string("Invalid format type: ")
                                + formatStr);
      }
      
      newItem.bitmapData.setFormat(format);
      newItem.gpuDstLo = TStringConversion::stringToInt(
        ini.valueOfKey(sectionName, "gpuDstLo"));
      newItem.gpuDstHi = TStringConversion::stringToInt(
        ini.valueOfKey(sectionName, "gpuDstHi"));
      newItem.height = TStringConversion::stringToInt(
        ini.valueOfKey(sectionName, "height"));
      
      if (j == 0) {
        TGraphic grp;
        TPngConversion::RGBAPngToGraphic(filename, grp);
        newItem.bitmapData.fromGrayscaleGraphic(grp);
        
        newItem.pitch = newItem.bitmapData.w();
        if (format == PsxBitmap::format_4bit) newItem.pitch /= 4;
        else if (format == PsxBitmap::format_8bit) newItem.pitch /= 2;
      }
      else {
        TBufStream ifs;
        ifs.open(filename.c_str());
        newItem.pitch = (ifs.size() / newItem.height) / 2;
        newItem.paletteData.read(ifs, newItem.pitch);
      }
      
      dst.push_back(newItem);
      
      ++idNum;
    }
  }
}

void ToysGrpPack::save(std::string baseName) const {
  std::string indexFileName = (baseName + "/index.txt");
  TFileManip::createDirectoryForFile(indexFileName);
  std::ofstream oss(indexFileName.c_str());
  
  for (int j = 0; j < 2; j++) {
    const ItemCollection& src = ((j == 0) ? graphics : palettes);
//    std::string baseDst = baseName;
    std::string baseDst;
    if (j == 0) baseDst += "grp/";
    else baseDst += "pal/";
    
    int idNum = 0;
    for (const auto& item: src) {
      std::string sectionName;
      if (j == 0) sectionName += "Graphic_";
      else sectionName += "Palette_";
      std::string sectionIdString = TStringConversion::intToString(idNum);
      while (sectionIdString.size() < 3)
        sectionIdString = std::string("0") + sectionIdString;
      
      std::string outFileNameBase = baseDst + sectionIdString;
      std::string outFileName = outFileNameBase;
      if (j == 0) outFileName += ".png";
      else outFileName += ".bin";
      
      // HACK: jesus christ
      std::string internalFileName = outFileName;
      outFileNameBase = baseName + "/" + outFileNameBase;
      outFileName = baseName + "/" + outFileName;
      
      oss << "[" << sectionName << sectionIdString << "]" << std::endl;
      oss << "filename=" << internalFileName << "" << std::endl;
      item.saveHeader(oss);
      oss << std::endl;
      
      TFileManip::createDirectoryForFile(outFileName);
      
//      std::cerr << outFileName << std::endl;
      
      if (j == 0) {
        TGraphic grp;
        item.bitmapData.toGrayscaleGraphic(grp);
        TPngConversion::graphicToRGBAPng(outFileName, grp);
      }
      else {
        TBufStream ofs;
        item.paletteData.write(ofs, (item.pitch * item.height));
        ofs.save(outFileName.c_str());
        
        TGraphic grp;
        item.bitmapData.toGraphic(grp, true, false);
        TPngConversion::graphicToRGBAPng(outFileNameBase + "_preview.png", grp);
      }
      
      ++idNum;
    }
  }
}

void ToysGrpPack::read(TStream& ifs) {
  int basePos = ifs.tell();
  int numGrp = ifs.readu16le();
  int numPal = ifs.readu16le();
  
  int headerBase = ifs.tell();
  for (int i = 0; i < numGrp; i++) {
    ifs.seek(headerBase + (i * 12));
    Item item;
    item.type = Item::type_grp;
    item.readHeader(ifs);
    
    int offset = ifs.readu32le();
    ifs.seek(basePos + offset);
    item.readData(ifs);
    
    graphics.push_back(item);
  }
  
  headerBase = headerBase + (numGrp * 12);
  for (int i = 0; i < numPal; i++) {
    ifs.seek(headerBase + (i * 12));
    Item item;
    item.type = Item::type_palette;
    item.readHeader(ifs);
    
    int offset = ifs.readu32le();
    ifs.seek(basePos + offset);
    item.readData(ifs);
    
    palettes.push_back(item);
  }
}

void ToysGrpPack::write(BlackT::TStream& ofs) const {
  int basePos = ofs.tell();
  int numGrp = graphics.size();
  int numPal = palettes.size();
  int headerSize = ((numGrp + numPal) * 12) + 4;
  
  int headerBase = basePos + 4;
  int contentBase = basePos + headerSize;
  
  ofs.writeu16le(numGrp);
  ofs.writeu16le(numPal);
  
  for (int i = 0; i < numGrp; i++) {
    ofs.seek(headerBase + (i * 12));
    const auto& item = graphics.at(i);
    
    item.writeHeader(ofs);
    ofs.writeu32le(contentBase);
    
    ofs.seek(contentBase);
    item.bitmapData.writePixelData(ofs);
    contentBase = ofs.tell();
  }
  
  headerBase = headerBase + (numGrp * 12);
  for (int i = 0; i < numPal; i++) {
    ofs.seek(headerBase + (i * 12));
    const auto& item = palettes.at(i);
    
    item.writeHeader(ofs);
    ofs.writeu32le(contentBase);
    
    ofs.seek(contentBase);
//    item.bitmapData.writePixelData(ofs);
    item.paletteData.write(ofs, item.pitch);
    contentBase = ofs.tell();
  }
  
}


}
