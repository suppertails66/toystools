#include "toys/ToysScriptReader.h"
#include "toys/ToysMsgConsts.h"
#include "toys/ToysSceneSubInfo.h"
#include "toys/ToysSceneSubRender.h"
#include "toys/ToysSpriteSheetDef.h"
#include "toys/ToysGrpPack.h"
#include "util/TBufStream.h"
#include "util/TIfstream.h"
#include "util/TOfstream.h"
#include "util/TGraphic.h"
#include "util/TStringConversion.h"
#include "util/TFileManip.h"
#include "util/TPngConversion.h"
#include "util/TFreeSpace.h"
#include "util/TBitmapFont.h"
#include "util/TStringSearch.h"
#include <map>
#include <unordered_map>
#include <cctype>
#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <fstream>

// if 1, and the file (outPrefix + "script_dictionary.bin") exists, then
// that existing dictionary will be read in instead of generating a new one.
// note that the "simple" byte-pair compression dictionary used for other
// things is regenerated regardless.
#define USE_CACHED_DICTIONARY_IF_AVAILABLE 1

using namespace std;
using namespace BlackT;
using namespace Psx;

const static int textCharsStart = 0x10;
const static int textCharsEnd = textCharsStart + 0x70;
// F000+ is reserved for opcodes
const static int textEncodingMax = 0xF0;
const static int maxDictionarySymbols = textEncodingMax - textCharsEnd;

TThingyTable tableStd;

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

std::string getNumStr(int num) {
  std::string str = TStringConversion::intToString(num);
  while (str.size() < 2) str = string("0") + str;
  return str;
}

std::string getHexByteNumStr(int num) {
  std::string str = TStringConversion::intToString(num,
    TStringConversion::baseHex).substr(2, string::npos);
  while (str.size() < 2) str = string("0") + str;
  return string("$") + str;
}

std::string getHexWordNumStr(int num) {
  std::string str = TStringConversion::intToString(num,
    TStringConversion::baseHex).substr(2, string::npos);
  while (str.size() < 4) str = string("0") + str;
  return string("$") + str;
}

void binToDcb(TStream& ifs, std::ostream& ofs) {
  int constsPerLine = 16;
  
  while (true) {
    if (ifs.eof()) break;
    
    ofs << "    .db ";
    
    for (int i = 0; i < constsPerLine; i++) {
      if (ifs.eof()) break;
      
      TByte next = ifs.get();
      ofs << as1bHexPrefix(next);
      if (!ifs.eof() && (i != constsPerLine - 1)) ofs << ",";
    }
    
    ofs << std::endl;
  }
}

typedef std::vector<std::string> FileList;

void readFileList(std::string filename, FileList& dst) {
  TBufStream ifs;
  ifs.open(filename.c_str());
  while (!ifs.eof()) {
    std::string line;
    ifs.getLine(line);
    if (line.empty()) continue;
    
    dst.push_back(line);
    
//    if (ifs.eof()) break;
  }
}

//==============================================================
// compressor
//==============================================================

typedef std::map<std::string, int> UseCountTable;
//typedef std::map<std::string, double> EfficiencyTable;
typedef std::map<double, std::string> EfficiencyTable;

ToysMsgConsts::Mode getModeFromFontName(std::string name) {
/*  if ((name.compare("std_prep") == 0)
      || (name.compare("narrow_prep") == 0)
      || (name.compare("bold_prep") == 0)) {
    return ToysMsgConsts::mode_prep;
  }
  else if ((name.compare("std_raw") == 0)
      || (name.compare("narrow_raw") == 0)
      || (name.compare("bold_raw") == 0)) {
    return ToysMsgConsts::mode_raw;
  }*/
/*  if ((name.compare("std") == 0)) {
    return ToysMsgConsts::mode_raw;
  }
  else if ((name.compare("scene") == 0)) {
    return ToysMsgConsts::mode_scene;
  }*/
  if ((name.compare("scene") == 0)) {
    return ToysMsgConsts::mode_scene;
  }
  else // if ((name.compare("std") == 0))
  {
    return ToysMsgConsts::mode_raw;
  }
  
  throw TGenericException(T_SRCANDLINE,
                          "getModeFromFontName()",
                          std::string("Unknown font name: ")
                            + name);
}

bool isCompressible(std::string& str, ToysMsgConsts::Mode mode,
                    bool recursive = false) {
  for (int i = 0; i < str.size(); i++) {
 /*   if (mode == ToysMsgConsts::mode_prep) {
      if (
        ((unsigned char)str[i] != 0x04)
        && ((unsigned char)str[i] != 0x05)
        && ((unsigned char)str[i] != 0x06)
        && ((unsigned char)str[i] != 0x07)
        && ((unsigned char)str[i] != 0x0C)
        && ((unsigned char)str[i] != 0x0D)
        && ((unsigned char)str[i] != 0x0E)
        && ((unsigned char)str[i] != 0x0F)
        && ((unsigned char)str[i] != 0x12)
        && ((unsigned char)str[i] != 0x14)
        && ((unsigned char)str[i] != 0x16)
        && ((unsigned char)str[i] != 0x17)
        && ((unsigned char)str[i] != 0x18)
        && ((unsigned char)str[i] != 0x19)
        && ((unsigned char)str[i] != 0x1A)
        && ((unsigned char)str[i] != 0x1B)
        && ((unsigned char)str[i] < textCharsStart)
        ) {
        return false;
      }
    }
    else {*/
      if ((unsigned char)str[i] < textCharsStart) return false;
//    }
    
    if (!recursive) {
      if ((unsigned char)str[i] >= textCharsEnd) return false;
    }
    else {
      // HACK: no recursive multi-byte compression sequences
//      if ((unsigned char)str[i] == 0xFF) return false;
    }
    
    // HACK: don't compress ASCII digits, which are used for VARDIGIT params
//    if ((str[i] >= '0') && (str[i] <= '9')) return false;
    
//    if ((unsigned char)str[i] == fontEmphToggleOp) return false;
  }
  
  return true;
}

void addStringToUseCountTable(std::string& input,
                        UseCountTable& useCountTable,
                        int minLength, int maxLength,
                        ToysMsgConsts::Mode mode,
                        bool recursive = false) {
  int total = input.size() - minLength;
  if (total <= 0) return;
  
  for (int i = 0; i < total; ) {
    int basePos = i;
    for (int j = minLength; j < maxLength; j++) {
      int length = j;
      if (basePos + length >= input.size()) break;
      
      std::string str = input.substr(basePos, length);
      
      // HACK: avoid analyzing parameters of control sequences
      // the ops themselves are already ignored in the isCompressible check;
      // we just check when an op enters into the first byte of the string,
      // then advance the check position so the parameter byte will
      // never be considered
//      if ((str.size() > 0) && ((unsigned char)str[0] < textCharsStart)) {
//        unsigned char value = str[0];
//        if ((value == 0x02) // "L"
//            || (value == 0x05) // "P"
//            || (value == 0x06)) { // "W"
//          // skip the argument byte
//          i += 1;
//        }
//        break;
//      }
      if (str.size() > 0) {
        unsigned char value = str[0];
        if (ToysMsgConsts::isOp(mode, value)) {
          // skip the arguments
          i += ToysMsgConsts::getOpArgsSize(mode, value);
          break;
        }
        // HACK: skip 2-byte compression sequences
//        else if (value == 0xFF) {
//          i += 1;
//          break;
//        }
      }
      
      if (!isCompressible(str, mode, recursive)) break;
      
      ++(useCountTable[str]);
    }
    
    // skip literal arguments to ops
//    if ((unsigned char)input[i] < textCharsStart) {
//      ++i;
//      int opSize = numOpParamWords((unsigned char)input[i]);
//      i += opSize;
//    }
//    else {
//      ++i;
//    }
    ++i;
  }
}

