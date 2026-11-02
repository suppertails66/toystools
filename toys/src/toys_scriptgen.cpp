#include "toys/ToysScriptGenStream.h"
#include "toys/ToysTranslationSheet.h"
#include "toys/ToysMsgConsts.h"
#include "toys/ToysMsgDismException.h"
#include "toys/ToysScriptFileLayout.h"
#include "toys/ToysSceneSubInfo.h"
#include "util/TBufStream.h"
#include "util/TIfstream.h"
#include "util/TOfstream.h"
#include "util/TGraphic.h"
#include "util/TStringConversion.h"
#include "util/TPngConversion.h"
#include "util/TCsv.h"
#include "util/TSoundFile.h"
#include "util/TFileManip.h"
#include "util/TFreeSpace.h"
#include <string>
#include <iostream>
#include <fstream>

using namespace std;
using namespace BlackT;
using namespace Psx;

TThingyTable tableStd;
TThingyTable tableSaveLoad;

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

void addGenericString(TStream& src, int offset, ToysScriptGenStream& dst,
                    TThingyTable& table,
                    std::string name = "") {
  src.seek(offset);
  dst.addGenericString(src, table, name);
}

void addGenericSeqStrings(TStream& src, int offset, int count,
                    ToysScriptGenStream& dst,
                    TThingyTable& table,
                    std::string name = "") {
  src.seek(offset);
  for (int i = 0; i < count; i++) {
//    std::cerr << i << std::endl;
    dst.addGenericString(src, table, name);
  }
}

void addStringTable(TBufStream& ifs, int startPos, int endPos,
    std::string idPrefix,
    ToysScriptGenStream& dst) {
  ifs.seek(startPos);
  while (ifs.tell() < endPos) {
    dst.addScriptString(ifs, tableStd,
      idPrefix
      + TStringConversion::intToString(ifs.tell(),
        TStringConversion::baseHex));
  }
}

/*void addMap(int mapId, ToysScriptGenStream& dst) {
//  std::cout << "dumping map " << mapId << std::endl;
  
  std::string idStr = ToysMsgConsts::getMapIdString(mapId);
  std::string eventFileBase = std::string("E") + idStr;

  std::cout << "dumping map " << mapId << " (" << eventFileBase << ")" << std::endl;
  
  dst.addSetChapter(std::string("map_") + idStr + "_event",
    std::string("Map ") + idStr + " event text");
  
  dst.addSetRegion(eventFileBase);
  
  TBufStream eventIfs;
  eventIfs.open((std::string("disc/files/") + eventFileBase + ".").c_str());
  
  {
//    dst.addSetPage(std::string("map_") + idStr + "_event",
//      std::string("Map ") + idStr + " event text");
    
    eventIfs.seek(0x2A);
    int strTablePtr = eventIfs.readu32be();
    int strTableOffset = strTablePtr - 0x200000;
    if ((strTableOffset < 0) || (strTableOffset >= eventIfs.size())) {
      throw TGenericException(T_SRCANDLINE,
                              "addMap()",
                              "bad event string table pointer");
    }
    
    eventIfs.seek(strTableOffset);
    int indexEnd = 0xFFFFFF;
    int lastStringStart = 0;
    while (eventIfs.tell() < indexEnd) {
      int next = eventIfs.readu32be() - 0x200000;
      if (next < 0) {
        throw TGenericException(T_SRCANDLINE,
                                "addMap()",
                                "bad entry in event string table index");
      }
      
      if (next < indexEnd) indexEnd = next;
      if (next > lastStringStart) lastStringStart = next;
    }
    
    while (eventIfs.tell() <= lastStringStart) {
//      std::cerr << std::hex << eventIfs.tell() << std::endl;
      dst.addScriptString(eventIfs, tableStd,
        eventFileBase + "_str_"
        + TStringConversion::intToString(eventIfs.tell(),
          TStringConversion::baseHex));
    }
  }
}

void addMapProg(int mapId, ToysScriptGenStream& dst) {
  std::string idStr = ToysMsgConsts::getMapIdString(mapId);
  std::string progFileBase = std::string("P") + idStr;

  std::cout << "dumping map " << mapId << " prog (" << progFileBase << ")" << std::endl;
  
  dst.addSetChapter(std::string("map_") + idStr + "_prog",
    std::string("Map ") + idStr + " prog text");
  
  dst.addSetRegion(progFileBase);
  
  TBufStream progIfs;
  progIfs.open((std::string("disc/files/") + progFileBase + ".").c_str());
  
  {
//    dst.addSetPage(std::string("map_") + idStr + "_prog_items",
//      std::string("Map ") + idStr + " item names");
    dst.addComment(std::string("Map ") + idStr + " item names");
    
    progIfs.seek(0x6B2A);
    while (progIfs.tell() < 0x6B6B) {
      dst.addScriptString(progIfs, tableStd,
        progFileBase + "_str_"
        + TStringConversion::intToString(progIfs.tell(),
          TStringConversion::baseHex));
      // skip item id?
      progIfs.readu8();
      progIfs.readu16be();
    }
  }
  
  {
//    dst.addSetPage(std::string("map_") + idStr + "_prog_item_desc",
//      std::string("Map ") + idStr + " item descriptions");
    dst.addComment(std::string("Map ") + idStr + " item descriptions");
    
    progIfs.seek(0x6B7C);
    while (progIfs.tell() < 0x6DFB) {
      dst.addScriptString(progIfs, tableStd,
        progFileBase + "_str_"
        + TStringConversion::intToString(progIfs.tell(),
          TStringConversion::baseHex));
    }
  }
  
  {
//    dst.addSetPage(std::string("map_") + idStr + "_prog_spell",
//      std::string("Map ") + idStr + " spell names");
    dst.addComment(std::string("Map ") + idStr + " spell names");
    
    progIfs.seek(0x6E24);
    while (progIfs.tell() < 0x6E8F) {
      dst.addScriptString(progIfs, tableStd,
        progFileBase + "_str_"
        + TStringConversion::intToString(progIfs.tell(),
          TStringConversion::baseHex));
      // skip
      progIfs.readu32be();
    }
  }
  
  {
//    dst.addSetPage(std::string("map_") + idStr + "_prog_system",
//      std::string("Map ") + idStr + " system messages");
    dst.addComment(std::string("Map ") + idStr + " system messages");
    
    progIfs.seek(0x7836);
    while (progIfs.tell() < 0x7A6E) {
      while (progIfs.peek() == 0) progIfs.get();
      dst.addScriptString(progIfs, tableStd,
        progFileBase + "_str_"
        + TStringConversion::intToString(progIfs.tell(),
          TStringConversion::baseHex));
    }
  }
  
  {
//    dst.addSetPage(std::string("map_") + idStr + "_prog_hint",
//      std::string("Map ") + idStr + " hint messages");
    dst.addComment(std::string("Map ") + idStr + " hint messages");
    
    progIfs.seek(0x7B6E);
    while (progIfs.tell() < 0x8633) {
      dst.addScriptString(progIfs, tableStd,
        progFileBase + "_str_"
        + TStringConversion::intToString(progIfs.tell(),
          TStringConversion::baseHex));
    }
  }
}

void addTalk(int talkId, ToysScriptGenStream& dst) {
  std::string idStr = ToysMsgConsts::getTalkIdString(talkId);
  std::string talkFileBase = std::string("T") + idStr;
  
  // screw it, this is just going to be trouble
  ++talkId;
  
  std::cout << "dumping talk " << talkId << " (" << talkFileBase << ")" << std::endl;
  
  TBufStream talkIfs;
  talkIfs.open((std::string("disc/files/") + talkFileBase + ".").c_str());
  
  dst.addSetChapter(std::string("talk_") + idStr,
    std::string("Talk ") + idStr + " text");
  
  dst.addSetRegion(talkFileBase);
  
//  dst.addSetPage(std::string("talk_") + idStr + "_dlog",
//    std::string("Talk ") + idStr + " dialogue");
  dst.addComment(std::string("Talk ") + idStr + " dialogue");
  
  talkIfs.seek(0x1362);
  int strDataStartOffset = talkIfs.readu32be() - 0x200000;
  talkIfs.seek(0xBAE);
  int strDataEndOffset = talkIfs.reads16be() + 0xBAE;
  
  // manual corrections where the initial talkscript is not in the typical format
  if (talkId == 19+1) { // T020
    strDataStartOffset = 0x14A0;
  }
  else if (talkId == 36+1) { // T037
    strDataStartOffset = 0x14B6;
  }
  else if (talkId == 71) {
    strDataStartOffset = 0x14A0;
  }
  else if (talkId == 77+1) { // T078
    strDataStartOffset = 0x146A;
  }
  else if (talkId == 83+1) { // T084
    strDataStartOffset = 0x14C6;
  }
  
//  std::cerr << std::hex << strDataStartOffset << " " << strDataEndOffset << std::endl;
  
  talkIfs.seek(strDataStartOffset);
    
  while (talkIfs.tell() < strDataEndOffset) {
//    std::cerr << std::hex << talkIfs.tell() << std::endl;
    dst.addScriptString(talkIfs, tableStd,
      talkFileBase + "_str_"
      + TStringConversion::intToString(talkIfs.tell(),
        TStringConversion::baseHex));
  }
  
//  dst.addSetPage(std::string("talk_") + idStr + "_system",
//    std::string("Talk ") + idStr + " system text");
  dst.addComment(std::string("Talk ") + idStr + " system text");
  
  talkIfs.seek(0x700);
  while (talkIfs.tell() < 0x776) {
//    std::cerr << std::hex << talkIfs.tell() << std::endl;
    dst.addScriptString(talkIfs, tableStd,
      talkFileBase + "_str_"
      + TStringConversion::intToString(talkIfs.tell(),
        TStringConversion::baseHex));
  }
}*/

/*void addScriptFile(int fileId, ToysScriptGenStream& dst) {
  std::string idStr = TStringConversion::intToString(fileId);
  std::string fileNameBase = std::string("") + idStr;
  
  std::cout << "dumping script file " << fileId << " (" << fileNameBase << ")" << std::endl;
  
  TBufStream fileIfs;
  fileIfs.open((std::string("rsrc_raw/FILELINK/") + fileNameBase + ".bin").c_str());
  
  dst.addSetChapter(std::string("script_") + idStr,
    std::string("Script file ") + idStr + " text");
  
  dst.addSetRegion(std::string("script_") + idStr);
  
//  dst.addSetPage(std::string("talk_") + idStr + "_dlog",
//    std::string("Talk ") + idStr + " dialogue");
  dst.addComment(std::string("Script file ") + idStr);
  
  int firstEntry = fileIfs.readu32le();
  int numEntries = firstEntry / 4;
  
  for (int i = 0; i < numEntries; i++) {
    fileIfs.seek(i * 4);
    int offset = fileIfs.readu32le();
    fileIfs.seek(offset);
    
    // TEMP
//    try {
      dst.addScriptString(fileIfs, tableStd,
        std::string("script_") + fileNameBase + "_str_"
        + TStringConversion::intToString(fileIfs.tell(),
          TStringConversion::baseHex));
//    }
//    catch (Psx::ToysMsgDismException& e) {
//      std::cerr << "  bad" << std::endl;
//      break;
//    }
  }
}*/