void addRegionsToUseCountTable(ToysScriptReader::NameToRegionMap& input,
                        UseCountTable& useCountTable,
                        int minLength, int maxLength,
                        bool recursive = false) {
  for (ToysScriptReader::NameToRegionMap::iterator it = input.begin();
       it != input.end();
       ++it) {
    ToysScriptReader::ResultCollection& results = it->second.strings;
    for (ToysScriptReader::ResultCollection::iterator jt = results.begin();
         jt != results.end();
         ++jt) {
//      std::cerr << jt->srcOffset << std::endl;
      if (jt->isLiteral) continue;
      if (jt->isNotCompressible) continue;
      
      ToysMsgConsts::Mode mode = getModeFromFontName(jt->finalFontName);
      
      addStringToUseCountTable(jt->str, useCountTable,
                               minLength, maxLength,
                               mode, recursive);
    }
  }
}

void buildEfficiencyTable(UseCountTable& useCountTable,
                        EfficiencyTable& efficiencyTable,
                        std::unordered_map<int, int>& recursionDepthMap,
                        int dictCodeLen = 1,
                        int maxRecursionDepth = -1) {
  for (UseCountTable::iterator it = useCountTable.begin();
       it != useCountTable.end();
       ++it) {
    std::string str = it->first;
    // penalize by 1 byte (length of the dictionary code)
    double strLen = str.size() - dictCodeLen;
    double uses = it->second;
//    efficiencyTable[str] = strLen / uses;
    
    if (maxRecursionDepth != -1) {
      bool limitReached = false;
      for (const auto c: str) {
        int val = (unsigned char)c;
        auto findIt = recursionDepthMap.find(val);
        // stop if any entry in the string exceeds the max recursion depth
        if ((findIt != recursionDepthMap.end())
            && (findIt->second >= maxRecursionDepth)) {
          limitReached = true;
          break;
        }
      }
      
      if (limitReached) continue;
    }
    
    // wow i'm dumb
//    efficiencyTable[strLen / uses] = str;
    // TODO: prefer shorter strings if equally efficient
    if (strLen == 0) continue;
    efficiencyTable[(double)1 / (strLen * uses)] = str;
  }
}

void applyDictionaryEntry(std::string entry,
                          ToysScriptReader::NameToRegionMap& input,
                          std::string replacement) {
  for (ToysScriptReader::NameToRegionMap::iterator it = input.begin();
       it != input.end();
       ++it) {
    ToysScriptReader::ResultCollection& results = it->second.strings;
    int index = -1;
    for (ToysScriptReader::ResultCollection::iterator jt = results.begin();
         jt != results.end();
         ++jt) {
      ++index;
      
      if (jt->isNotCompressible) continue;
      
      // HACK: set mode based on whatever the final font was
      ToysMsgConsts::Mode mode = getModeFromFontName(jt->finalFontName);
      
      std::string str = jt->str;
      if (str.size() < entry.size()) continue;
      
      std::string newStr;
      int i;
      for (i = 0; i < str.size() - entry.size(); ) {
        if (ToysMsgConsts::isOp(mode, (unsigned char)str[i])) {
//          int numParams = numOpParamWords((unsigned char)str[i]);
//          
//          newStr += str[i];
//          for (int j = 0; j < numParams; j++) {
//            newStr += str[i + 1 + j];
//          }
//          
//          ++i;
//          i += numParams;
          
//          newStr += str[i];
//          ++i;
//          continue;
          
          int numParams = ToysMsgConsts::getOpArgsSize(mode, (unsigned char)str[i]);
          newStr += str[i++];
          for (int j = 0; j < numParams; j++) {
            newStr += str[i + j];
          }
          i += numParams;
          
          continue;
        }
        
        if (entry.compare(str.substr(i, entry.size())) == 0) {
          newStr += replacement;
          i += entry.size();
        }
        else {
          newStr += str[i];
          ++i;
        }
      }
      
      while (i < str.size()) newStr += str[i++];
      
      jt->str = newStr;
    }
  }
}

// FIXME: come now, explain to me why LOWERING the max recursion depth
// is INCREASING the efficiency of the compression.
// i've clearly screwed something up here.
void generateCompressionDictionary(
    ToysScriptReader::NameToRegionMap& results,
    std::string outputDictFileName,
    int minLen = 2,
    int lenLimit = 4,
    bool recursive = true,
    int maxRecursionDepth = -1) {
  
  // TODO: if further compaction is desired, FF could be reserved for an
  // extended (multi-byte) compression sequence, where e.g. FF 80+ targets
  // additional entries. (which need to be at least 3 bytes each to be
  // efficient. would we need to rework things to check the efficiency
  // of assigning each command to a single vs. multi-byte sequence?)
  // but i don't believe we'll need such a scheme here, so i'm not planning
  // to bother.
  
  TBufStream dictOfs;
  std::unordered_map<int, int> recursionDepthMap;
  for (int i = 0; i < maxDictionarySymbols; i++) {
//    cerr << i << endl;
    UseCountTable useCountTable;
    addRegionsToUseCountTable(results, useCountTable,
      minLen, lenLimit, recursive);
    EfficiencyTable efficiencyTable;
    buildEfficiencyTable(useCountTable, efficiencyTable, recursionDepthMap,
      1, maxRecursionDepth);
    
//    std::cout << efficiencyTable.begin()->first << std::endl;
    
    // if no compressions are possible, give up
    if (efficiencyTable.empty()) break;
    
    std::string symToReplace = efficiencyTable.begin()->second;
    int symbol = i + textCharsEnd;
    
    int recursionDepth = -1;
    for (const auto c: symToReplace) {
      int val = (unsigned char)c;
/*      if (val >= textCharsEnd) {
        if (recursionDepthMap.find(val) == recursionDepthMap.end()) {
          recursionDepthMap[val] = 1;
        }
        else {
          ++(recursionDepthMap[val]);
        }
      }*/
//      std::cerr << "x: " << std::hex << val << std::endl;
      auto findIt = recursionDepthMap.find(val);
      if ((findIt != recursionDepthMap.end())
          && (findIt->second > recursionDepth)) {
        recursionDepth = findIt->second;
      }
    }
    ++recursionDepth;
    recursionDepthMap[symbol] = recursionDepth;
//    std::cerr << "x2: " << std::hex << recursionDepthMap[symbol] << std::endl;
    
    applyDictionaryEntry(efficiencyTable.begin()->second,
                         results,
                         std::string() + (char)symbol);
    
    // debug
    TBufStream temp;
    temp.writeString(efficiencyTable.begin()->second);
    temp.seek(0);
    std::cout << std::hex << i << " (" << recursionDepth << ")" << ": ";
    binToDcb(temp, cout);
//    std::cout << "\"";
//    while (!temp.eof()) {
//      std::cout << table.getEntry(temp.get());
//    }
//    std::cout << "\"" << std::endl;
    
    dictOfs.writeString(efficiencyTable.begin()->second);
    // FIXME: relies on 0 as fill char
    dictOfs.alignToBoundary(lenLimit - 1);
  }
  
/*  for (int i = 0; i < 0x80; i++) {
//    cerr << i << endl;
    UseCountTable useCountTable;
    addRegionsToUseCountTable(results, useCountTable, 3, 5, false);
    EfficiencyTable efficiencyTable;
    buildEfficiencyTable(useCountTable, efficiencyTable, 2);
    
//    std::cout << efficiencyTable.begin()->first << std::endl;
    
    // if no compressions are possible, give up
    if (efficiencyTable.empty()) break;
    
//    int symbol = i;
    int symbol1 = 0xFF;
    int symbol2 = i;
    applyDictionaryEntry(efficiencyTable.begin()->second,
                         results,
                         std::string() + (char)symbol1 + (char)symbol2);
    
    // debug
    TBufStream temp;
    temp.writeString(efficiencyTable.begin()->second);
    temp.seek(0);
    std::cout << std::hex << i << ": ";
    binToDcb(temp, cout);
//    std::cout << "\"";
//    while (!temp.eof()) {
//      std::cout << table.getEntry(temp.get());
//    }
//    std::cout << "\"" << std::endl;
    
    dictOfs.writeString(efficiencyTable.begin()->second);
  }*/
  
/*  for (int i = 0x80; i < 0x100; i++) {
//    cerr << i << endl;
    UseCountTable useCountTable;
    addRegionsToUseCountTable(results, useCountTable, 4, 5, true);
    EfficiencyTable efficiencyTable;
    buildEfficiencyTable(useCountTable, efficiencyTable, 2);
    
//    std::cout << efficiencyTable.begin()->first << std::endl;
    
    // if no compressions are possible, give up
    if (efficiencyTable.empty()) break;
    
//    int symbol = i;
    int symbol1 = 0xFF;
    int symbol2 = i;
    applyDictionaryEntry(efficiencyTable.begin()->second,
                         results,
                         std::string() + (char)symbol1 + (char)symbol2);
    
    // debug
    TBufStream temp;
    temp.writeString(efficiencyTable.begin()->second);
    temp.seek(0);
    std::cout << std::hex << i << ": ";
    binToDcb(temp, cout);
//    std::cout << "\"";
//    while (!temp.eof()) {
//      std::cout << table.getEntry(temp.get());
//    }
//    std::cout << "\"" << std::endl;
    
    dictOfs.writeString(efficiencyTable.begin()->second);
  }*/
  
//  dictOfs.save((outPrefix + "dictionary.bin").c_str());
  dictOfs.save(outputDictFileName.c_str());
}

// merge a set of NameToRegionMaps into a single NameToRegionMap
void mergeResultMaps(
    std::vector<ToysScriptReader::NameToRegionMap*>& allSrcPtrs,
    ToysScriptReader::NameToRegionMap& dst) {
  int targetOutputId = 0;
  for (std::vector<ToysScriptReader::NameToRegionMap*>::iterator it
        = allSrcPtrs.begin();
       it != allSrcPtrs.end();
       ++it) {
    ToysScriptReader::NameToRegionMap& src = **it;
    for (ToysScriptReader::NameToRegionMap::iterator jt = src.begin();
         jt != src.end();
         ++jt) {
      if (jt->second.propertyIsTrue("uncompressible")) continue;
      dst[TStringConversion::intToString(targetOutputId++)] = jt->second;
    }
  }
}

// undo the effect of mergeResultMaps(), applying any changes made to
// the merged maps back to the separate originals
void unmergeResultMaps(
    ToysScriptReader::NameToRegionMap& src,
    std::vector<ToysScriptReader::NameToRegionMap*>& allSrcPtrs) {
  int targetInputId = 0;
  for (std::vector<ToysScriptReader::NameToRegionMap*>::iterator it
        = allSrcPtrs.begin();
       it != allSrcPtrs.end();
       ++it) {
    ToysScriptReader::NameToRegionMap& dst = **it;
    for (ToysScriptReader::NameToRegionMap::iterator jt = dst.begin();
         jt != dst.end();
         ++jt) {
      if (jt->second.propertyIsTrue("uncompressible")) continue;
      jt->second = src[TStringConversion::intToString(targetInputId++)];
    }
  }
}

//==============================================================
// export functions
//==============================================================

void outputPrefixedStringInclude(std::ostream& includeOfs,
    std::string prefix, std::string name, std::string value) {
  includeOfs << "  " << prefix << name
    << " equ \"" << value << "\""
    << std::endl;
}

void outputPrefixedNumInclude(std::ostream& includeOfs,
    std::string prefix, std::string name, int value) {
  if (value >= 0) {
    includeOfs << "  " << prefix << name
      << " equ " << TStringConversion::intToString(value, TStringConversion::baseHex)
      << std::endl;
  }
  else {
    includeOfs << "  " << prefix << name
      << " equ " << TStringConversion::intToString(value, TStringConversion::baseDec)
      << std::endl;
  }
}

void readScript(std::string filename, ToysScriptReader::NameToRegionMap& dst,
                std::string localeId) {
  TBufStream ifs;
  ifs.open(filename.c_str());
  ToysScriptReader(ifs, dst, localeId)();
}

void exportGenericString(ToysScriptReader::ResultString& str,
                         std::string prefix, bool omitEmpty = false) {
  if (omitEmpty && (str.str.size() <= 0)) return;
  
  std::string outName = prefix + str.id + ".bin";
  TFileManip::createDirectoryForFile(outName);
  
  TBufStream ofs;
  ofs.writeString(str.str);
  
  if (!str.propertyIsTrue("noTerminator")) {
    ofs.writeu8(ToysMsgConsts::opcode_end);
  }
  
  if (ofs.size() <= 0) return;
  
  ofs.save(outName.c_str());
}

void exportGenericRegion(ToysScriptReader::ResultCollection& results,
                         std::string prefix, bool omitEmpty = false) {
  for (ToysScriptReader::ResultCollection::iterator it = results.begin();
       it != results.end();
       ++it) {
//    if (it->str.size() <= 0) continue;
    ToysScriptReader::ResultString& str = *it;
    exportGenericString(str, prefix, omitEmpty);
  }
}

void exportGenericRegionWithIncludes(
    ToysScriptReader::ResultCollection& results,
    std::string prefix,
    std::ostream& includeOfs, std::string mapIncNameStr,
    std::string nameSuffix) {
  exportGenericRegion(results, prefix);
  
  int index = 0;
  for (auto& str: results) {
    outputPrefixedStringInclude(includeOfs, mapIncNameStr,
      nameSuffix + TStringConversion::intToString(index++),
      prefix + str.id + ".bin");
  }
}

void exportGenericRegionMap(ToysScriptReader::NameToRegionMap& results,
                         std::string prefix) {
  for (auto it: results) {
    exportGenericRegion(it.second.strings, prefix);
  }
}

std::string strIdToLabel(std::string str) {
  for (auto& c: str) if (c == '-') c = '_';
  return str;
}

void mergeIntoRegion(ToysScriptReader::ResultRegion& dst,
                     const ToysScriptReader::ResultRegion& src) {
  for (const auto& str: src.strings) {
    dst.strings.push_back(str);
  }
}

void mergeIntoRegionIfExists(ToysScriptReader::ResultRegion& dst,
                             const ToysScriptReader::NameToRegionMap& regions,
                             std::string regionName) {
  auto findIt = regions.find(regionName);
  if (findIt == regions.end()) return;
  mergeIntoRegion(dst, findIt->second);
}
  