void addScriptFileWithLayout(int fileId,
    const ToysScriptFileLayout::ScriptFile& fileData,
    ToysScriptGenStream& dst) {
  std::string idStr = TStringConversion::intToString(fileId);
  std::string fileNameBase = std::string("") + idStr;
  
  std::cout << "dumping script file " << fileId << " (" << fileNameBase << ")" << std::endl;
  
  TBufStream fileIfs;
  fileIfs.open((std::string("rsrc_raw/FILELINK/") + fileNameBase + ".bin").c_str());
  
//  dst.addSetChapter(std::string("script_") + idStr,
//    std::string("Script file ") + idStr + " text");
  
  dst.addSetRegion(std::string("script_") + idStr);
  
//  dst.addSetPage(std::string("talk_") + idStr + "_dlog",
//    std::string("Talk ") + idStr + " dialogue");

//  dst.addComment(std::string("Script file ") + idStr);
  
  int firstEntry = fileIfs.readu32le();
  int numEntries = firstEntry / 4;
  
  int divisionsPos = 0;
  
  TThingyTable* table = &tableStd;
  // apparently alone of anything in the game, file 22, the save/load menu,
  // uses a different font (one texpage only, different kanji).
  // we don't need to worry about this for translation since we can just use
  // the normal font layout, but we do need to dump it correctly.
  if (fileId == 22) table = &tableSaveLoad;
  
//  for (int i = 0; i < numEntries; i++) {
  for (int i = 0; ; ) {
    // HACK: to make it possible to append new entries to files where needed
//    int offset = fileIfs.tell();
    int offset = 0xFFFFFF;
    if (i < numEntries) {
      fileIfs.seek(i * 4);
      offset = fileIfs.readu32le();
      fileIfs.seek(offset);
    }
    
    int placeholderNum = 0;
    while ((divisionsPos < fileData.divisions.size())
           && (fileData.divisions.at(divisionsPos).position <= offset)
           ) {
      const auto& item = fileData.divisions.at(divisionsPos);
      
      switch (item.type) {
      case ToysScriptFileLayout::Division::type_book:
        dst.addSetBook(std::string("script_")
          + idStr + "_book_" + TStringConversion::intToString(i)
          , item.name);
        break;
      case ToysScriptFileLayout::Division::type_chapter:
        dst.addSetChapter(std::string("script_")
          + idStr + "_chapter_" + TStringConversion::intToString(i)
          , item.name);
        break;
      case ToysScriptFileLayout::Division::type_page:
        dst.addSetPage(std::string("script_")
          + idStr + "_page_" + TStringConversion::intToString(i)
          , item.name);
        break;
      case ToysScriptFileLayout::Division::type_comment:
        dst.addComment(item.name);
        break;
      case ToysScriptFileLayout::Division::type_setSize:
        dst.addSetSize(item.w, item.h);
        break;
      case ToysScriptFileLayout::Division::type_placeholder:
        dst.addPlaceholderString(std::string("script_") + fileNameBase + "_str_"
          + TStringConversion::intToString(offset,
            TStringConversion::baseHex)
          + "_new_"
          + TStringConversion::intToString(placeholderNum));
        ++placeholderNum;
        break;
      case ToysScriptFileLayout::Division::type_setFailOnOverflowOn:
        dst.addSetFailOnBoxOverflow(true);
        break;
      case ToysScriptFileLayout::Division::type_setFailOnOverflowOff:
        dst.addSetFailOnBoxOverflow(false);
        break;
      default:
        break;
      }
      
      ++divisionsPos;
    }
    
    if (i >= numEntries) break;
    
    // TEMP
//    try {
      dst.addScriptString(fileIfs, *table,
        std::string("script_") + fileNameBase + "_str_"
        + TStringConversion::intToString(fileIfs.tell(),
          TStringConversion::baseHex));
//    }
//    catch (Psx::ToysMsgDismException& e) {
//      std::cerr << "  bad" << std::endl;
//      break;
//    }
    
    ++i;
  }
}

struct SceneLineInfo {
  int id;
  int subid;
  std::string orig;
  int height;
  std::string srcComment;
  
  SceneLineInfo()
    : id(-1),
      subid(0),
      height(-1) { }
};

struct SceneLines {
  std::string sceneName;
  std::vector<SceneLineInfo> lines;
  int currentLineNum;
  
  SceneLines()
    : currentLineNum(0) { }
  
  void addNextLine(std::string orig) {
    SceneLineInfo info;
    info.id = currentLineNum;
    info.orig = orig;
    info.height = 1;
    
    lines.push_back(info);
    ++currentLineNum;
  }
  
  void addNextLine_altSubid(std::string orig, int subid) {
    SceneLineInfo info;
    info.id = currentLineNum;
    info.subid = subid;
    info.orig = orig;
    info.height = 1;
    
    lines.push_back(info);
    ++currentLineNum;
  }
  
  void addNextLine_altH(std::string orig, int height) {
    SceneLineInfo info;
    info.id = currentLineNum;
    info.orig = orig;
    info.height = height;
    
    lines.push_back(info);
    ++currentLineNum;
  }
  
  void addNextLine_custom(SceneLineInfo info) {
    info.id = currentLineNum;
    
    lines.push_back(info);
    ++currentLineNum;
  }
  
  void addLine_custom(SceneLineInfo info) {
    info.id = currentLineNum;
    lines.push_back(info);
  }
};

void addSceneLines(int index, const SceneLines& lines, ToysScriptGenStream& dst) {
  std::string sceneIdStr = TStringConversion::intToString(index);
  
  dst.addSetChapter(std::string("scene_")
    + TStringConversion::intToString(index),
    std::string("Scene ") + sceneIdStr
    + ": " + lines.sceneName);
  dst.addSetRegion(std::string("scene_") + sceneIdStr);
  
  for (const auto& item: lines.lines) {
    std::string lineIdNumStr = TStringConversion::intToString(item.id);
    std::string lineSubidNumStr = TStringConversion::intToString(item.subid);
    
    std::string lineId = std::string("scene_")
      + sceneIdStr
      + "_"
      + lineIdNumStr
      + "_"
      + lineSubidNumStr;
    
    std::map<std::string, std::string> propertyMap;
    propertyMap["spriteid"] = lineIdNumStr;
    propertyMap["subid"] = lineSubidNumStr;
    
    dst.addSetSize(256, item.height);
    
    if (!item.srcComment.empty()) {
      propertyMap["autonotes"] = item.srcComment;
    }
    
    dst.addString(item.orig, 0, 0,
      lineId, propertyMap);
  }
}

// the first four scenes of the "good" ending sequence are the same for all
// character variations, but are duplicated. this specifies the name of the
// character that each range of scenes corresponds to.
std::string getEndingCharName(int index) {
  if ((index >= 30) && (index < 37)) return std::string("Max");
  if ((index >= 37) && (index < 44)) return std::string("Mio");
  if ((index >= 44) && (index < 52)) return std::string("Beretta");
  if ((index >= 52) && (index < 58)) return std::string("Pete");
  if ((index >= 58) && (index < 63)) return std::string("Normal");
  
  return std::string("bad");
}