/*void exportAsmStringUnbackground(ToysScriptReader::ResultRegion& region,
    std::string outFileName, std::string targetMetabankName,
    int bankOffset, int loadAddr) {
  
  std::ostringstream oss;
  
  for (const auto& item: region.strings) {
    int mappedAddr = (item.originalOffset - (bankOffset * 0x2000));
    if (mappedAddr < 0) {
      throw TGenericException(T_SRCANDLINE,
                              "exportAsmUnbackground()",
                              "bad offset");
    }
    mappedAddr += loadAddr;
    
    oss << "  unbackgroundMetabank \"" << targetMetabankName << "\""
      << "," << as2bHexPrefix(mappedAddr)
      << "," << as2bHexPrefix(mappedAddr + item.originalSize - 1)
      << std::endl;
  }
  
  TBufStream ofs;
  ofs.writeString(oss.str());
  TFileManip::createDirectoryForFile(outFileName);
  ofs.save(outFileName.c_str());
}
  
void exportAsmStringTable(ToysScriptReader::ResultRegion& region,
    std::string outFileName, std::string labelPrefix = "") {
  
  std::ostringstream oss;
  
  for (const auto& item: region.strings) {
    TBufStream ofs;
    ofs.writeString(item.str);
    ofs.put(0x00);
    ofs.seek(0);
    
    oss << "  " << labelPrefix << strIdToLabel(item.id) << ":" << std::endl;
    binToDcb(ofs, oss);
  }
  
  TBufStream ofs;
  ofs.writeString(oss.str());
  TFileManip::createDirectoryForFile(outFileName);
  ofs.save(outFileName.c_str());
}
  
void exportAsmStringGenerator(ToysScriptReader::ResultRegion& region,
    std::string outFileName, std::string targetMetabankName,
    std::string labelPrefix = "") {
  
  std::ostringstream oss;
  
  int num = 0;
  for (const auto& item: region.strings) {
    TBufStream ofs;
    ofs.writeString(item.str);
    ofs.put(0x00);
    ofs.seek(0);
    
    oss << ".section \"" << targetMetabankName << " hardcoded strings "
      << num
      << "\""
      << " BANK metabank_" << targetMetabankName << " FREE" << std::endl;
    
    oss << "  " << labelPrefix << strIdToLabel(item.id) << ":" << std::endl;
    binToDcb(ofs, oss);
    
    oss << ".ends" << std::endl;
    
    ++num;
  }
  
  TBufStream ofs;
  ofs.writeString(oss.str());
  TFileManip::createDirectoryForFile(outFileName);
  ofs.save(outFileName.c_str());
}
  
void exportAsmStringOverwrite(ToysScriptReader::ResultRegion& region,
    std::string outFileName, std::string targetMetabankName,
    int bankOffset, int loadAddr) {
  
  std::ostringstream oss;
  
  for (const auto& item: region.strings) {
    int num = 0;
    while (true) {
      std::string name = std::string("hardcoded_ref_")
        + TStringConversion::intToString(num);
      if (!item.hasProperty(name)) break;
      
      int rawOffset = TStringConversion::stringToInt(
        item.properties.at(name));
      int mappedAddr = (rawOffset - (bankOffset * 0x2000));
      if (mappedAddr < 0) {
        throw TGenericException(T_SRCANDLINE,
                                "exportAsmStringOverwrite()",
                                "bad offset");
      }
      mappedAddr += loadAddr;
      
      oss << "  rewriteStringPtr metabank_" << targetMetabankName
        << "," << as2bHexPrefix(mappedAddr)
        << "," << strIdToLabel(item.id)
        << std::endl;
      
      ++num;
    }
  }
  
  TBufStream ofs;
  ofs.writeString(oss.str());
  TFileManip::createDirectoryForFile(outFileName);
  ofs.save(outFileName.c_str());
}

void exportStringTableAsmData(ToysScriptReader::ResultRegion& region,
    std::string outFileBase, std::string targetMetabankName,
    int bankOffset, int loadAddr) {
  exportAsmStringUnbackground(region,
    std::string("asm/gen/unbg/") + outFileBase + ".inc",
    targetMetabankName, bankOffset, loadAddr);
  exportAsmStringTable(region,
    std::string("asm/gen/strtbl/") + outFileBase + ".inc");
}

void exportHardcodedSectionAsmData(ToysScriptReader::ResultRegion& region,
    std::string outFileBase, std::string targetMetabankName,
    int bankOffset, int loadAddr) {
  exportAsmStringUnbackground(region,
    std::string("asm/gen/unbg/") + outFileBase + "_strings_hardcoded.inc",
    targetMetabankName, bankOffset, loadAddr);
  exportAsmStringGenerator(region,
    std::string("asm/gen/string_sets/") + outFileBase + "_strings_hardcoded.inc",
    targetMetabankName);
  exportAsmStringOverwrite(region,
    std::string("asm/gen/string_overwrites/") + outFileBase + "_strings_hardcoded.inc",
    targetMetabankName, bankOffset, loadAddr);
//  exportAsmStringTable(region,
//    std::string("asm/gen/strtbl/") + outFileBase + ".inc");
}

void exportStringOverwriteAsmInc(ToysScriptReader::ResultRegion& region,
    std::string filenameBase, int loadAddr, std::string fontFileName,
    std::string outFileName) {
  // ideally, we would simply declare freespaces for all strings in the region
  // and let the assembler handle allocating strings to them, as with wla-dx.
  // but here, the only way to do that is through assembler macros, and that
  // makes optimal allocation simply too slow to be acceptable.
  // as a compromise, we instead:
  // - declare string freespaces as appropriate
  // - keep track of freespaces and allocate strings to them manually (and
  //   optimally)
  // - output an array containing the freespace names, so these can be assigned
  //   content within the assembler if desired
  //
  // since we're allocating space manually anyway, we also include the string
  // content directly within the output INC file as DC.B statements, to save
  // the assembler having to manually open and process thousands of tiny
  // individual string files.
  
  std::ostringstream oss;
  
  oss << ";==============================="  << std::endl;
  oss << "  OPEN_FILE F_" << filenameBase << std::endl;
  oss << ";==============================="  << std::endl;
  oss << std::endl;
  
  // declare free space at string's original location
  TFreeSpace freeSpace;
  std::unordered_map<int,std::string> freeSpaceRangeNameMap;
  {
    int strNum = -1;
    for (const auto& item: region.strings) {
      // first 3 bytes of string are reserved for jump sequence
      ++strNum;
      if (item.originalSize <= 3) {
        continue;
      }
      
      int fsLocation = item.originalOffset + 3;
      int fsSize = item.originalSize - 3;
      std::string fsName = std::string("fs_")
        + filenameBase + "_str_"
        + TStringConversion::intToString(loadAddr + fsLocation,
             TStringConversion::baseHex);
      
      oss << "  MAKE_FREESPACE " << fsName
        << ","
        << TStringConversion::intToString(loadAddr + fsLocation,
             TStringConversion::baseHex)
        << ","
        << TStringConversion::intToString(fsSize,
             TStringConversion::baseHex)
        << std::endl;
      
      freeSpace.free(fsLocation, fsSize);
      // very dumb solution to mapping position ranges to corresponding names,
      // but i think we can live with it
      for (int i = 0; i < fsSize; i++) {
        freeSpaceRangeNameMap[fsLocation + i] = fsName;
      }
    }
    
    oss << std::endl;
  }
  
  {
    int strNum = -1;
    for (const auto& item: region.strings) {
      ++strNum;
      if (item.originalSize < 3) {
        continue;
      }
      
      std::string labelName = filenameBase
        + "_strData_" + TStringConversion::intToString(strNum,
             TStringConversion::baseDec);
      
      TBufStream temp;
      temp.writeString(item.str);
      // append terminator
      temp.writeu8(0x00);
      temp.seek(0);
      
      int itemSize = temp.size();
      std::string fsName = fontFileName;
      int offset = freeSpace.claim(itemSize);
      if (offset != -1) {
        fsName = freeSpaceRangeNameMap.at(offset);
      }
      
      oss << "  OPEN_FREESPACE " << fsName << std::endl;
      oss << "    " << labelName << ":" << std::endl;
      binToDcb(temp, oss);
      oss << "  CLOSE_FREESPACE" << std::endl;
      
      oss << "  SECTION_OVERWRITE autoSection_" << labelName
        << "_jump"
        << ","
        << TStringConversion::intToString((loadAddr + item.originalOffset),
             TStringConversion::baseHex)  << std::endl;
      oss << "    MAKE_STRING_JUMP_3B " << labelName << std::endl;
      oss << "  ENDS" << std::endl;
      
      oss << std::endl;
    }
  }
  
  // TODO: output array containing freespace names
  
  TBufStream ofs;
  ofs.writeString(oss.str());
  TFileManip::createDirectoryForFile(outFileName);
  ofs.save(outFileName.c_str());
}*/

// NOTE: this needs to be performed AFTER the script has been compressed
// (as compression affects byte alignment)
void doScriptAlignment(ToysScriptReader::ResultString& str) {
  std::string output;
  int pos = 0;
  while (pos < str.str.size()) {
    unsigned char next = str.str[pos++];
    
    // check if opcode
    if (next >= 0xF0) {
      // align to halfword boundary
      if ((output.size() % 2) == 1) {
        output += (char)0x00;
      }
      
      int opcode = 0;
      opcode |= next;
      opcode <<= 8;
      unsigned char nextnext = str.str[pos++];
      opcode |= nextnext;
      
      // reverse opcodes in output to little endian
      output += nextnext;
      output += next;
      
      // add params
      int paramLen = ToysMsgConsts::getOpArgsSize(
        ToysMsgConsts::mode_raw, opcode);
      for (int i = 0; i < paramLen; i++) {
        output += str.str[pos++];
      }
    }
    // literal
    else {
      output += next;
    }
  }
  
  // assume this will be followed by an auto-generated terminator and align
  // accordingly
  if ((output.size() % 2) == 1) {
    output += (char)0x00;
  }
  
  str.str = output;
}

void makeScriptFile(const ToysScriptReader::ResultRegion& region,
                    TBufStream& ofs) {
  int indexBase = ofs.tell();
  int indexSize = region.strings.size() * 4;
  int indexEnd = indexBase + indexSize;
  int outputSize = 0;
  int outId = 0;
  for (const auto& str: region.strings) {
    ofs.seek(indexBase + (outId * 4));
    ofs.writeu32le(indexSize + outputSize);
    
    ofs.seek(indexBase + indexSize + outputSize);
    ofs.writeString(str.str);
    outputSize += str.str.size();
    // terminator
    ofs.writeu16le(0xFFFF);
    outputSize += 2;
    
    ++outId;
  }
  
  // output file size must be a word multiple (or bytes will be dropped
  // at end of file)
  // TODO: this may apply to all FILELINK files, in which case we should
  // enforce it when building that instead
//  ofs.alignToBoundary(4);
}

const static int subtitlePageW = 256;
const static int subtitlePageH = 256;
const static int subtitleLineHeight = 20;
const static int linesPerSubtitlePage = (256 / subtitleLineHeight);

void injectSceneSubs(int index,
    ToysSceneSubInfo::Info sceneInfo,
    const ToysScriptReader::ResultRegion& region,
    ToysSceneSubRender::FontInput& fonts,
    ToysGrpPack& grpPack,
    ToysSpriteSheetDef& spriteSheet,
    PsxPalette& decolPal) {
//  std::cerr << "here: " << index << std::endl;
  
  // get base graphic to modify
  PsxBitmap& bitmap = grpPack.graphics.at(sceneInfo.targetGrpIndex).bitmapData;
  TGraphic inGrp;
  bitmap.toGrayscaleGraphic(inGrp);
  
  int pageCount = sceneInfo.numPages;
  
  // graphic to contain generated subtitles
  TGraphic outGrp(pageCount * subtitlePageW, subtitlePageH);
  outGrp.clearTransparent();
  
  // very hacky 2D allocation scheme.
  // each page is handled individually.
  // anything consisting of multiple lines attempts to claim as many
  // as it requires, at full-width length; such a space must exist.
  // (the game uses multi-line text only on very rare occasions, so i'm
  // not really inclined to bother with anything more elaborate)
  std::vector<TFreeSpace> freeSpaces;
  for (int i = 0; i < pageCount; i++) {
    TFreeSpace freeSpace;
    freeSpace.setBoundarySize(0x100);
    
    for (int i = 0; i < linesPerSubtitlePage; i++) {
      freeSpace.free(i * 0x100, 0x100);
    }
    
    freeSpaces.push_back(freeSpace);
  }
  
  // produce graphic containing subtitles
  for (const auto& item: region.strings) {
    int spriteId = TStringConversion::stringToInt(item.properties.at("spriteid"));
    int subId = TStringConversion::stringToInt(item.properties.at("subid"));
    
    ToysSpriteDef& spriteDef = spriteSheet.defs.at(spriteId);
    ToysSpriteDef::Component& component = spriteDef.components.at(subId);
    
    TBufStream ifs;
    ifs.writeString(item.str);
    ifs.seek(0);
    
//    std::cerr << "rendering line " << item.id << std::endl;
    
    TGraphic grp;
    ToysSceneSubRender::render(fonts, ifs, tableStd, grp);
    
    if ((grp.w() == 0) || (grp.h() == 0)) {
      // hide empty components
      component.srcX = 0;
      component.srcY = 0;
      component.w = 0;
      component.h = 0;
//      component.texpage = 0;
      continue;
    }
    
    int lineCount = grp.h() / subtitleLineHeight;
    
    if (lineCount < 1) {
      throw TGenericException(T_SRCANDLINE,
                              "injectSceneSubs()",
                              std::string("Less than one line for subtitle: ")
                              + item.id);
    }
    
    // 4bpp graphic's width needs to be even to ensure even srcX...i think
    int grpWidth = grp.w() + (grp.w() % 2);
    int grpHeight = grp.h();
    
//    std::cerr << "rendered sub dimensions: " << grpWidth << " / " << grpHeight << std::endl;
    
    if (grpWidth > subtitlePageW) {
      throw TGenericException(T_SRCANDLINE,
                              "injectSceneSubs()",
                              std::string("Subtitle width exceeds page width: ")
                              + item.id);
    }
    
    int targetPage = -1;
    int targetLine = -1;
    int targetX = 0;
    
    if (lineCount == 1) {
      for (int i = 0; i < pageCount; i++) {
        TFreeSpace freeSpace = freeSpaces.at(i);
        int base = freeSpace.claim(grpWidth);
        if (base <= -1) continue;
        
        targetPage = i;
        targetLine = base >> 8;
        targetX = (base & 0xFF);
        // save updated freespace
        freeSpaces[i] = freeSpace;
        goto targetSet;
      }
      
      throw TGenericException(T_SRCANDLINE,
                              "injectSceneSubs()",
                              std::string("Unable to allocate graphic space")
                              + " for single-line subtitle graphic "
                              + item.id);
    }
    else {
      for (int i = 0; i < pageCount; i++) {
        
        TFreeSpace freeSpace = freeSpaces.at(i);
        int base = freeSpace.claim(0x100);
        if (base <= -1) continue;
        base >>= 8;
        
        bool completed = false;
        for (int j = 0; j < lineCount - 1; j++) {
          // claim next line
          int next = freeSpace.claim(0x100);
          if (next <= -1) break;
          // must directly follow the previous line
          next >>= 8;
          if ((next - (j + 1)) != base) break;
          
          completed = true;
          break;
        }
        if (!completed) continue;
        
        targetPage = i;
        targetLine = base;
        // save updated freespace
        freeSpaces[i] = freeSpace;
        goto targetSet;
      }
      
      throw TGenericException(T_SRCANDLINE,
                              "injectSceneSubs()",
                              std::string("Unable to allocate graphic space")
                              + " for multi-line subtitle graphic "
                              + item.id);
    }
    targetSet:
    
    if ((targetX % 2) != 0) {
      throw TGenericException(T_SRCANDLINE,
                              "injectSceneSubs()",
                              std::string("Got non-even x-base for allocation ")
                              + item.id);
    }
    
    // copy generated graphic to final position
    outGrp.copy(grp,
      TRect((targetPage * subtitlePageW) + targetX,
            targetLine * subtitleLineHeight,
            0, 0));
    
    // update relevant fields in source
    component.srcX = targetX;
    component.srcY = (targetLine * subtitleLineHeight);
    component.w = grp.w();
    component.h = grp.h();
    component.texpage = targetPage + sceneInfo.basePage;
    component.dstXOffset = -(grp.w() / 2);
    component.dstYOffset = -(grp.h() / 2);
    
    // HACK: 256-pixel-wide textures aren't allowed, but we can get away with
    // shaving off one pixel because of the guaranteed 1px space on the right
    // side of each character.
    // it's a feature!!
//    if (component.w == 0x100) component.w = 0xFF;
    
    // HACK: the game doesn't come up with the correct numbers when doing the
    // conversion to hardware texture commands if a texture's width is such
    // that its srcEndX would be 256; it's "correctly" capped at 255, but without
    // any width compensation, so it ends up displaying slightly distorted.
    // in this case, reduce width by 1 to avoid issues.
    // this also captures the commented-out case above.
    if (component.srcX + component.w == 0x100) component.w -= 1;
    
/*    int dstXOffset;
    int dstYOffset;
    int texpage;
    int clut;
    int srcX;
    int srcY;
    int w;
    int h;
    int dummy;*/
    
/*    int grpPackId;
    int spriteSheetDefId;
    int targetGrpIndex;
    int basePage;
    int numPages;
    int baseGrpX;*/
  }
  
  // decolorize generated graphic
  {
    PsxBitmap temp;
    temp.setFormat(PsxBitmap::format_4bit);
    temp.setPalette(decolPal);
    temp.fromGraphic(outGrp);
    temp.toGrayscaleGraphic(outGrp);
  }
  
  // copy decolorized graphic to target position
  inGrp.copy(outGrp, TRect(sceneInfo.baseGrpX, 0, 0, 0));
  bitmap.fromGrayscaleGraphic(inGrp);
  
  // TEST
/*  std::string testFileName = std::string("test_scene_")
    + TStringConversion::intToString(index)
    + ".png";
  TPngConversion::graphicToRGBAPng(testFileName, inGrp);*/
}