void addScene(int index, ToysSceneSubInfo::Info sceneInfo,
    ToysScriptGenStream& dst) {
  // scene subtitles are simply graphics, so a hardcoded transcription is
  // about all we can do here
  
  SceneLines lines;
  
  switch (index) {
  case 0:
    lines.sceneName = "Intro 1";
    lines.currentLineNum = 49;
    lines.addNextLine("…当時");
    lines.addNextLine("彼らの発見や工夫は");
    lines.addNextLine("人々の営みに一つの道を");
    lines.addNextLine("作ったに過ぎなかった");
    lines.addNextLine("だが、");
    lines.addNextLine("現在のそれは");
    lines.addNextLine("科学史の最たる業績であり");
    lines.addNextLine("歴史的見地においても");
    lines.addNextLine("”限りなき所産”と");
    lines.addNextLine("なっているのである");
    lines.addNextLine_altH("王立研究所総裁\n　　　Ｈ・ヘルムホルツ", 2);
    lines.addNextLine("…随分古い本だけど、");
    lines.addNextLine("教授と同じ事を言っている。");
    lines.addNextLine("誰なんですか？この人。");
    lines.addNextLine("……。");
    lines.addNextLine("教授？");
    lines.addNextLine("！！");
    lines.addNextLine("ベレッタ！ピート！"); // 66
    break;
  case 1:
    lines.sceneName = "Intro 2";
    lines.currentLineNum = 51;
    {
      SceneLineInfo info;
      info.orig = "　　　　中央地区内\n”プロジェクト・プル”研究棟";
      info.height = 2;
      info.srcComment = "Not used";
      lines.addNextLine_custom(info);
    }
    lines.addNextLine("よおマックス。");
    lines.addNextLine("田舎から電報が届いてるぜ、");
    lines.addNextLine("サンキュ。");
    lines.addNextLine("珍しいなあ、何だろ。");
    lines.addNextLine("教授が…"); // 56
    break;
  case 2:
    lines.sceneName = "Intro 3";
    lines.currentLineNum = 139;
    lines.addNextLine("研究所に戻った時");
    lines.addNextLine("誰もが皆、口を閉ざしていた。");
    lines.addNextLine("半年ぶりの書斎は");
    lines.addNextLine("綺麗に片付いていて");
    lines.addNextLine("俺はそこではじめて、");
    lines.addNextLine("”教授が死んだ”");
    lines.addNextLine("という事を実感した");
    lines.addNextLine("やあみなさん");
    lines.addNextLine("この度はご愁傷様です。");
    lines.addNextLine("教授は大変立派な方だった。");
    lines.addNextLine("戦災孤児である貴方達に");
    lines.addNextLine("パンと毛布を与え、");
    lines.addNextLine("家族同然のように…");
    lines.addNextLine("いや、失礼");
    lines.addNextLine("家族として育てられた、と。");
    lines.addNextLine("ところで");
    lines.addNextLine("その身内である皆さんに");
    lines.addNextLine("お話しがあるのですが…"); // 156
    break;
  case 3:
    lines.sceneName = "Intro 4";
    lines.currentLineNum = 95;
    lines.addNextLine("申し遅れました");
    lines.addNextLine("情報局のワッツと申します。");
    lines.addNextLine("まずは当局から入った");
    lines.addNextLine("これをご覧下さい。");
    lines.addNextLine("！！");
    lines.addNextLine("故人の残した負債は");
    lines.addNextLine("我々、情報局側としても");
    lines.addNextLine("見過ごす事は出来ません。");
    lines.addNextLine("しかし君達の返済能力は");
    lines.addNextLine("無いに等しい。");
    lines.addNextLine("……。");
    lines.addNextLine("そこで提案なのですが");
    lines.addNextLine("この研究所を明け渡す。");
    {
      SceneLineInfo info;
      info.subid = 0;
      info.orig = "それでチャラというのは？";
      info.height = 1;
      lines.addLine_custom(info);
      
      info.subid = 1;
      info.orig = "・　・　・";
      info.height = 1;
      info.srcComment = "Separately-stored emphasis marks placed above チャラ in the preceding line. Do not translate (leave blank).";
      lines.addLine_custom(info);
      
      ++lines.currentLineNum;
    }
    lines.addNextLine("その後の住居や仕事は");
    lines.addNextLine("我々が都合を付けましょう。");
    lines.addNextLine("いかがです？この条件。");
    lines.addNextLine("悪い話では無い筈です。");
    lines.addNextLine("…それは出来ない。");
    lines.addNextLine("ほう…ではどうするのです？");
    {
      SceneLineInfo info;
      info.subid = 0;
      info.orig = "君達に返済のアテがあるとは";
      info.height = 1;
      lines.addLine_custom(info);
      
      info.subid = 1;
      info.orig = "・　・";
      info.height = 1;
      info.srcComment = "Separately-stored emphasis marks placed above アテ in the preceding line. Do not translate (leave blank).";
      lines.addLine_custom(info);
      
      ++lines.currentLineNum;
    }
    lines.addNextLine("思えませんがね。");
    lines.addNextLine("ま、がんばってみて下さい。");
    lines.addNextLine("返してみせるさ、必ず！");
    {
      SceneLineInfo info;
      info.orig = "・・・・・\n"
        "こうして俺達は\n"
        "\n"
        "負債３，０００，０００\n"
        "\n"
        "を手に入れた\n"
        "（ここ、今回の(焼き?)のみです、\n"
        "安心してください）\n";
      info.height = 7;
      info.srcComment = "Not used";
      lines.addNextLine_custom(info);
    } // 119
    break;
  case 4:
    lines.sceneName = "After debt payment #2 1";
    lines.currentLineNum = 36;
    lines.addNextLine("お呼びですか？父上。");
    lines.addNextLine("来たか。");
    lines.addNextLine("そろそろお前にも");
    lines.addNextLine("経験が必要かと思ってな。");
    {
      SceneLineInfo info;
      info.subid = 0;
      info.orig = "掃除を頼みたいのだよ。";
      info.height = 1;
      lines.addLine_custom(info);
      
      info.subid = 1;
      info.orig = "・　・";
      info.height = 1;
      info.srcComment = "Separately-stored emphasis marks placed above 掃除 in the preceding line. Do not translate (leave blank).";
      lines.addLine_custom(info);
      
      ++lines.currentLineNum;
    }
    lines.addNextLine("掃除…ですか。");
    lines.addNextLine("これを見てくれ。");
    lines.addNextLine("随分昔に我が下を去ったが");
    lines.addNextLine("優秀な人物だったよ。");
    lines.addNextLine("我が国の発展を");
    lines.addNextLine("１００年早めた男だ。");
    lines.addNextLine("先日逝ったそうだがな。");
    lines.addNextLine("お前の任務はその");
    lines.addNextLine("研究遺産の回収だ。");
    lines.addNextLine("方法は好きにして構わん");
    lines.addNextLine("回収後は速やかに");
    lines.addNextLine("証拠隠滅だ。");
    lines.addNextLine("出来るな？");
    lines.addNextLine("はい、必ず。");
    lines.addNextLine("期待しているぞ。");
    break;
  case 5:
    lines.sceneName = "After debt payment #2 2";
    lines.currentLineNum = 1;
    lines.addNextLine("返してみせるさ、必ず！");
    break;
  case 6:
    lines.sceneName = "After debt payment #2 3";
    lines.currentLineNum = 82;
    lines.addNextLine("ご機嫌だね。");
    lines.addNextLine("何か良い事でも？");
    lines.addNextLine("君の事だ、また何か");
    lines.addNextLine("悪趣味な事でも");
    lines.addNextLine("始めたんだろう？");
    lines.addNextLine("ひどい言われ様だな。");
    lines.addNextLine("はは、悪い");
    lines.addNextLine("で、どうしたんだい？");
    lines.addNextLine("勿体ぶらずに教えてくれよ。");
    lines.addNextLine("なに、大した事ではない");
    lines.addNextLine("新しい玩具さ。");
    break;
  case 7:
    lines.sceneName = "After debt payment #7";
    lines.currentLineNum = 95;
    lines.addNextLine("ほう、音を上げずに");
    lines.addNextLine("頑張ってる様ですね");
    lines.addNextLine("驚きました。");
    lines.addNextLine("でも安心するのは早いですよ");
    lines.addNextLine("まだ１０分の１ですからね。");
    lines.addNextLine("待って！");
    lines.addNextLine("？");
    lines.addNextLine("どうされました？");
    lines.addNextLine("何故貴方はそうまでして");
    lines.addNextLine("この研究所にこだわるの？");
    lines.addNextLine("こんな田舎の研究所ひとつと");
    lines.addNextLine("私達の借金、");
    lines.addNextLine("とても釣り合うとは");
    lines.addNextLine("思えませんけど？");
    lines.addNextLine("ふん、何の話かと思えば…");
    lines.addNextLine("何時から君達は");
    lines.addNextLine("私に質問出来る立場に？");
    lines.addNextLine("君達下賤が我々に問うなど");
    lines.addNextLine("あってはならないのですよ。");
    lines.addNextLine("君達に許された発言は");
    lines.addNextLine("”はい”");
    lines.addNextLine("”いいえ”");
    lines.addNextLine("それ以外の言葉を");
    lines.addNextLine("私に向けるのは");
    lines.addNextLine("避けてもらいたい。");
    lines.addNextLine("お解りかな？");
    lines.addNextLine("・・・・・・。");
    lines.addNextLine("ふん、まあいい。");
    lines.addNextLine("では、次の返済を待つとするよ。"); // 122
    break;
  case 8:
    lines.sceneName = "After debt payment #12";
    lines.currentLineNum = 31;
    lines.addNextLine("…では頼みましたよ。");
    lines.addNextLine("はい。");
    lines.addNextLine("これから最優先で");
    lines.addNextLine("生産ラインへ回します");
    lines.addNextLine("でも苦労しましたよ、");
    lines.addNextLine("ここの研究員を総動員しても");
    lines.addNextLine("解析まで一ヶ月です。");
    lines.addNextLine("大したものですよ。");
    lines.addNextLine("我々も先程これを");
    lines.addNextLine("一口いただいたんですが");
    lines.addNextLine("皆の反応も好評です");
    lines.addNextLine("売れますよ、きっと。");
    lines.addNextLine("しかしどこでこれを？");
    lines.addNextLine("余計な詮索ですね。");
    lines.addNextLine("君達はただこれの複製を");
    lines.addNextLine("作ってくれればいいのですよ。");
    lines.addNextLine("す、すいません。");
    break;
  case 9:
    lines.sceneName = "Max route intro 1 (after 秘密兵器 request passed)";
    lines.currentLineNum = 80;
    lines.addNextLine("間もなくドライバーの登録を");
    lines.addNextLine("締め切ります");
    lines.addNextLine("出場するチームの皆様は");
    lines.addNextLine("登録漏れの無いよう");
    lines.addNextLine("よろしくお願いします。");
    lines.addNextLine("おいおい");
    lines.addNextLine("何してるんだ？マックスの奴。");
    lines.addNextLine("さあ…");
    lines.addNextLine("最期の調整がどうとか");
    lines.addNextLine("言ってたけど…");
    lines.addNextLine("すいません！！");
    lines.addNextLine("来た来た。");
    lines.addNextLine("いいから登録を済ませてきな");
    lines.addNextLine("秘密兵器の話はあとからだ。");
    break;
  case 10:
    lines.sceneName = "Max route intro 2";
    lines.currentLineNum = 124;
    lines.addNextLine("おい…今のラップ、");
    lines.addNextLine("コースレコード…！！");
    lines.addNextLine("すげえ、絶好調だぜ。");
    lines.addNextLine("これは…ひょっとするかもな");
    lines.addNextLine("ああ、表彰台も夢じゃない。");
    lines.addNextLine("どうした？血相変えて、");
    lines.addNextLine("この先のコーナーで…");
    lines.addNextLine("マックスが事故った。");
    lines.addNextLine("！！");
    break;
  case 11:
    lines.sceneName = "Max route intro 3";
    lines.currentLineNum = 60;
    lines.addNextLine("馬鹿野郎！！");
    lines.addNextLine("徹夜でマシンに乗っただと？");
    lines.addNextLine("何考えていやがる！！");
    lines.addNextLine("大事にならなかったから");
    lines.addNextLine("良かったものの…");
    lines.addNextLine("すいません。でも…");
    lines.addNextLine("解ってる、あのマシンは");
    lines.addNextLine("お前じゃなきゃ");
    lines.addNextLine("乗れなかったんだろ？");
    lines.addNextLine("トップスピード見りゃ解る。");
    lines.addNextLine("だが、");
    lines.addNextLine("二度とあんな無茶はするな。");
    lines.addNextLine("今回の件で解っただろ？");
    lines.addNextLine("あんな表彰台、俺達なら");
    lines.addNextLine("いつでも狙えるってな。");
    break;
  case 12:
    lines.sceneName = "Max route intro 4";
    lines.currentLineNum = 26;
    lines.addNextLine("我が社の精鋭達が");
    lines.addNextLine("２ラップとはいえ");
//    lines.addNextLine("前を走られる事に");
//    lines.addNextLine("なろうとはな");
    {
      SceneLineInfo info;
      info.subid = 0;
      info.orig = "前を走られる事に";
      info.height = 2;
      info.srcComment = "Multi-line subtitle (1/2)";
      lines.addLine_custom(info);
      
      info.subid = 1;
      info.orig = "なろうとはな";
      info.height = 1;
      info.srcComment = "Multi-line subtitle (2/2)";
      lines.addLine_custom(info);
      
      ++lines.currentLineNum;
    }
    lines.addNextLine("社長、");
    lines.addNextLine("あのリタイヤした");
    lines.addNextLine("チームの事ですが");
    lines.addNextLine("彼等のスポンサーは…");
    lines.addNextLine("どうした？まさかまた");
    lines.addNextLine("ハロゲイトの道楽ジジイ…");
    lines.addNextLine("ではあるまいな？");
    lines.addNextLine("存在しません。");
    lines.addNextLine("何、居ないだと？");
    lines.addNextLine("あれ程の腕を持っていてか？");
    lines.addNextLine("はい");
    lines.addNextLine("ヴェローチェか…。");
    lines.addNextLine("彼等に連絡はとれるかね。");
    break;
  case 13:
    lines.sceneName = "Pete route intro 1 (after passing 形見の機械時計 request)";
    lines.currentLineNum = 70;
    lines.addNextLine("ごめんください。");
    lines.addNextLine("あ、いらっしゃいませ。");
    lines.addNextLine("何かお探しですか？");
    lines.addNextLine("先日、うちの倅がこれを");
    lines.addNextLine("ここで修理してもらった");
    lines.addNextLine("と言うもので");
    lines.addNextLine("少々興味を覚えてね");
    lines.addNextLine("その技師に会いたいのだが");
    lines.addNextLine("外出中かな？");
    lines.addNextLine("ボクに何の用だい？");
    lines.addNextLine("！！");
    lines.addNextLine("この少年が？");
    lines.addNextLine("はい、そうですよ。");
    lines.addNextLine("これは驚いた。");
    lines.addNextLine("おっさん一体何者だ？");
    lines.addNextLine("おおこれは失礼");
    lines.addNextLine("私は貿易商をやっている");
    lines.addNextLine("ワックマンと申す者です。");
    lines.addNextLine("実は君の腕を見込んで");
    lines.addNextLine("お願いがあるのですが");
    lines.addNextLine("聞いてはもらえませんかな？");
    break;
  case 14:
    lines.sceneName = "Pete route intro 2";
    lines.currentLineNum = 86;
    lines.addNextLine("へえーでっかい所だなー。");
    lines.addNextLine("ホント、迷いそうな所だね。");
    lines.addNextLine("ピート君といったね？");
    lines.addNextLine("君の修復したあの時計");
    lines.addNextLine("倅は”壊してしまった”");
    lines.addNextLine("と言ったそうだが…");
    lines.addNextLine("実は元々壊れていたのだよ。");
    lines.addNextLine("それを承知で");
    lines.addNextLine("私は買取った。");
    lines.addNextLine("パトリック社初代当主");
    lines.addNextLine("パトリック＝フィリップの");
    {
      SceneLineInfo info;
      info.subid = 0;
      info.orig = "名品”無銘の３番”をね。";
      info.height = 1;
      lines.addLine_custom(info);
      
      info.subid = 1;
      info.orig = "Nameless・3rd";
      info.height = 1;
      info.srcComment = "Separately-stored 'furigana' displayed above 無銘の３番 in the preceding line. Do not translate (leave blank).";
      lines.addLine_custom(info);
      
      ++lines.currentLineNum;
    }
    lines.addNextLine("・・・・・・。");
    lines.addNextLine("あれを直す？");
    lines.addNextLine("彼はもうこの世には居ない。");
    lines.addNextLine("宝飾王の神話は終わり");
    lines.addNextLine("時は止まったまま");
    lines.addNextLine("そのはずだった。");
    lines.addNextLine("だがそれは暫くの休息、");
    lines.addNextLine("新たな才能の誕生を");
    lines.addNextLine("待っていたに");
    lines.addNextLine("過ぎなかったのだよ。");
    break;
  case 15:
    lines.sceneName = "Pete route intro 3";
    lines.currentLineNum = 92;
    lines.addNextLine("覗いてごらん？");
    lines.addNextLine("わあ…。");
    lines.addNextLine("これは？");
    lines.addNextLine("彼の生涯を賭した");
    lines.addNextLine("大作となる筈だった原石。");
    lines.addNextLine("私はこれを求め");
    lines.addNextLine("世界中を飛び回った。");
    lines.addNextLine("だがそれを手にし");
    lines.addNextLine("戻った時にはもう…。");
    lines.addNextLine("私のもとに残された");
    lines.addNextLine("未完成の設計図と原石。");
    lines.addNextLine("遺作となったそれは");
    lines.addNextLine("永き眠りにつくはずだった。");
    lines.addNextLine("これの続きを作って欲しい");
    lines.addNextLine("どんな形になろうと");
    lines.addNextLine("それこそがこれの");
    lines.addNextLine("真実の姿だと思ってる。");
    lines.addNextLine("引き受けてくれるかね？");
    lines.addNextLine("ピート・・・？");
    lines.addNextLine("解ったよ。");
    lines.addNextLine("でも本当にいいのか？");
    lines.addNextLine("ああ、この凍てついた時を");
    lines.addNextLine("動かす事の出来るのは");
    lines.addNextLine("君だけだ。");
    break;
  case 16:
    lines.sceneName = "Beretta route intro 1 (after failing 幻のワイン request)";
    lines.currentLineNum = 91;
    lines.addNextLine("だめだ！！");
    lines.addNextLine("ビクともしねえ。");
    lines.addNextLine("これじゃあこの先、");
    lines.addNextLine("掘り進むのは不可能だな…。");
    lines.addNextLine("蓄生、ここまで来て！！");
    lines.addNextLine("待てよ？");
    lines.addNextLine("俺にひとつだけ");
    lines.addNextLine("心当たりがあるんだが…");
    lines.addNextLine("俺も…");
    lines.addNextLine("俺もなんだよ。");
    lines.addNextLine("・・・・・。");
    lines.addNextLine("ハッ、どうやら");
    lines.addNextLine("意見は一致のようだな。"); // 103
    break;
  case 17:
    lines.sceneName = "Beretta route intro 2";
    lines.currentLineNum = 83;
    {
      SceneLineInfo info;
      info.orig = "ケインズ本社内\n　　　鉱山管理局";
      info.height = 2;
      info.srcComment = "";
      lines.addNextLine_custom(info);
    }
    lines.addNextLine("新型火薬です！！");
    lines.addNextLine("この危機を乗り切るためには");
    lines.addNextLine("それが必要なんです。");
    lines.addNextLine("機械の次は火薬かね…。");
    lines.addNextLine("先日、例の記事の少年達の");
    lines.addNextLine("爆弾を入手しまして");
    lines.addNextLine("ためしに使ってみたところ");
    lines.addNextLine("これが大変効果的でして…");
    lines.addNextLine("いかがでしょう？");
    lines.addNextLine("これが我々に残された");
    lines.addNextLine("最後の手段です。");
    lines.addNextLine("・・・・・。");
    lines.addNextLine("後で書類をまとめておきたまえ。");
    lines.addNextLine("はい！ありがとうございます。");
    lines.addNextLine("ただし！！");
    lines.addNextLine("成果を挙げれなかった場合、");
    lines.addNextLine("先日の決定通り");
    lines.addNextLine("ケインズ鉱山は閉山とする。"); // 101
    break;
  case 18:
    lines.sceneName = "Beretta route intro 3";
    lines.currentLineNum = 84;
    lines.addNextLine("・・・クション！！");
    lines.addNextLine("カゼかな？");
    lines.addNextLine("ナントカは風邪をひかない");
    lines.addNextLine("って言うけどね");
    lines.addNextLine("何〜？"); // 88
    break;
  case 19:
    lines.sceneName = "Mio route intro 1 (after passing 幻のワイン request)";
    lines.currentLineNum = 57;
    lines.addNextLine("ふう…こうも徹夜続きだと");
    lines.addNextLine("さすがに疲れるわね。");
    lines.addNextLine("肌もガサガサだし…");
    lines.addNextLine("これからゆっくり");
    lines.addNextLine("寝るとしますか。");
    lines.addNextLine("手紙？");
    lines.addNextLine("また請求かしら？");
    lines.addNextLine("………。"); // 64
    break;
  case 20:
    lines.sceneName = "Mio route intro 2";
    lines.currentLineNum = 43;
    {
      SceneLineInfo info;
      info.orig = "ハロゲイト本社内\n国境橋プロジェクト本部";
      info.height = 2;
      info.srcComment = "";
      lines.addNextLine_custom(info);
    }
    lines.addNextLine("どうも、はじめまして");
    lines.addNextLine("突然の手紙で");
    lines.addNextLine("驚かれましたか？");
    lines.addNextLine("ええ、まあ…。");
    lines.addNextLine("実はさるお方の");
    lines.addNextLine("ご推薦もありまして");
    lines.addNextLine("ぜひ聞いていただきたい");
    lines.addNextLine("話があるのですよ");
    lines.addNextLine("どういったお話でしょうか？");
    lines.addNextLine("先日発表された");
    lines.addNextLine("わが社の企画をご存じで？");
    lines.addNextLine("…ええ、少しは。");
    lines.addNextLine("隣国とをつなぐ橋の建設。");
    lines.addNextLine("先の戦争により出来た");
    lines.addNextLine("お互いに深い溝を");
    lines.addNextLine("少しでも詰めようと始めた");
    lines.addNextLine("この事業ですが、");
    lines.addNextLine("その現場で今深刻な問題が");
    lines.addNextLine("浮かび上がりましてね。");
    lines.addNextLine("問題ですか？");
    lines.addNextLine("橋の設計です。");
    lines.addNextLine("ご存じのとおりあの海域は");
    lines.addNextLine("刻単位で多様な変化を見せる。");
    lines.addNextLine("そんな荒海を相手にするのは");
    lines.addNextLine("少々荷が重すぎたようですね…");
    lines.addNextLine("そこであなたの名前が");
    lines.addNextLine("出たわけです。");
    lines.addNextLine("どうか力をお貸し願えますか？");
    lines.addNextLine("わかりました。");
    lines.addNextLine("私で良ければ力になりますわ。");
    lines.addNextLine("それに");
    lines.addNextLine("私を頼ってくれた人");
    lines.addNextLine("というのも気になりますしね。"); // 76
    break;
  case 21:
    lines.sceneName = "After debt payment #15";
    lines.currentLineNum = 48;
    lines.addNextLine("ときにワッツ、");
    lines.addNextLine("例の手記の件だが");
    lines.addNextLine("どうなっている？");
    lines.addNextLine("あれからもう");
    lines.addNextLine("随分と経っているようだが？");
    lines.addNextLine("故人の研究所を探し当て");
    lines.addNextLine("出向いたところ");
    {
      SceneLineInfo info;
      info.subid = 0;
      info.orig = "・・";
      info.height = 1;
      info.srcComment = "Separately-stored emphasis marks placed above ダニ in the following line. Do not translate (leave blank).";
      lines.addLine_custom(info);
      
      info.subid = 1;
      info.orig = "ダニが４匹程";
      info.height = 1;
      info.srcComment = "";
      lines.addLine_custom(info);
      
      ++lines.currentLineNum;
    }
    lines.addNextLine("巣くっていましてね。");
    lines.addNextLine("しかしご安心を");
    lines.addNextLine("お目当ての品");
    lines.addNextLine("入手は時間の問題かと。");
    lines.addNextLine("ほう…");
    lines.addNextLine("そのダニとやら、");
    lines.addNextLine("なかなかの切れ者と聞くが？");
    lines.addNextLine("……？");
    lines.addNextLine("どういう意味で？");
    lines.addNextLine("私が何も知らないとでも");
    lines.addNextLine("思っているのか？");
    lines.addNextLine("その者共、壁の向こうでは");
    lines.addNextLine("今や時の人だそうではないか。");
    lines.addNextLine("………。");
    lines.addNextLine("いいか、");
    lines.addNextLine("どんな小さな事であろうと");
    lines.addNextLine("奴に関わる者を軽んじるな");
    lines.addNextLine("十年前、奴がここを去り");
    lines.addNextLine("蒔かれた種は今");
    lines.addNextLine("この国を揺るがすものへと");
    lines.addNextLine("なりつつある。");
    lines.addNextLine("全ては私の失策であったのだ。");
    lines.addNextLine("お前に同じ過ちを");
    lines.addNextLine("繰り返させるわけにはいかん。");
    lines.addNextLine("解るな？");
    lines.addNextLine("はい…。"); // 81
    break;
  case 22:
    lines.sceneName = "Daily Sun event 1 (lab reputation 300+)";
    lines.currentLineNum = 38;
    lines.addNextLine("この国は今");
    lines.addNextLine("産業の革命的とも言える");
    lines.addNextLine("急速な発達の中で");
    lines.addNextLine("人に例えるならちょうど");
    lines.addNextLine("成長痛のような");
    lines.addNextLine("時期に来ている。");
    lines.addNextLine("技術の進歩にともない");
    lines.addNextLine("失職したり、");
    lines.addNextLine("逆に一代で富を築いたり…");
    lines.addNextLine("永く続いた大企業ですら");
    lines.addNextLine("その動きに");
    lines.addNextLine("ついていくので精一杯だ。");
    lines.addNextLine("今の不景気は");
    lines.addNextLine("真の意味でのそれではなく");
    lines.addNextLine("産業の発展とともに");
    lines.addNextLine("顕著となった");
    lines.addNextLine("富豪と貧民との");
    lines.addNextLine("ズレにすぎない。");
    lines.addNextLine("一箇所に富が集まると");
    lines.addNextLine("どうなるかは解るだろう？");
    lines.addNextLine("折角の発展を無駄にする事は");
    lines.addNextLine("避けるべきだ。");
    lines.addNextLine("我々に今必要なのは");
    lines.addNextLine("人々に希望を与える");
    lines.addNextLine("英雄的存在なのだよ。");
    lines.addNextLine("我々の取材");
    lines.addNextLine("受けてくれるね？"); // 64
    break;
  case 23:
    lines.sceneName = "Daily Sun event 2";
    lines.currentLineNum = 36;
    lines.addNextLine("はい笑ってー");
    lines.addNextLine("うーんまだ固いなあ");
    lines.addNextLine("はい、もう一度");
    lines.addNextLine("いいねーその調子その調子");
    lines.addNextLine("はいっＯＫ");
    lines.addNextLine("お疲れ様でしたー。"); // 41
    break;
  case 24:
    lines.sceneName = "Daily Sun event 3";
    lines.currentLineNum = 26;
    lines.addNextLine("お疲れ様。");
    lines.addNextLine("ほら、これ");
    lines.addNextLine("明日のうちの新聞");
    lines.addNextLine("一夜明けたら有名人だ。");
    lines.addNextLine("何せ国内トップの");
    lines.addNextLine("大衆誌だからね。"); // 31
    break;
  case 25:
    lines.sceneName = "After debt payment #23 1";
    lines.currentLineNum = 36;
    lines.addNextLine("まず最初に言っておくけど");
    lines.addNextLine("あくまでこれは");
    lines.addNextLine("俺個人の調査の結果による");
    lines.addNextLine("推論にすぎない");
    lines.addNextLine("判断は君達にまかせるけど");
    lines.addNextLine("いいかい？");
    lines.addNextLine("解った、では始めよう");
    break;
  case 26:
    lines.sceneName = "After debt payment #23 2";
    lines.currentLineNum = 4;
    lines.addNextLine("君達の所に度々現れる");
    lines.addNextLine("情報局を名乗るワッツ、");
    lines.addNextLine("彼は中央の有力貴族であり");
    lines.addNextLine("現在の軍最高司令官である");
    lines.addNextLine("ブレンデル公の実子だ。");
    lines.addNextLine("そのブレンデルこそ");
    lines.addNextLine("先の戦争で近代兵器の");
    lines.addNextLine("使用を命令した張本人");
    lines.addNextLine("そしてその彼の頭脳となって");
    lines.addNextLine("兵器開発を担当していたのが");
    lines.addNextLine("当時の王立研究所総裁、");
    lines.addNextLine("ヘンリック博士だった。");
    break;
  case 27:
    lines.sceneName = "After debt payment #23 3";
    lines.currentLineNum = 2;
    lines.addNextLine("才能とうたわれ");
    lines.addNextLine("何不自由なく");
    lines.addNextLine("自分の研究を続けていた彼は");
    lines.addNextLine("ある日、気付く。");
    lines.addNextLine("自分の作った兵器による");
    lines.addNextLine("悲惨な結末、");
    lines.addNextLine("溢れかえる難民、");
    lines.addNextLine("南方に落ちた光は");
    lines.addNextLine("全てを灰に変えた");
    break;
  case 28:
    lines.sceneName = "After debt payment #23 4";
    lines.currentLineNum = 38;
    lines.addNextLine("そして彼は王立研究所を去り");
    lines.addNextLine("各地を点々とし");
    lines.addNextLine("自分のもたらした結果を");
    lines.addNextLine("目のあたりにする事になる。");
    lines.addNextLine("自らの罪を悔いた彼は");
    lines.addNextLine("当時の我々に");
    lines.addNextLine("様々な知識や技術を授け");
    lines.addNextLine("未来を与えた。");
    lines.addNextLine("その記録は今も色々な形で");
    lines.addNextLine("各地に残っている．");
    break;
  case 29:
    lines.sceneName = "After debt payment #23 5";
    lines.currentLineNum = 41;
    lines.addNextLine("そしてその旅の最後に彼は");
    lines.addNextLine("４人の戦災孤児を引き取り、");
    lines.addNextLine("田舎に小さな研究所を建て");
    lines.addNextLine("我々の未来を担う");
    lines.addNextLine("若き研究者を育てた。");
    lines.addNextLine("そう、");
    lines.addNextLine("君達の慕う教授こそ");
    lines.addNextLine("ヘンリック・ヘルムホルツ");
    lines.addNextLine("その人である");
    lines.addNextLine("これが俺の取材の結論だ。");
    lines.addNextLine("ワッツやブレンデルの狙いも");
    lines.addNextLine("何となく予想はついている。");
    lines.addNextLine("教授の研究遺産だろう。");
    lines.addNextLine("もっともそんな物が");
    lines.addNextLine("存在するかどうかは");
    lines.addNextLine("解らないけどね。");
    lines.addNextLine("これを記事にする、しないは");
    lines.addNextLine("君達で決めてくれ");
    lines.addNextLine("俺は自分なりの真実を知れた、");
    lines.addNextLine("それで満足している。");
    break;
  case 30:
  case 37:
  case 44:
  case 52:
  case 58:
    lines.sceneName = getEndingCharName(index) + " ending 1";
    lines.currentLineNum = 117;
    lines.addNextLine("どうだ、コンチクショウ");
    lines.addNextLine("これで返済は終わったはずよ。");
    lines.addNextLine("晴れて自由の身だね。");
    lines.addNextLine("この研究所は俺達のものだ。");
    lines.addNextLine("こ、こんな事…何故ですか！");
    lines.addNextLine("ここにはそんなに大事な物が、");
    lines.addNextLine("貴方達をここまで動かす物が");
    lines.addNextLine("あると言うのですか？");
    lines.addNextLine("大事なものねぇ…");
    lines.addNextLine("アンタには一生、");
    lines.addNextLine("解らないんじゃないか？");
    lines.addNextLine("何だね？君は");
    lines.addNextLine("アンタの欲しがっている物、");
    lines.addNextLine("ここにあるぜ、");
    lines.addNextLine("どこでそれを！！");
    lines.addNextLine("やるってよ、これで良ければ。");
    lines.addNextLine("親子揃って読むんだな。");
    lines.addNextLine("………。");
    break;
  case 31:
  case 38:
  case 45:
  case 53:
  case 59:
    lines.sceneName = getEndingCharName(index) + " ending 2";
    lines.currentLineNum = 37;
    lines.addNextLine("父上、例の手記の件ですが…");
    lines.addNextLine("連中、このような物を");
    lines.addNextLine("隠し持っておりました。");
    lines.addNextLine("読め。");
    lines.addNextLine("はい…。");
    lines.addNextLine("”これを読む全ての研究者へ”");
    lines.addNextLine("人が二本の足で歩き、");
    lines.addNextLine("自由な両手を得た時から");
    break;
  case 32:
  case 39:
  case 46:
  case 54:
  case 60:
    lines.sceneName = getEndingCharName(index) + " ending 3";
    lines.currentLineNum = 2;
    lines.addNextLine("全ての者それぞれに");
    lines.addNextLine("道を選ぶ事を命ぜられた");
    lines.addNextLine("鋤を持てる者");
    lines.addNextLine("剣をかざす者");
    lines.addNextLine("ペンを執る者");
    lines.addNextLine("手に取ったそれを使い");
    lines.addNextLine("人はそれぞれの道を歩む");
    lines.addNextLine("我々が手にしたのは”書”");
    lines.addNextLine("それは鋤にも剣にもなり");
    lines.addNextLine("時には世の舵ともなる。");
    lines.addNextLine("我々は決して");
    lines.addNextLine("過ちを犯してはならない。");
    lines.addNextLine("貴方の持つ書に");
    lines.addNextLine("”自由”と”平和”を");
    lines.addNextLine("ヘンリック・ヘルムホルツ");
    break;
  case 33:
  case 40:
  case 47:
  case 55:
  case 61:
    lines.sceneName = getEndingCharName(index) + " ending 4";
    lines.currentLineNum = 53;
    lines.addNextLine("クッ…ハーッハッハ！！");
    lines.addNextLine("父上、");
    lines.addNextLine("これが手記ですか？");
    lines.addNextLine("これがヘンリックの残した");
    lines.addNextLine("研究遺産なのですか？");
    lines.addNextLine("…もう良い。");
    lines.addNextLine("しかし！");
    lines.addNextLine("良いと言っている！！");
    lines.addNextLine("まだ解らんのか？");
    lines.addNextLine("お前が相手していたあの四人");
    lines.addNextLine("あれこそがまさに研究遺産よ");
    lines.addNextLine("そしてお前が");
    lines.addNextLine("奴等を育てた。");
    lines.addNextLine("血は争えん、");
    lines.addNextLine("我ら親子はまたしても");
    lines.addNextLine("過ちを犯していたようだ。");
    break;
  case 34:
    lines.sceneName = "Max ending 5";
    lines.currentLineNum = 2;
    lines.addNextLine("それから一ヶ月、");
    lines.addNextLine("ヴェローチェの皆と作った");
    lines.addNextLine("あのマシンが");
    lines.addNextLine("クロンメル社の");
    lines.addNextLine("新型モデルとして");
    lines.addNextLine("発売された。");
    lines.addNextLine("街を見渡せば");
    lines.addNextLine("必ず一台は目に止まる。");
    lines.addNextLine("それを見る度に");
    lines.addNextLine("俺達のあの、忙しくもあり");
    lines.addNextLine("楽しかった日々が思い出され");
    lines.addNextLine("自然と笑いがこみあげてくる。");
    break;
  case 35:
    lines.sceneName = "Max ending 6";
    lines.currentLineNum = 1;
    lines.addNextLine("今、俺は");
    lines.addNextLine("新しい目標に向かって");
    lines.addNextLine("準備中だ。");
    lines.addNextLine("目指すは宇宙、");
    lines.addNextLine("途方もない夢かもしれないが");
    break;
  case 36:
    lines.sceneName = "Max ending 7";
    lines.currentLineNum = 1;
    lines.addNextLine("いつか必ず、");
    lines.addNextLine("ここで大きな花火を");
    lines.addNextLine("打ち上げてみせるつもりだ。");
    break;
  case 41:
    lines.sceneName = "Mio ending 5";
    lines.currentLineNum = 1;
    lines.addNextLine("橋が完成したのは");
    lines.addNextLine("それから一ヶ月後でした。");
    lines.addNextLine("借金も返し終わり");
    lines.addNextLine("私も久々に");
    lines.addNextLine("落ち着いた日々を");
    lines.addNextLine("送っています。"); // 6
    break;
  case 42:
    lines.sceneName = "Mio ending 6";
    lines.currentLineNum = 4;
    lines.addNextLine("先日、完成した国境橋へ");
    lines.addNextLine("行ってきました。");
    lines.addNextLine("お金持ちもそうでない人も");
    lines.addNextLine("この国の人でも");
    lines.addNextLine("向こうの国の人でも");
    lines.addNextLine("誰でも渡れる橋です。");
    lines.addNextLine("そこから眺めたこの国は");
    lines.addNextLine("大きくて、賑やかで");
    lines.addNextLine("でも少し疲れていて…");
    lines.addNextLine("そんな風に映りました。"); // 13
    break;
  case 43:
    lines.sceneName = "Mio ending 7";
    lines.currentLineNum = 1;
    lines.addNextLine("これから私は");
    lines.addNextLine("教授の教えてくれた事を");
    lines.addNextLine("より多くの人に伝えるために");
    lines.addNextLine("南へ渡ろうと思います。");
    lines.addNextLine("言葉も通じないし");
    lines.addNextLine("文字も違う。");
    lines.addNextLine("そんな国ですが");
    lines.addNextLine("この橋がかかった事で");
    lines.addNextLine("少しづつ歩み寄るきっかけが");
    lines.addNextLine("出来たと思っています。");
    lines.addNextLine("うまくやっていけるかは");
    lines.addNextLine("まだ解りませんが");
    lines.addNextLine("精一杯がんばるつもりです。"); // 13
    break;
  case 48:
    lines.sceneName = "Beretta ending 5";
    lines.currentLineNum = 1;
    lines.addNextLine("あれから一ヵ月。");
    lines.addNextLine("ケインズ鉱山も");
    lines.addNextLine("新鉱脈を発見して、");
    lines.addNextLine("今も採掘を続けてるわ。");
    lines.addNextLine("もう火薬も");
    lines.addNextLine("必要無いみたい。"); // 6
    break;
  case 49:
    lines.sceneName = "Beretta ending 6";
    lines.currentLineNum = 1;
    lines.addNextLine("そういった面白い仕事が");
    lines.addNextLine("無くなってからは");
    lines.addNextLine("退屈で退屈で……。");
    lines.addNextLine("退屈すぎて");
    lines.addNextLine("とろけてしまいそうになった");
    lines.addNextLine("その時、");
    lines.addNextLine("アノ人から連絡が来たの。"); // 7
    break;
  case 50:
    lines.sceneName = "Beretta ending 7";
    lines.currentLineNum = 2;
    lines.addNextLine("”私の映画を手伝わないか？”");
    lines.addNextLine("デイリーサンの編集長、");
    lines.addNextLine("通称”風雲児”さんが");
    lines.addNextLine("私を特撮師としてスカウト。");
    lines.addNextLine("爆発のエキスパートとして");
    lines.addNextLine("参加する事に……"); // 7
    break;
  case 51:
    lines.sceneName = "Beretta ending 8";
    lines.currentLineNum = 1;
    lines.addNextLine("やっぱイイネ、爆発は。");
    lines.addNextLine("人を楽しませる爆発");
    lines.addNextLine("人を笑わせる爆発");
    lines.addNextLine("これからも");
    lines.addNextLine("色々な爆弾を作って、");
    lines.addNextLine("たくさんの人達を");
    lines.addNextLine("喜ばせてあげたいね。"); // 7
    break;
  case 56:
    lines.sceneName = "Pete ending 5";
    lines.currentLineNum = 5;
    lines.addNextLine("こんにちは、エリヤです。");
    lines.addNextLine("あれから一ヵ月。");
    lines.addNextLine("ピートはあいかわらず");
    lines.addNextLine("ヘンテコな物を作ってばかり。");
    lines.addNextLine("ワックマンさんが");
    lines.addNextLine("ピートの前から");
    lines.addNextLine("姿を消してから");
    lines.addNextLine("どれくらい経ったかな。");
    lines.addNextLine("ピートの事、");
    lines.addNextLine("すごく期待していた");
    lines.addNextLine("みたいだけど、"); // 15
    break;
  case 57:
    lines.sceneName = "Pete ending 6";
    lines.currentLineNum = 5;
    lines.addNextLine("あの調子じゃあね……");
    lines.addNextLine("でも、私も少し");
    lines.addNextLine("期待してるんだ。");
    lines.addNextLine("あと５年もしたらきっと");
    lines.addNextLine("私の背なんかも追い抜いて");
    lines.addNextLine("今よりもっと器用になって、");
    lines.addNextLine("ワックマンさんも驚くような");
    lines.addNextLine("スゴイ奴になっている、");
    lines.addNextLine("そんな気がするナ。"); // 13
    break;
  case 62:
    lines.sceneName = "Normal ending 5";
    lines.currentLineNum = 2;
    lines.addNextLine("借金の返済を終え、");
    lines.addNextLine("平穏を取り戻した俺達は");
    lines.addNextLine("教授の墓参りへと向かった。");
    lines.addNextLine("教授……");
    lines.addNextLine("みんな頑張ったよ。");
    lines.addNextLine("教授との思い出の詰まった");
    lines.addNextLine("研究所を守り抜いたんだ。");
    lines.addNextLine("もう教授があの部屋に");
    lines.addNextLine("戻る事は無いけど");
    lines.addNextLine("これから４人、");
    lines.addNextLine("力を合わせて");
    lines.addNextLine("生きていける。");
    lines.addNextLine("安心して見守っていてくれ。"); // 14
    break;
  case 63:
    lines.sceneName = "Bad ending";
    lines.currentLineNum = 2;
    lines.addNextLine("期限です。");
    lines.addNextLine("約束通り、この研究所は");
    lines.addNextLine("いただきますよ。");
    lines.addNextLine("そして貴方達も");
    lines.addNextLine("私と一緒に");
    lines.addNextLine("来てもらいます。");
    lines.addNextLine("残りの返済が終わるまで");
    lines.addNextLine("働いていただきますよ。");
    lines.addNextLine("………");
    lines.addNextLine("その後、");
    lines.addNextLine("彼等４人の姿を見た者は");
    lines.addNextLine("誰も居ない"); // 13
    break;
  default:
    break;
  }
  
  addSceneLines(index, lines, dst);
}