class CreditsRenderer {
public:
  CreditsRenderer(const ToysScriptReader::ResultRegion& region,
    ToysSceneSubRender::FontInput& fonts,
    TGraphic& grp)
    : fonts(fonts),
      dst(grp) {
    for (const auto& item: region.strings) {
      strings[item.id] = item;
    }
  }
  
  void operator()() {
    // character design
    renderStdLine("credits_0", 16);
    renderStdLine("credits_1", 36);
    
    // game staff
    renderStdLine("credits_2", 128);
    
    // main program
    renderStdLine("credits_3", 176);
    renderStdLine("credits_4", 196);
    
    // programmer
    renderStdLine("credits_5", 256);
    renderStdLine("credits_6", 276);
    
    // scription
    renderStdLine("credits_7", 336);
    renderStdLine("credits_8", 356);
    
    // background graphics
    renderStdLine("credits_9", 416);
    renderStdLine("credits_10", 436);
    renderStdPairedLine("credits_11", "credits_12", 456);
    
    // obj graphics
    renderStdLine("credits_13", 520);
    renderStdLine("credits_14", 540);
    renderStdPairedLine("credits_15", "credits_16", 560);
    
    // item graphics
    renderStdLine("credits_17", 624);
    renderStdPairedLine("credits_18", "credits_19", 644);
    
    // text work
    renderStdLine("credits_20", 716);
    renderStdLine("credits_21", 736);
    
    // obj graphics
    renderStdLine("credits_22", 796);
    renderStdPairedLine("credits_23", "credits_24", 820);
    
    // music
    renderStdLine("credits_25", 876);
    renderStdLine("credits_26", 900);
    renderStdLine("credits_27", 920);
    
    // special thanks
    renderStdLine("credits_28", 978);
    renderStdPairedLine("credits_29", "credits_30", 1032);
    renderStdPairedLine("credits_31", "credits_32", 1052);
    renderStdPairedLine("credits_33", "credits_34", 1076);
    renderStdPairedLine("credits_35", "credits_36", 1104);
    renderStdPairedLine("credits_37", "credits_38", 1124);
    renderStdPairedLine("credits_39", "credits_40", 1152);
    renderStdPairedLine("credits_41", "credits_42", 1172);
    renderStdPairedLine("credits_43", "credits_44", 1200);
    renderStdPairedLine_leftOnly("credits_45", 1220);
    
    // animation staff
    renderStdLine("credits_46", 1336);
    
    // character design
    renderStdLine("credits_47", 1400-2);
    renderStdLine("credits_48", 1416+2);
    renderStdLine("credits_49", 1448);
    
    // key animation
    renderStdLine("credits_50", 1520);
    renderStdLine("credits_51", 1544);
    renderStdLine("credits_52", 1564);
    renderStdLine("credits_53", 1584);
    
    // animation check
    renderStdLine("credits_54", 1648);
    renderStdLine("credits_55", 1672);
    
    // animation
    renderStdLine("credits_56", 1736);
    renderStdLine("credits_57", 1756);
    renderStdPairedLine("credits_58", "credits_59", 1784);
    renderStdPairedLine("credits_60", "credits_61", 1804);
    
    // finishing
    renderStdLine("credits_62", 1864);
    renderStdLine("credits_63", 1888);
    
    // filming/editing/finishing check
    renderStdLine("credits_64", 1944);
    renderStdLine("credits_65", 1964);
    
    // producers
    renderStdLine("credits_66", 2028);
    renderStdLine("credits_67", 2048);
    renderStdLine("credits_68", 2068);
    
    // special thanks
    renderStdLine("credits_69", 2126);
    renderStdPairedLine("credits_70", "credits_71", 2144);
    
    // executive producer
    renderStdLine("credits_72", 2312);
    renderStdLine("credits_73", 2332);
    
    // supervisor
    renderStdLine("credits_74", 2432);
    renderStdLine("credits_75", 2452);
    
    // producer
    renderStdLine("credits_76", 2568);
    renderStdLine("credits_77", 2588);
    
    // director
    renderStdLine("credits_78", 2788);
    renderStdLine("credits_79", 2808);
    
    // copyright
    renderStdLine("credits_80", 2996);
    renderStdLine("credits_81", 3016);
  }
protected:
//  const ToysScriptReader::ResultRegion& region;
  std::map<std::string, ToysScriptReader::ResultString> strings;
  ToysSceneSubRender::FontInput& fonts;
  TGraphic& dst;
  
  const static int dstW = 248;
  const static int fontLineH = 20;
  
  void renderString(std::string id, TGraphic& grp) {
    TBufStream ifs;
    ifs.writeString(strings.at(id).str);
    ifs.seek(0);
    ToysSceneSubRender::render(fonts, ifs, tableStd, grp);
  }
  
  void renderCenteredAtBox(std::string id, int x, int y, int w, int h = fontLineH) {
    TGraphic grp;
    renderString(id, grp);
    
    if (grp.w() > w) {
      throw TGenericException(T_SRCANDLINE,
                              "CreditsRenderer::renderCenteredAtBox()",
                              std::string("Line ")
                              + id
                              + " too wide for allowed "
                              + TStringConversion::intToString(w)
                              + "-pixel width (output width: "
                              + TStringConversion::intToString(grp.w())
                              + ")");
    }
    
    if (grp.h() > h) {
      throw TGenericException(T_SRCANDLINE,
                              "CreditsRenderer::renderCenteredAtBox()",
                              std::string("Line ")
                              + id
                              + " too tall for allowed "
                              + TStringConversion::intToString(h)
                              + "-pixel height (output height: "
                              + TStringConversion::intToString(grp.h())
                              + ")");
    }
    
    int finalX = x + ((w - grp.w()) / 2);
    int finalY = y + ((h - grp.h()) / 2);
    
    dst.copy(grp, TRect(finalX, finalY, 0, 0));
  }
  
  void renderStdLine(std::string id, int y) {
    renderCenteredAtBox(id, 0, y, dstW);
  }
  
  void renderStdPairedLine_leftOnly(std::string id, int y) {
    renderCenteredAtBox(id, 0, y, (dstW / 2));
  }
  
  void renderStdPairedLine_rightOnly(std::string id, int y) {
    renderCenteredAtBox(id, (dstW / 2), y, (dstW / 2));
  }
  
  void renderStdPairedLine(std::string id1, std::string id2, int y) {
    renderStdPairedLine_leftOnly(id1, y);
    renderStdPairedLine_rightOnly(id2, y);
  }
};
  
  
  
/*    for (const auto& item: region.strings) {
      TBufStream ifs;
      ifs.writeString(item.str);
      ifs.seek(0);
      
  //    std::cerr << "rendering line " << item.id << std::endl;
      
      TGraphic grp;
      ToysSceneSubRender::render(fonts, ifs, tableStd, grp);
    }*/





//==============================================================
// main
//==============================================================

int main(int argc, char* argv[]) {
  if (argc < 4) {
    cout << "Toys Dream script builder" << endl;
    cout << "Usage: " << argv[0] << " [inprefix] [outprefix] [locale]"
      << endl;
    return 0;
  }
  
//  string infile(argv[1]);
  string inPrefix(argv[1]);
  string outPrefix(argv[2]);
  string localeId(argv[3]);

  tableStd.readUtf8(std::string("table/") + localeId + "/toys.tbl");
  
  //=====
  // read script
  //=====
  
  ToysScriptReader::NameToRegionMap scriptResults;
  
  readScript((inPrefix + "spec.txt"), scriptResults, localeId);
  
//  auto sceneBlockIds = ToysMsgConsts::getSceneBlockIds();
  
  //=====
  // read files to be updated
  //=====
  
  // i wrote this code so long ago i don't even remember the helpful features
  // i added for things like this
//  scriptResults.at("credits")
//    .properties["uncompressible"] = "1";
//  scriptResults.at("slot_bank69_ptrtable_0x2B80")
//    .properties["uncompressible"] = "1";
  
  //=====
  // compress main
  //=====
  
  // temporary; these are compressed separately with a simpler method
  // FIXME: this actually worsens the compression ratio of the other parts
  // of the game! how??
/*  for (auto& item: scriptResults) {
    if ((item.second.metaRegion.compare("scene") == 0)
        || (item.second.metaRegion.compare("scene_game") == 0)
        || (item.second.metaRegion.compare("mbman") == 0)
        || (item.second.metaRegion.compare("error") == 0)) {
//      std::cout << item.first << std::endl;
      item.second.properties["uncompressible"] = "1";
    }
  }*/
  
  // TODO
/*  {
    ToysScriptReader::NameToRegionMap allStrings;
    
    std::vector<ToysScriptReader::NameToRegionMap*> allSrcPtrs;
    allSrcPtrs.push_back(&scriptResults);
    
    // merge everything into one giant map for compression
    mergeResultMaps(allSrcPtrs, allStrings);
    
    #if USE_CACHED_DICTIONARY_IF_AVAILABLE
    if (TFileManip::fileExists(outPrefix + "script_dictionary.bin")) {
      TBufStream dictIfs;
      dictIfs.open((outPrefix + "script_dictionary.bin").c_str());
      
      int index = 0;
      while (!dictIfs.eof()) {
        int symbol = index + textCharsEnd;
        std::string srcStr;
        for (int i = 0; i < 4; i++) {
          char next = dictIfs.get();
          if (next != 0x00) srcStr += next;
        }
        applyDictionaryEntry(srcStr,
                             allStrings,
                             std::string() + (char)symbol);
        ++index;
      }
    }
    else {
    #endif
      {
        // compress
        generateCompressionDictionary(
          allStrings, outPrefix + "script_dictionary.bin",
          2, 5, true, 1);
      }
    #if USE_CACHED_DICTIONARY_IF_AVAILABLE
    }
    #endif
    
    // restore results from merge back to individual containers
    unmergeResultMaps(allStrings, allSrcPtrs);
  }*/
  
  //=====
  // compress simple
  //=====
  
  {
    ToysScriptReader::NameToRegionMap allStrings;
    
    for (auto& item: scriptResults) {
      if ((item.second.metaRegion.compare("script") != 0)) {
        item.second.properties["uncompressible"] = "1";
//        allStrings[item.first] = item.second;
//        std::cout << item.first << std::endl;
//        std::cerr << item.first << std::endl;
      }
    }
    
    std::vector<ToysScriptReader::NameToRegionMap*> allSrcPtrs;
    allSrcPtrs.push_back(&scriptResults);
    
    // merge everything into one giant map for compression
    mergeResultMaps(allSrcPtrs, allStrings);
    
    #if USE_CACHED_DICTIONARY_IF_AVAILABLE
    if (TFileManip::fileExists(outPrefix + "script_dictionary_2b.bin")) {
      TBufStream dictIfs;
      dictIfs.open((outPrefix + "script_dictionary_2b.bin").c_str());
      
      int index = 0;
      while (!dictIfs.eof()) {
        int symbol = index + textCharsEnd;
        std::string srcStr;
        for (int i = 0; i < 2; i++) {
          char next = dictIfs.get();
          if (next != 0x00) srcStr += next;
        }
        applyDictionaryEntry(srcStr,
                             allStrings,
                             std::string() + (char)symbol);
        ++index;
      }
    }
    else {
    #endif
      {
        // compress
        generateCompressionDictionary(
          allStrings, outPrefix + "script_dictionary_2b.bin",
          2, 3, false);
      }
    #if USE_CACHED_DICTIONARY_IF_AVAILABLE
    }
    #endif
    
/*    {
      // compress
      generateCompressionDictionary(
        allStrings, outPrefix + "script_dictionary_2b.bin",
        2, 3, false);
    }*/
    
    // restore results from merge back to individual containers
    unmergeResultMaps(allStrings, allSrcPtrs);
    
/*    for (auto& item: scriptResults) {
      if ((item.second.metaRegion.compare("scene") == 0)
          || (item.second.metaRegion.compare("credits") == 0)
          ) {
        item.second = allStrings.at(item.first);
      }
    }*/
  }
  
  //=========================
  // adjust script for
  // halfword alignment
  //=========================
  
  // a complicating factor is that the game's existing script handler code
  // handles everything in halfword units, and loads data in that form
  // directly from the script file.
  // anything that will be put in a script file thus has to be scanned at
  // this point and modified so that any opcode (F000+) that is not at an even
  // address is padded with a preceding dummy byte in order to put it at the
  // correct alignment.
  // parameters must also be correctly skipped as well.
  // or at least they probably should be; it may not matter in practice since
  // those will be halfword aligned anyway.
  
  // oh, and opcode endianness also needs to be flipped here since we're
  // generating them big-endian to simplify text parsing during this step.
  // (we can just assume anything less than F0 is text, where otherwise
  // we'd have to read the next byte ahead to check if it's an opcode)
  
  for (auto& item: scriptResults) {
    if ((item.second.metaRegion.compare("script") == 0)) {
      for (auto& str: item.second.strings) {
        doScriptAlignment(str);
      }
    }
  }
  
  //=========================
  // export
  //=========================
  
  //=====
  // standard text
  //=====
  
  for (const auto& region: scriptResults) {
    if ((region.second.metaRegion.compare("script") == 0)) {
      TBufStream ofs;
      makeScriptFile(region.second, ofs);
      // region names are in form "script_X", where X is the target FILELINK
      // file number
      std::string scriptIdNumStr
        = region.first.substr(7, std::string::npos);
      std::string outFileName = std::string("out/rsrc_raw/FILELINK/")
        + scriptIdNumStr
        + ".bin";
      TFileManip::createDirectoryForFile(outFileName);
      ofs.save(outFileName.c_str());
    }
  }
  
  //=====
  // location name length include
  //=====
  
  {
    ToysScriptReader::ResultRegion region = scriptResults.at("script_36");
    std::ostringstream oss;
    int index = 0;
    for (const auto& str: region.strings) {
      if ((str.originalOffset >= 0x1AD4) && (str.originalOffset <= 0x1DFA)) {
        int rawW = TStringConversion::stringToInt(
          str.properties.at("GREATESTXEXTENT"));
        std::string name = std::string("areaNameLength_")
          + TStringConversion::intToString(index);
        outputPrefixedNumInclude(oss, "", name,
          rawW);
        ++index;
      }
    }
    TBufStream ofs;
    ofs.writeString(oss.str());
    std::string outName = "asm/gen/area_name_lengths.inc";
    TFileManip::createDirectoryForFile(outName);
    ofs.save(outName.c_str());
  }
  
  //=====
  // scene subtitles
  //=====
  
  {
    ToysSceneSubInfo::InfoCollection sceneInfoList = ToysSceneSubInfo::getSceneList();
    ToysSceneSubRender::FontInput fonts;
    fonts.font_std.load(std::string("out/font_raw/") + localeId + "/scene/");
    fonts.font_italic.load(std::string("out/font_raw/") + localeId + "/scene_italic/");
    
    // palette for decolorizing the output
    PsxPalette decolPal;
    {
      TBufStream palIfs;
      palIfs.open("rsrc_raw/grppack/1024/pal/006.bin");
      decolPal.read(palIfs, 16);
    }
  
    for (const auto& region: scriptResults) {
      if ((region.second.metaRegion.compare("scene") == 0)) {
        TBufStream ofs;
  //      makeScriptFile(region.second, ofs);
        // region names are in form "scene_X", where X is the target scene id
        std::string sceneIdNumStr
          = region.first.substr(6, std::string::npos);
        int sceneNum = TStringConversion::stringToInt(sceneIdNumStr);
//        std::string outFileName = std::string("out/rsrc_raw/FILELINK/")
//          + scriptIdNumStr
//          + ".bin";
//        TFileManip::createDirectoryForFile(outFileName);
//        ofs.save(outFileName.c_str());
        
        ToysSceneSubInfo::Info sceneInfo = sceneInfoList.at(sceneNum);
        
//        std::string spriteSheetBaseName
//          = std::string("out/rsrc/scene_sprite_sheets/scene")
//          + sceneIdNumStr + "/";
        std::string spriteSheetName
          = std::string("out/rsrc_raw/FILELINK/")
          + TStringConversion::intToString(sceneInfo.spriteSheetDefId) + ".bin";
        std::string grpPackName
          = std::string("out/rsrc_raw/FILELINK/")
          + TStringConversion::intToString(sceneInfo.grpPackId) + ".bin";
        
        ToysSpriteSheetDef spriteSheet;
//        spriteSheet.load(spriteSheetBaseName);
        {
          TBufStream ifs;
          ifs.open(spriteSheetName.c_str());
          spriteSheet.read(ifs);
        }
        
        ToysGrpPack grpPack;
        {
          TBufStream ifs;
          ifs.open(grpPackName.c_str());
          grpPack.read(ifs);
        }
        
        injectSceneSubs(sceneNum, sceneInfo, region.second, fonts, grpPack, spriteSheet, decolPal);
        
        // HACK: deal with the minuscule handful of cases where we need to
        // adjust something in the sprite positioning data
        
        // beretta route intro part 2
        if (sceneNum == 17) {
          // two-line location name display; shift upward so this isn't
          // partially obscured by the letterboxing
          spriteSheet.defs.at(83).components.at(0).dstYOffset -= 8;
        }
        // mio route intro part 2
        else if (sceneNum == 20) {
          // two-line location name display; shift upward so this isn't
          // partially obscured by the letterboxing
          spriteSheet.defs.at(43).components.at(0).dstYOffset -= 8;
        }
        
        // save updated resources
//        spriteSheet.save(spriteSheetBaseName);
        {
          TBufStream ofs;
          spriteSheet.write(ofs);
          ofs.save(spriteSheetName.c_str());
        }
        {
          TBufStream ofs;
          grpPack.write(ofs);
          ofs.save(grpPackName.c_str());
        }
      }
    }
  }
  
  //=====
  // credits
  //=====
  
  {
    ToysSceneSubRender::FontInput fonts;
    fonts.font_std.load(std::string("out/font_raw/") + localeId + "/cred_bold/");
    fonts.font_italic.load(std::string("out/font_raw/") + localeId + "/cred_bold/");
    
    TGraphic grp(248, 3120);
    grp.clearTransparent();
    
//    renderCredits(scriptResults.at("credits").second, fonts, grp);
    CreditsRenderer(scriptResults.at("credits"), fonts, grp)();
    
    TPngConversion::graphicToRGBAPng(std::string("out/rsrc/credits.png"), grp);
  }
  
/*  {
    FileList printingFileList;
    readFileList("rsrc_raw/file_lists/need_text_patch.txt", printingFileList);
    
    for (const auto& item: printingFileList) {
      std::string filenameBase = item;
      
      // the target free block is the associated font block.
      // this is contained directly in the file in most cases, but for E*** files,
      // it's in the associated P***  file instead.
      std::string fontFileName = item;
      if ((item.size() == 4) && (item[0] == 'E') && isdigit(item[1])) {
        fontFileName[0] = 'P';
      }
      
      int loadAddr = ToysMsgConsts::getFileLoadAddr(item);
      
      ToysScriptReader::ResultRegion& src = scriptResults.at(item);
      
      exportStringOverwriteAsmInc(src, filenameBase, loadAddr,
        "fs_" + fontFileName + "_fontBlock",
        outPrefix + "asm/strings/" + filenameBase + ".inc");
    }
  }
  
  //=====
  // battle new
  //=====
  
  exportGenericRegion(scriptResults.at("battle_new_spellabbrev").strings,
    outPrefix
    + "battle_new_spellabbrev/"
    , true);
  
  exportGenericRegion(scriptResults.at("battle_new_misc").strings,
    outPrefix
    + "battle_new_misc/"
    , true);
  
  //=====
  // scenes
  //=====
  
  for (auto& item: scriptResults) {
    if (item.second.metaRegion.compare("subtitle") == 0) {
      exportGenericRegion(item.second.strings,
        outPrefix
        + "scene/"
        , true);
    }
  }
  
  //=====
  // ed credits
  //=====
  
  exportGenericRegion(scriptResults.at("ed_credits").strings,
    "out/script/ed_credits/");
  
  //=====
  // credits
  //=====
  
  exportGenericRegion(scriptResults.at("credits").strings,
    "out/script/credits/");
  
  //=====
  // new
  //=====
  
  exportGenericRegion(scriptResults.at("new_citymap").strings,
    "out/script/new_citymap/");
  exportGenericRegion(scriptResults.at("new_options").strings,
    "out/script/new_options/");
  exportGenericRegion(scriptResults.at("new_interface").strings,
    "out/script/new_interface/");*/
  
  //=========================
  // export sizing info
  //=========================
  
  // FIXME: generating a 1MB+ file with tens of thousands of assembler defines,
  // out of which we might use maybe a few dozen, is a bit ridiculous.
  // but it gets the job done the fastest, which is what i'm mostly concerned
  // with.
/*  {
    std::string outName("asm/gen/stringsizes.inc");
    TFileManip::createDirectoryForFile(outName);
    
//    std::ofstream ofs(outName.c_str());
    TBufStream ofs;
    
    for (const auto& region: scriptResults) {
      for (const auto& string: region.second.strings) {
        std::string id = string.id;
        
        // replace hyphens with underscores to form valid names for assembler
        for (char& c: id) { if (c == '-') c = '_'; }
        
        if (string.hasProperty("GREATESTXEXTENT")) {
          int val = TStringConversion::stringToInt(
            string.properties.at("GREATESTXEXTENT"));
          ofs.writeString(std::string(".define ")
            + id
            + "_staticWidth "
            + TStringConversion::intToString(val)
            + "\n");
        }
        
        if (string.hasProperty("GREATESTYEXTENT")) {
          int val = TStringConversion::stringToInt(
            string.properties.at("GREATESTYEXTENT")) + 1;
          ofs.writeString(std::string(".define ")
            + id
            + "_staticHeight "
            + TStringConversion::intToString(val)
            + "\n");
        }
      }
    }
    
    ofs.save(outName.c_str());
  }*/
  
  return 0;
}