int main(int argc, char* argv[]) {
  TFileManip::createDirectory("script/orig");
//  TFileManip::createDirectory("rsrc_raw/orig");
//  TFileManip::createDirectory("rsrc_raw/orig/maps");
  
  tableStd.readUtf8("table/orig/toys_rev.tbl");
  tableSaveLoad.readUtf8("table/orig/toys_saveload_rev.tbl");
  
  ToysTranslationSheet sheetAll;
  ToysScriptGenStream streamAll;
  
  streamAll.addAddFont("std", "toys.tbl");
  streamAll.addAddFont("std_narrow", "toys.tbl");
  streamAll.addAddFont("std_italic", "toys.tbl");
  streamAll.addAddFont("std_bold", "toys.tbl");
  streamAll.addAddFont("scene", "toys.tbl");
  streamAll.addAddFont("scene_italic", "toys.tbl");
  
/*  streamAll.addAddFont("std_italic", "toys.tbl");
  streamAll.addAddFont("std_narrow", "toys.tbl");
  streamAll.addAddFont("scene", "toys_scene.tbl");
  streamAll.addAddFont("mini", "toys_mini.tbl");
  streamAll.addAddFont("cred", "toys_mini.tbl");*/
  
  streamAll.addSetFont("std");
  streamAll.addGenericLine("#SETMODE(\"raw\")");
  // TODO
//  streamAll.addSetSize(144, 4);
  streamAll.addSetSize(-1, -1);
  
  //=============================================
  // script files
  //=============================================
  
//  streamAll.addSetBook("script", "Script files");
  streamAll.addSetMetaRegion("script");
  
//  streamAll.addSetRegion("LOAD");

  {
    ToysScriptFileLayout scriptLayout;
    
    for (const auto& item: scriptLayout.scripts) {
      int num = item.first;
      const auto& content = item.second;
      addScriptFileWithLayout(item.first, content, streamAll);
    }
  }
  
  // TEST
/*  {
//    addScriptFile(41, streamAll);
//    addScriptFile(36, streamAll);
//    addScriptFile(140, streamAll);

    addScriptFile(22, streamAll);
    addScriptFile(36, streamAll);
    addScriptFile(37, streamAll);
    addScriptFile(38, streamAll);
    addScriptFile(39, streamAll);
    addScriptFile(40, streamAll);
    addScriptFile(41, streamAll);
    addScriptFile(42, streamAll);
    addScriptFile(82, streamAll);
    addScriptFile(84, streamAll);
    addScriptFile(86, streamAll);
    addScriptFile(88, streamAll);
    addScriptFile(90, streamAll);
    addScriptFile(92, streamAll);
    addScriptFile(94, streamAll);
    addScriptFile(96, streamAll);
    addScriptFile(98, streamAll);
    addScriptFile(100, streamAll);
    addScriptFile(102, streamAll);
    addScriptFile(104, streamAll);
    addScriptFile(106, streamAll);
    addScriptFile(108, streamAll);
    addScriptFile(110, streamAll);
    addScriptFile(112, streamAll);
    addScriptFile(114, streamAll);
    addScriptFile(116, streamAll);
//    addScriptFile(117, streamAll);
    addScriptFile(118, streamAll);
    addScriptFile(120, streamAll);
    addScriptFile(122, streamAll);
    addScriptFile(124, streamAll);
//    addScriptFile(125, streamAll);
    addScriptFile(126, streamAll);
//    addScriptFile(127, streamAll);
    addScriptFile(128, streamAll);
//    addScriptFile(129, streamAll);
    addScriptFile(130, streamAll);
    addScriptFile(132, streamAll);
//    addScriptFile(133, streamAll);
    addScriptFile(134, streamAll);
//    addScriptFile(135, streamAll);
    addScriptFile(136, streamAll);
    addScriptFile(138, streamAll);
    addScriptFile(140, streamAll);
    addScriptFile(142, streamAll);
//    addScriptFile(143, streamAll);
    addScriptFile(144, streamAll);
//    addScriptFile(145, streamAll);
    addScriptFile(146, streamAll);
    addScriptFile(148, streamAll);
    addScriptFile(150, streamAll);
    addScriptFile(152, streamAll);
    addScriptFile(154, streamAll);
//    addScriptFile(155, streamAll);
    addScriptFile(156, streamAll);
//    addScriptFile(157, streamAll);
    addScriptFile(158, streamAll);
//    addScriptFile(159, streamAll);
    addScriptFile(160, streamAll);
    addScriptFile(162, streamAll);
    addScriptFile(164, streamAll);
    addScriptFile(166, streamAll);
    addScriptFile(168, streamAll);
//    addScriptFile(169, streamAll);
    addScriptFile(170, streamAll);
//    addScriptFile(171, streamAll);
    addScriptFile(172, streamAll);
    addScriptFile(174, streamAll);
//    addScriptFile(175, streamAll);
    addScriptFile(176, streamAll);
    addScriptFile(178, streamAll);
    addScriptFile(180, streamAll);
//    addScriptFile(181, streamAll);
    addScriptFile(182, streamAll);
    addScriptFile(184, streamAll);
    addScriptFile(186, streamAll);
    addScriptFile(188, streamAll);
    addScriptFile(190, streamAll);
    addScriptFile(192, streamAll);
    addScriptFile(194, streamAll);
    addScriptFile(196, streamAll);
    addScriptFile(198, streamAll);
//    addScriptFile(199, streamAll);
    addScriptFile(200, streamAll);
    addScriptFile(202, streamAll);
    addScriptFile(204, streamAll);
//    addScriptFile(205, streamAll);
    addScriptFile(206, streamAll);
    addScriptFile(208, streamAll);
    addScriptFile(210, streamAll);
    addScriptFile(212, streamAll);
    addScriptFile(214, streamAll);
    addScriptFile(216, streamAll);
    addScriptFile(218, streamAll);
    addScriptFile(220, streamAll);
    addScriptFile(222, streamAll);
    addScriptFile(224, streamAll);
    addScriptFile(226, streamAll);
    addScriptFile(228, streamAll);
//    addScriptFile(229, streamAll);
    addScriptFile(230, streamAll);
    addScriptFile(1478, streamAll);
    addScriptFile(1480, streamAll);
    addScriptFile(1482, streamAll);
    addScriptFile(1484, streamAll);
    addScriptFile(1486, streamAll);
    addScriptFile(1488, streamAll);
    addScriptFile(1490, streamAll);
    addScriptFile(1492, streamAll);
    addScriptFile(1494, streamAll);
    addScriptFile(1496, streamAll);
    addScriptFile(1498, streamAll);
    addScriptFile(1500, streamAll);
    addScriptFile(1502, streamAll);
    addScriptFile(1504, streamAll);
    addScriptFile(1506, streamAll);
    addScriptFile(1508, streamAll);
    addScriptFile(1510, streamAll);
    addScriptFile(1512, streamAll);
    addScriptFile(1514, streamAll);
    addScriptFile(1516, streamAll);
    addScriptFile(1518, streamAll);
    addScriptFile(1520, streamAll);
    addScriptFile(1522, streamAll);
    addScriptFile(1524, streamAll);
    addScriptFile(1526, streamAll);
    addScriptFile(1528, streamAll);
    addScriptFile(1530, streamAll);
    addScriptFile(1532, streamAll);
    addScriptFile(1534, streamAll);
    addScriptFile(1536, streamAll);
    addScriptFile(1538, streamAll);
    addScriptFile(1540, streamAll);
    addScriptFile(1542, streamAll);
    addScriptFile(1544, streamAll);
    addScriptFile(1546, streamAll);
    addScriptFile(1548, streamAll);
    addScriptFile(1550, streamAll);
    addScriptFile(1552, streamAll);
    addScriptFile(1554, streamAll);
    addScriptFile(1556, streamAll);
    addScriptFile(1558, streamAll);
    addScriptFile(1560, streamAll);
    addScriptFile(1562, streamAll);
    addScriptFile(1564, streamAll);
    addScriptFile(1566, streamAll);
    addScriptFile(1568, streamAll);
    addScriptFile(1570, streamAll);
    addScriptFile(1572, streamAll);
    addScriptFile(1574, streamAll);
    addScriptFile(1576, streamAll);
    addScriptFile(1578, streamAll);
    addScriptFile(1580, streamAll);
    addScriptFile(1582, streamAll);
    addScriptFile(1584, streamAll);
    addScriptFile(1586, streamAll);
    addScriptFile(1588, streamAll);
    addScriptFile(1590, streamAll);
    addScriptFile(1592, streamAll);
    addScriptFile(1594, streamAll);
    addScriptFile(1596, streamAll);
    addScriptFile(1598, streamAll);
    addScriptFile(1600, streamAll);
    addScriptFile(1602, streamAll);
    addScriptFile(1604, streamAll);
    addScriptFile(1606, streamAll);
    addScriptFile(1608, streamAll);
    addScriptFile(1610, streamAll);
    addScriptFile(1612, streamAll);
    addScriptFile(1614, streamAll);
    addScriptFile(1616, streamAll);
    addScriptFile(1618, streamAll);
    addScriptFile(1620, streamAll);
    addScriptFile(1622, streamAll);
    addScriptFile(1624, streamAll);
    addScriptFile(1626, streamAll);
    addScriptFile(1628, streamAll);
    addScriptFile(1630, streamAll);
    addScriptFile(1632, streamAll);
    addScriptFile(1634, streamAll);
    addScriptFile(1636, streamAll);
    addScriptFile(1638, streamAll);
    addScriptFile(1640, streamAll);
    addScriptFile(1642, streamAll);
    addScriptFile(1644, streamAll);
    addScriptFile(1646, streamAll);
    addScriptFile(1648, streamAll);
    addScriptFile(1650, streamAll);
    addScriptFile(1652, streamAll);
    addScriptFile(1654, streamAll);
    addScriptFile(1656, streamAll);
    addScriptFile(1658, streamAll);
    addScriptFile(1660, streamAll);
    addScriptFile(1662, streamAll);
    addScriptFile(1664, streamAll);
    addScriptFile(1666, streamAll);
    addScriptFile(1668, streamAll);
    addScriptFile(1670, streamAll);
    addScriptFile(1672, streamAll);
    addScriptFile(1674, streamAll);
    addScriptFile(1676, streamAll);
    addScriptFile(1678, streamAll);
    addScriptFile(1680, streamAll);
    addScriptFile(1682, streamAll);
    addScriptFile(1684, streamAll);
    addScriptFile(1686, streamAll);
    addScriptFile(1688, streamAll);
    addScriptFile(1690, streamAll);
    addScriptFile(1692, streamAll);
    addScriptFile(1694, streamAll);
    addScriptFile(1696, streamAll);
    addScriptFile(1698, streamAll);
    addScriptFile(1700, streamAll);
    addScriptFile(1702, streamAll);
    addScriptFile(1704, streamAll);
    addScriptFile(1706, streamAll);
    addScriptFile(1708, streamAll);
    addScriptFile(1710, streamAll);
    addScriptFile(1712, streamAll);
    addScriptFile(1714, streamAll);
    addScriptFile(1716, streamAll);
    addScriptFile(1718, streamAll);
    addScriptFile(1720, streamAll);
    addScriptFile(1722, streamAll);
    addScriptFile(1724, streamAll);
    addScriptFile(1726, streamAll);
    addScriptFile(1728, streamAll);
    addScriptFile(1730, streamAll);
    addScriptFile(1732, streamAll);
    addScriptFile(1734, streamAll);
    addScriptFile(1736, streamAll);
    addScriptFile(1738, streamAll);
    addScriptFile(1740, streamAll);
    addScriptFile(1742, streamAll);
    addScriptFile(1744, streamAll);
    addScriptFile(1746, streamAll);
    addScriptFile(1748, streamAll);
    addScriptFile(1750, streamAll);
    addScriptFile(1752, streamAll);
    addScriptFile(1754, streamAll);
    addScriptFile(1756, streamAll);
    addScriptFile(1758, streamAll);
    addScriptFile(1760, streamAll);
    addScriptFile(1762, streamAll);
    addScriptFile(1764, streamAll);
    addScriptFile(1766, streamAll);
    addScriptFile(1768, streamAll);
    addScriptFile(1770, streamAll);
    addScriptFile(1772, streamAll);
    addScriptFile(1774, streamAll);
    addScriptFile(1776, streamAll);*/
    
    
/*    addScriptFile(1022, streamAll);
    addScriptFile(1030, streamAll);
    addScriptFile(1038, streamAll);
    addScriptFile(1092, streamAll);
    addScriptFile(1098, streamAll);
    addScriptFile(1117, streamAll);
    addScriptFile(1145, streamAll);
    addScriptFile(1155, streamAll);
    addScriptFile(1243, streamAll);
    addScriptFile(1285, streamAll);
    addScriptFile(1295, streamAll);
    addScriptFile(1306, streamAll);
    addScriptFile(1307, streamAll);
    addScriptFile(1326, streamAll);
    addScriptFile(1336, streamAll);
    addScriptFile(1348, streamAll);
    addScriptFile(1349, streamAll);
    addScriptFile(1367, streamAll);
    addScriptFile(1377, streamAll);
    addScriptFile(1383, streamAll);
    addScriptFile(1390, streamAll);
    addScriptFile(1391, streamAll);
    addScriptFile(1395, streamAll);
    addScriptFile(1396, streamAll);
    addScriptFile(1415, streamAll);
    addScriptFile(1424, streamAll);
    addScriptFile(1449, streamAll);*/
//  }
  
  //=============================================
  // script files
  //=============================================
  
  streamAll.addSetMetaRegion("scene");
  streamAll.addSetBook("scene", "Subtitled scenes");
  
  streamAll.addSetFont("scene");
  
  streamAll.addSetSize(256, -1);
  
  {
    ToysSceneSubInfo::InfoCollection sceneInfo = ToysSceneSubInfo::getSceneList();
    
    int index = 0;
    for (const auto& item: sceneInfo) {
      addScene(index, item, streamAll);
      
      ++index;
    }
  }
  
  //=============================================
  // LOAD
  //=============================================
  
/*  streamAll.addSetBook("load", "LOAD text");
  streamAll.addSetMetaRegion("load");
  streamAll.addSetRegion("LOAD");
  
  {
//    streamAll.addSetChapter("LOAD_table1", "LOAD: string table 1");
    
    TBufStream ifs;
    ifs.open("disc/files/LOAD.");
    addStringTable(ifs, 0xFE8, 0x1125, "LOAD_str_", streamAll);
    // digit conversion table
    for (int i = 0; i < 10; i++) {
      addStringTable(ifs, 0x18E8 + (i * 4), 0x18E8 + (i * 4) + 3, "LOAD_str_", streamAll);
    }
  }*/
  
  //=============================================
  // maps
  //=============================================
  
/*  streamAll.addSetBook("maps", "Map text");
  streamAll.addSetMetaRegion("maps");
  
  streamAll.addGenericLine("#SETMODE(\"raw\")");
  
  for (int i = 0; i < ToysMsgConsts::numMaps; i++) {
    addMap(i, streamAll);
  }
  
  for (int i = 0; i < ToysMsgConsts::numMaps; i++) {
    addMapProg(i, streamAll);
  }*/
  
  //=============================================
  // talks
  //=============================================
  
/*  streamAll.addSetBook("talk", "Talk text");
  streamAll.addSetMetaRegion("talk");
  
//  streamAll.addGenericLine("#SETMODE(\"raw\")");
  streamAll.addSetFont("std");
  
  for (int i = 0; i < ToysMsgConsts::numTalks; i++) {
    addTalk(i, streamAll);
  }*/
  
  //=============================================
  // battles
  //=============================================
  
/*  streamAll.addSetBook("battle", "Battle text");
  streamAll.addSetMetaRegion("battle");
  
  {
    streamAll.addSetChapter("battle_SMP0", "Battle text: SMP0");
    streamAll.addSetRegion("SMP0");
    
    TBufStream ifs;
    ifs.open("disc/files/SMP0.");
    addStringTable(ifs, 0xAD7A, 0xB4B5, "SMP0_str_", streamAll);
  }
  
  {
    streamAll.addSetChapter("battle_smp1", "Battle text: SMP1");
    streamAll.addSetRegion("SMP1");
    
    TBufStream ifs;
    ifs.open("disc/files/SMP1.");
    addStringTable(ifs, 0xEBB4, 0xF290, "SMP1_str_", streamAll);
  }
  
  {
    streamAll.addSetChapter("battle_smp2", "Battle text: SMP2");
    streamAll.addSetRegion("SMP2");
    
    TBufStream ifs;
    ifs.open("disc/files/SMP2.");
    addStringTable(ifs, 0xC566, 0xCA91, "SMP2_str_", streamAll);
  }
  
  {
    streamAll.addSetChapter("battle_smp3", "Battle text: SMP3");
    streamAll.addSetRegion("SMP3");
    
    TBufStream ifs;
    ifs.open("disc/files/SMP3.");
    addStringTable(ifs, 0x1D6A, 0x1D82, "SMP3_str_", streamAll);
    addStringTable(ifs, 0x7ABC, 0x7E14, "SMP3_str_", streamAll);
  }
  
  // additional strings for translation
  
  {
    streamAll.addSetChapter("battle_new", "Battle text: New for translation");
//    streamAll.addSetRegion("battle_new");
    
    streamAll.addSetPage("battle_new_spellabbrev", "Battle text: Spell names for menu");
    streamAll.addSetRegion("battle_new_spellabbrev");
    streamAll.addSetSize(60, 1);
    streamAll.addSetFailOnBoxOverflow(true);
    streamAll.addPlaceholderStringSet(std::string("battle_spellabbrev")
      , 32, false);
    
    streamAll.addSetPage("battle_new_misc", "Battle text: New misc");
    streamAll.addSetRegion("battle_new_misc");
    streamAll.addSetSize(144, 4);
    
    streamAll.addPlaceholderStringSet(std::string("battle_exclamation")
      , 1, false);
    streamAll.addPlaceholderStringSet(std::string("battle_clearline")
      , 1, false);
    streamAll.addPlaceholderStringSet(std::string("battle_castNoChar")
      , 1, false);
  }
  
  // reset to normal params
  streamAll.addSetFont("std");
  streamAll.addSetSize(144, 4);
  streamAll.addSetFailOnBoxOverflow(false);*/
  
  //=============================================
  // subtitle placeholders
  //=============================================
  
/*  streamAll.addSetBook("subtitle", "Subtitles");
  streamAll.addSetMetaRegion("subtitle");
  
//  streamAll.addSetSize(224, 2);
//  streamAll.addSetSize(240, 2);
//  streamAll.addGenericLine("#SETFAILONBOXOVERFLOW(1)");
  streamAll.addSetFailOnBoxOverflow(true);
  streamAll.addSetFont("scene");
  
  streamAll.addSetChapter(std::string("subtitle-scene"),
    std::string("Scene subtitles"));
  
  streamAll.addSetSize(240, 4);
  
  streamAll.addSetPage(std::string("subtitle-op02"),
    std::string("Opening subtitles"));
  streamAll.addSetRegion(std::string("op02"));
  streamAll.addSetRegionProp("uncompressible", "1");
  streamAll.addPlaceholderStringSet(std::string("op02-sub")
    , 64, true);
    
  for (int i = 0; i < 9; i++) {
    std::string name = std::string("v00")
      + TStringConversion::intToString(i);
    
    streamAll.addSetPage(std::string("subtitle-") + name,
      std::string("Scene subtitles: ") + name);
    streamAll.addSetRegion(std::string(name));
    streamAll.addSetRegionProp("uncompressible", "1");
    streamAll.addPlaceholderStringSet(std::string(name) + "-sub"
      , 64, true);
  }*/
  
  //=============================================
  // ed credits
  //=============================================
  
/*  streamAll.addSetBook("ed_credits", "ED credits");
  streamAll.addSetMetaRegion("ed_credits");
  streamAll.addSetRegion("ed_credits");
  
  streamAll.addSetFailOnBoxOverflow(false);
  streamAll.addSetFont("cred");
  
  streamAll.addSetSize(-1, -1);
  
  for (int i = 0; i < 30; i++) {
    std::string str;
    
    switch (i) {
    // page 0
    case 0: str = "メインプログラム"; break;
    case 1: str = "大竹智"; break;
    // page 1
    case 2: str = "ビジュアルプログラム"; break;
    case 3: str = "佐野浩章"; break;
    case 4: str = "バトルプログラム"; break;
    case 5: str = "陶山博明"; break;
    // page 2
    case 6: str = "キャラクターデザイン"; break;
    case 7: str = "木下崇"; break;
    case 8: str = "サブキャラクターデザイン"; break;
    case 9: str = "斉藤公明"; break;
    // page 3
    case 10: str = "背景グラフィックデザイン"; break;
    case 11: str = "三和重夫"; break;
    case 12: str = "画面設計デザイン"; break;
    case 13: str = "原弘幸"; break;
    // page 4
    case 14: str = "グラフィックデザイン"; break;
    case 15: str = "川和千鶴"; break;
    case 16: str = "協力　牙一族"; break;
    case 17: str = ""; break;
    // page 5
    case 18: str = "サウンドプロデュース"; break;
    case 19: str = "梅津貴陽"; break;
    // page 6
    case 20: str = "プロデュース　小川史生"; break;
    case 21: str = ""; break;
    case 22: str = "原作"; break;
    case 23: str = "監督"; break;
    case 24: str = "遠藤正二郎"; break;
    // page 7
    case 25: str = "制作　ＲＩＯＴ日本テレネット"; break;
    case 26: str = ""; break;
    case 27: str = ""; break;
    case 28: str = ""; break;
    case 29: str = ""; break;
    default:
      break;
    }
    
//    if (!str.empty()) {
      std::string id = std::string("ed_credits-")
        + TStringConversion::intToString(i);
      std::map<std::string, std::string> propertyMap;
      propertyMap["noTerminator"] = "1";
      streamAll.addString(str, 0, 0, id, propertyMap);
//    }
  }*/
  
  //=============================================
  // credits
  //=============================================
  
  streamAll.addSetBook("credits", "Credits");
  streamAll.addSetMetaRegion("credits");
  streamAll.addSetRegion("credits");
  
  streamAll.addSetFailOnBoxOverflow(false);
  // TODO?
//  streamAll.addSetFont("cred_bold");
  
//  streamAll.addSetChapter(std::string("subtitle-scene"),
//    std::string("Scene subtitles"));
  
//  streamAll.addSetSize(248, -1);
  streamAll.addSetSize(-1, -1);
  
  for (int i = 0; i < 260; i++) {
    std::string str;
    
    switch (i) {
    case 0: str = "キャラクターデザイン"; break;
    case 1: str = "そえたかずひろ"; break;
    
    case 2: str = "−ゲームスタッフ−"; break;
    
    case 3: str = "メインプログラム"; break;
    case 4: str = "早坂順一"; break;
    
    case 5: str = "プログラマー"; break;
    case 6: str = "山本耕嗣"; break;
    
    case 7: str = "スクリプション"; break;
    case 8: str = "村川陽生"; break;
    
    case 9: str = "背景グラフィック"; break;
    case 10: str = "石山喜規"; break;
    case 11: str = "村川陽生"; break;
    case 12: str = "ＬＡ-ＭＥＮ"; break;
    
    case 13: str = "ＯＢＪグラフィック"; break;
    case 14: str = "青木健一"; break;
    case 15: str = "坂本健太郎"; break;
    case 16: str = "ＬＡ-ＭＥＮ"; break;
    
    case 17: str = "アイテムグラフィック"; break;
    case 18: str = "豊田匡"; break;
    case 19: str = "ＬＡ-ＭＥＮ"; break;
    
    case 20: str = "テキストワーク"; break;
    case 21: str = "小山田綱一"; break;
    
    case 22: str = "イベント演出／脚本"; break;
    case 23: str = "中尾幸彦"; break;
    case 24: str = "星野宏典"; break;
    
    case 25: str = "音楽"; break;
    case 26: str = "佐藤智志"; break;
    case 27: str = "柳川剛"; break;
    
    case 28: str = "ＳＰＥＣＩＡＬ　ＴＨＡＮＫＳ"; break;
    case 29: str = "伊藤雅俊"; break;
    case 30: str = "西山伸一"; break;
    case 31: str = "吉田誠"; break;
    case 32: str = "スマイリー"; break;
    case 33: str = "城和敏之"; break;
    case 34: str = "宮村幸男"; break;
    case 35: str = "加藤至"; break;
    case 36: str = "金正次郎"; break;
    case 37: str = "後藤信嗣"; break;
    case 38: str = "吉村昭夫"; break;
    case 39: str = "森山圭"; break;
    case 40: str = "坂井志保"; break;
    case 41: str = "大橋俊幸"; break;
    case 42: str = "竹田章浩"; break;
    case 43: str = "藤倉和音"; break;
    case 44: str = "菱沼聡"; break;
    case 45: str = "村松秀樹"; break;
    
    case 46: str = "−アニメーションスタッフ−"; break;
    
    case 47: str = "キャラクターデザイン"; break;
    case 48: str = "絵コンテ／作画監督／演出"; break;
    case 49: str = "そえたかずひろ"; break;
    
    case 50: str = "原画"; break;
    case 51: str = "ウルシダゴウ"; break;
    case 52: str = "鈴木俊二"; break;
    case 53: str = "橘秀樹"; break;
    
    case 54: str = "動画チェック"; break;
    case 55: str = "江山梨恵"; break;
    
    case 56: str = "動画"; break;
    case 57: str = "スタジオたくらんけ"; break;
    case 58: str = "伊藤良太"; break;
    case 59: str = "川田栄三"; break;
    case 60: str = "小松英二"; break;
    case 61: str = "寺田久美子"; break;
    
    case 62: str = "仕上げ"; break;
    case 63: str = "久武純子"; break;
    
    case 64: str = "撮影／編集／仕上げ検査"; break;
    case 65: str = "田中宏侍"; break;
    
    case 66: str = "プロデューサー"; break;
    case 67: str = "近藤康彦"; break;
    case 68: str = "星野宏典"; break;
    
    case 69: str = "ＳＰＥＣＩＡＬ　ＴＨＡＮＫＳ"; break;
    case 70: str = "得能久子"; break;
    case 71: str = "小山田綱一"; break;
    
    case 72: str = "エグゼクティブプロデューサー"; break;
    case 73: str = "高野秀夫"; break;
    
    case 74: str = "スーパーバイザー"; break;
    case 75: str = "加藤功"; break;
    
    case 76: str = "プロデューサー"; break;
    case 77: str = "戸田淳一"; break;
    
    case 78: str = "監督"; break;
    case 79: str = "星野宏典"; break;
    
    case 80: str = "制作／発売"; break;
    case 81: str = "（株）ケイエスエス"; break;
    default:
      
      break;
    }
    
    if (!str.empty()) {
      std::string id = std::string("credits_")
        + TStringConversion::intToString(i);
      std::map<std::string, std::string> propertyMap;
      propertyMap["noTerminator"] = "1";
      streamAll.addString(str, 0, 0, id, propertyMap);
    }
  }
  
  //=============================================
  // new strings
  //=============================================
  
/*  streamAll.addSetBook("new", "New strings for translation");
  streamAll.addSetMetaRegion("new");
  streamAll.addSetFailOnBoxOverflow(false);
  
  //=====
  // city map
  //=====
  
  streamAll.addSetChapter("new_citymap", "City map strings");
  streamAll.addSetRegion("new_citymap");
  streamAll.addSetFont("std");
  streamAll.addSetSize(144, 4);
  
  streamAll.addComment("Name of new spell that activates map");
  streamAll.addPlaceholderString(std::string("new_citymap_spellname"));
  
  streamAll.addComment("Failure message if map can't be opened in current area");
  streamAll.addPlaceholderString(std::string("new_citymap_openfail"));
  
  streamAll.addComment("Initial message shown when map is opened");
  streamAll.addPlaceholderString(std::string("new_citymap_initialopen"));
  
  streamAll.addComment("Map location labels");
  streamAll.addPlaceholderStringSet(std::string("new_citymap_arealabel"), 20);
  
  //=====
  // additional menu options
  //=====
  
  streamAll.addSetChapter("new_options", "Options menu strings");
  streamAll.addSetRegion("new_options");
  streamAll.addSetFont("std");
  streamAll.addSetSize(144, 4);
  
  streamAll.addComment("Text speed setting label");
  streamAll.addPlaceholderString(std::string("new_options_textspeed_name"));
  
  streamAll.addComment("Text speed option: slow");
  streamAll.addPlaceholderString(std::string("new_options_textspeed_slow"));
  streamAll.addComment("Text speed option: normal");
  streamAll.addPlaceholderString(std::string("new_options_textspeed_normal"));
  streamAll.addComment("Text speed option: fast");
  streamAll.addPlaceholderString(std::string("new_options_textspeed_fast"));
  streamAll.addComment("Text speed option: instant");
  streamAll.addPlaceholderString(std::string("new_options_textspeed_instant"));
  
  streamAll.addComment("Additional walk speed setting: fast");
  streamAll.addPlaceholderString(std::string("new_options_walkspeed_fast"));
  
  //=====
  // additional interface messages
  //=====
  
  streamAll.addSetChapter("new_interface", "Interface strings");
  streamAll.addSetRegion("new_interface");
  streamAll.addSetFont("std");
  streamAll.addSetSize(144, 4);
  
  streamAll.addComment("Error message for using 'look' on something with no handler");
  streamAll.addPlaceholderString(std::string("new_interface_lookfail"));
  
  streamAll.addPlaceholderString(std::string("new_interface_lookfail2"));*/
  
  //=============================================
  // export sheets
  //=============================================
  
  {
    std::ofstream ofs;
    ofs.open("script/orig/spec.txt");
    streamAll.exportToSheet(sheetAll, ofs, "dlog");
    sheetAll.exportCsv("script/orig/script.csv");
  }
  
  
  return 0;
}
