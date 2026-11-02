#include "toys/ToysScriptFileLayout.h"
#include "util/TStringConversion.h"
#include "util/TBufStream.h"
#include "util/TParse.h"
#include "util/TSjis.h"
#include "exception/TGenericException.h"
#include <iostream>

using namespace BlackT;

namespace Psx {


int ToysScriptFileLayout::currentScript = 0;

ToysScriptFileLayout::ToysScriptFileLayout()
   {
  addAndSetScriptFile(22, "Save/load menu");
  
  addAndSetScriptFile(36, "Interface and system text");
    addChapter(0x56C, "Interface messages");
//    addChapter(0x1AF0, "Overworld location labels");
    addChapter(0x1AD4, "Overworld location labels");
      addSetSize(0, 96, 1);
      addSetFailOnOverflow(0, true);
//    addChapter(0x1DFC, "Overworld location destination labels");
    addChapter(0x1DE0, "Overworld location destination labels");
      addResetSize(0);
    addChapter(0x2194, "Tool descriptions");
      addSetSize(0, 240, 2);
    addChapter(0x27DC, "Event viewer");
      addStdSetSize(0);
//    addChapter(0xFFFFFF, "New interface strings");
//      addPlaceholder(0xFFFFFF, "New: Sentence-end period");
    
  addAndSetScriptFile(37, "Location names");
      addSetSize(0, 96, 1);
  addAndSetScriptFile(38, "Item names");
      addSetSize(0, 108, 1);
  addAndSetScriptFile(39, "Dummy");
      addStdSetSize(0);
  addAndSetScriptFile(40, "Dummy");
  addAndSetScriptFile(41, "Requests");
//    addSetFailOnOverflow(0, false);
    addSizedChapter(0x1034, "Request names", 12 * 12, 1);
    addSizedChapter(0x2314, "Request descriptions", 16 * 12, 10);
    addStdSizedChapter(0xFD74, "Request end dialogue intro");
    addStdSizedChapter(0x13774, "Request success dialogue");
    addStdSizedChapter(0x1DB04, "Request failure dialogue");
  addAndSetScriptFile(42, "Debug menu?");
    addStdSizedChapter(0x10, "Labels");
  
  addAndSetScriptFile(82, "Dummy");
    addStdSetSize(0);
  
  addAndSetScriptFile(84, "ミラクルジム");
    addStdSizedChapter(0x14, "ミラクルジム");
      addStdSizedPage(0x14, "Main dialogue");
      addNpcNameSizedPage(0x148, "NPC list");
      addStdSizedPage(0x15C, "NPC dialogue");
  
  for (int i = 86; i <= 108; i += 2) {
    addAndSetScriptFile(i, "Miracle Jim dupe (dummy)");
      addStdSetSize(0);
  }
  
  addAndSetScriptFile(110, "Script file 110: パトリック鉱山");
    addStdSizedChapter(0x1A8, "ブドウの森");
      addStdSizedPage(0x1A8, "Main dialogue");
    addStdSizedChapter(0x7D0, "鉱山入り口");
      addStdSizedPage(0x7D0, "Main dialogue");
      addNpcNameSizedPage(0x872, "NPC list");
      addStdSizedPage(0x88E, "NPC dialogue");
    addStdSizedChapter(0x95A, "鉱石取引所");
      addStdSizedPage(0x95A, "Main dialogue");
      addNpcNameSizedPage(0xD9E, "NPC list");
      addStdSizedPage(0xDEE, "NPC dialogue");
    addStdSizedChapter(0x1C5E, "採掘場");
      addStdSizedPage(0x1C5E, "Main dialogue");
      addNpcNameSizedPage(0x1E86, "NPC list");
      addStdSizedPage(0x1EB0, "NPC dialogue");
  
  addAndSetScriptFile(112, "Script file 112: 坑夫街");
    addStdSizedChapter(0x1A0, "鍛治屋");
      addStdSizedPage(0x1A0, "Main dialogue");
      addNpcNameSizedPage(0x466, "NPC list");
      addStdSizedPage(0x49E, "NPC dialogue");
    addStdSizedChapter(0x5E4, "酒場");
      addStdSizedPage(0x5E4, "Main dialogue");
      addNpcNameSizedPage(0x8B8, "NPC list");
      addStdSizedPage(0x8F4, "NPC dialogue");
    addStdSizedChapter(0x11D4, "雑貨屋");
      addStdSizedPage(0x11D4, "Main dialogue");
      addNpcNameSizedPage(0x1438, "NPC list");
      addStdSizedPage(0x1454, "NPC dialogue");
    addStdSizedChapter(0x14F2, "広場");
      addStdSizedPage(0x14F2, "Main dialogue");
//    addStdSizedChapter(0x1736, "???");
//      addStdSizedPage(0x1736, "Main dialogue");
      addNpcNameSizedPage(0x186A, "NPC list");
      addStdSizedPage(0x18BA, "NPC dialogue");
  
  addAndSetScriptFile(114, "Script file 114: ケインズ鉱山");
    addStdSizedChapter(0x1CC, "採掘場");
      addStdSizedPage(0x1CC, "Main dialogue");
//      addSizedPage(0x6F8, "Job info", stdWorkBoxW, 5);
      addWorkSizedPage(0x6F8, "Job info");
      addNpcNameSizedPage(0x74A, "NPC list");
      addStdSizedPage(0x786, "NPC dialogue");
    addStdSizedChapter(0x14E4, "鉱石取引所");
      addStdSizedPage(0x14E4, "Main dialogue");
      addNpcNameSizedPage(0x1696, "NPC list");
      addStdSizedPage(0x1702, "NPC dialogue");
    addStdSizedChapter(0x272A, "坑道奥");
      addStdSizedPage(0x272A, "Main dialogue");
      addNpcNameSizedPage(0x2A36, "NPC list");
      addStdSizedPage(0x2A7E, "NPC dialogue");
      
  addAndSetScriptFile(116, "Script file 116: ケインズ第二鉱山");
    addStdSizedChapter(0x124, "採掘場");
      addStdSizedPage(0x124, "Main dialogue");
      addWorkSizedPage(0x5E4, "Job info");
      addNpcNameSizedPage(0x636, "NPC list");
      addStdSizedPage(0x680, "NPC dialogue");
    addStdSizedChapter(0xFAE, "坑道奥");
      addStdSizedPage(0xFAE, "Main dialogue");
      addNpcNameSizedPage(0x12CE, "NPC list");
      addStdSizedPage(0x1304, "NPC dialogue");
      
  addAndSetScriptFile(118, "Script file 118: 廃棄場");
    addStdSizedChapter(0x120, "スクラップ置き場");
      addStdSizedPage(0x120, "Main dialogue");
    addStdSizedChapter(0x76C, "スクラップ集積所");
      addStdSizedPage(0x76C, "Main dialogue");
      
  addAndSetScriptFile(120, "Script file 120: 製材工場");
    addStdSizedChapter(0x11C, "製材工場");
      addStdSizedPage(0x11C, "Main dialogue");
      addWorkSizedPage(0x4B2, "Job info");
      addNpcNameSizedPage(0x504, "NPC list");
      addStdSizedPage(0x548, "NPC dialogue");
    addStdSizedChapter(0xFBE, "薄暗い森");
      addStdSizedPage(0xFBE, "Main dialogue");
      
  addAndSetScriptFile(122, "Script file 122: 農園");
    addStdSizedChapter(0x74, "綿花農園");
      addStdSizedPage(0x74, "Main dialogue");
      addWorkSizedPage(0x300, "Job info");
      addNpcNameSizedPage(0x34C, "NPC list");
      addStdSizedPage(0x38A, "NPC dialogue");
    addStdSizedChapter(0x6A0, "ブドウ農園");
      addStdSizedPage(0x6A0, "Main dialogue");
      addNpcNameSizedPage(0x886, "NPC list");
      addStdSizedPage(0x89C, "NPC dialogue");
      
  addAndSetScriptFile(124, "Script file 124: 物騒な街道");
    addStdSizedChapter(0x1D0, "青年団の小屋");
      addStdSizedPage(0x1D0, "Main dialogue");
      addNpcNameSizedPage(0x4A0, "NPC list");
      addStdSizedPage(0x4F8, "NPC dialogue");
    addStdSizedChapter(0xC5E, "街道沿いの森");
      addStdSizedPage(0xC5E, "Main dialogue");
      addNpcNameSizedPage(0x137A, "NPC list");
      addStdSizedPage(0x13C6, "NPC dialogue");
    addStdSizedChapter(0x1804, "盗賊団のアジト");
      addStdSizedPage(0x1804, "Main dialogue");
  
  addAndSetScriptFile(126, "Script file 126: 湖に面した農場");
    addStdSizedChapter(0x130, "野生のブドウ林");
      addStdSizedPage(0x130, "Main dialogue");
    addStdSizedChapter(0x784, "小麦畑");
      addStdSizedPage(0x784, "Main dialogue");
      addNpcNameSizedPage(0x86E, "NPC list");
      addStdSizedPage(0x8A8, "NPC dialogue");
    addStdSizedChapter(0xCBC, "ジムハウス");
      addStdSizedPage(0xCBC, "Main dialogue");
      addNpcNameSizedPage(0xE0C, "NPC list");
      addStdSizedPage(0xE18, "NPC dialogue");
    addStdSizedChapter(0xEF6, "ネコハウス");
      addStdSizedPage(0xEF6, "Main dialogue");
      addNpcNameSizedPage(0xF54, "NPC list");
      addStdSizedPage(0xF8C, "NPC dialogue");
  
  addAndSetScriptFile(128, "Script file 128: 廃棄場");
    addStdSizedChapter(0x90, "スクラップ置き場");
      addStdSizedPage(0x90, "Main dialogue");
  
  addAndSetScriptFile(130, "Script file 130: 紡績工場");
    addStdSizedChapter(0x84, "紡績工場");
      addStdSizedPage(0x84, "Main dialogue");
      addWorkSizedPage(0x426, "Job info");
      addNpcNameSizedPage(0x482, "NPC list");
      addStdSizedPage(0x4CE, "NPC dialogue");
      
  addAndSetScriptFile(132, "Script file 132: ウイッグタウン");
    addStdSizedChapter(0x134, "酒場");
      addStdSizedPage(0x134, "Main dialogue");
      addNpcNameSizedPage(0x402, "NPC list");
      addStdSizedPage(0x442, "NPC dialogue");
    addStdSizedChapter(0xCA4, "雑貨屋");
      addStdSizedPage(0xCA4, "Main dialogue");
      addNpcNameSizedPage(0xF90, "NPC list");
      addStdSizedPage(0xFC6, "NPC dialogue");
    addStdSizedChapter(0x1596, "工務店");
      addStdSizedPage(0x1596, "Main dialogue");
      addNpcNameSizedPage(0x183E, "NPC list");
      addStdSizedPage(0x185E, "NPC dialogue");
      
  addAndSetScriptFile(134, "Script file 134: 廃棄場");
    addStdSizedChapter(0x198, "スクラップ置き場");
      addStdSizedPage(0x198, "Main dialogue");
    addStdSizedChapter(0x7D8, "不燃ゴミ置き場");
      addStdSizedPage(0x7D8, "Main dialogue");
    addStdSizedChapter(0xE18, "占いの館");
      addStdSizedPage(0xE18, "Main dialogue");
      
  addAndSetScriptFile(136, "Script file 136: 郊外の工場");
    addStdSizedChapter(0xE4, "ヴェローチェ");
      addStdSizedPage(0xE4, "Main dialogue");
      addNpcNameSizedPage(0x278, "NPC list");
      addStdSizedPage(0x2A8, "NPC dialogue");
      
  addAndSetScriptFile(138, "Script file 138: 農場");
    addStdSizedChapter(0xE8, "鶏小屋");
      addStdSizedPage(0xE8, "Main dialogue");
    addStdSizedChapter(0x730, "自家製パン屋");
      addStdSizedPage(0x730, "Main dialogue");
      addNpcNameSizedPage(0x7E0, "NPC list");
      addStdSizedPage(0x80C, "NPC dialogue");
    addStdSizedChapter(0xC0A, "ブドウ畑");
      addStdSizedPage(0xC0A, "Main dialogue");
      addNpcNameSizedPage(0xDB2, "NPC list");
      addStdSizedPage(0xDC6, "NPC dialogue");
      
  addAndSetScriptFile(140, "Script file 140: トレホ");
    addStdSizedChapter(0x29C, "ルフナの骨董屋");
      addStdSizedPage(0x29C, "Main dialogue");
      addNpcNameSizedPage(0x7DE, "NPC list");
      addStdSizedPage(0x80A, "NPC dialogue");
    addStdSizedChapter(0x3D40, "雑貨屋");
      addStdSizedPage(0x3D40, "Main dialogue");
      addNpcNameSizedPage(0x3F76, "NPC list");
      addStdSizedPage(0x3F86, "NPC dialogue");
    addStdSizedChapter(0x4014, "村の広場");
      addStdSizedPage(0x4014, "Main dialogue");
      addNpcNameSizedPage(0x4188, "NPC list");
      addStdSizedPage(0x4250, "NPC dialogue");
      
  addAndSetScriptFile(142, "Script file 142: 農場");
    addStdSizedChapter(0x13C, "倉庫");
      addStdSizedPage(0x13C, "Main dialogue");
    addStdSizedChapter(0x7A8, "精肉工房");
      addStdSizedPage(0x7A8, "Main dialogue");
      addNpcNameSizedPage(0x8CC, "NPC list");
      addStdSizedPage(0x8EC, "NPC dialogue");
    addStdSizedChapter(0xD52, "小麦畑");
      addStdSizedPage(0xD52, "Main dialogue");
      addNpcNameSizedPage(0xF10, "NPC list");
      addStdSizedPage(0xF4E, "NPC dialogue");
  
  addAndSetScriptFile(144, "Script file 144: 薄暗い森");
    addStdSizedChapter(0x164, "製材小屋");
      addStdSizedPage(0x164, "Main dialogue");
      addNpcNameSizedPage(0x3C2, "NPC list");
      addStdSizedPage(0x3D0, "NPC dialogue");
    addStdSizedChapter(0x4A8, "村長の森");
      addStdSizedPage(0x4A8, "Main dialogue");
    addStdSizedChapter(0xB0C, "研究所の森");
      addStdSizedPage(0xB0C, "Main dialogue");
  
  addAndSetScriptFile(146, "Script file 146: 山小屋");
    addStdSizedChapter(0x58, "陶芸家の小屋");
      addStdSizedPage(0x58, "Main dialogue");
  
  addAndSetScriptFile(148, "Script file 148: ハロゲイト");
    addStdSizedChapter(0x204, "街角");
      addStdSizedPage(0x204, "Main dialogue");
      addNpcNameSizedPage(0x400, "NPC list");
      addStdSizedPage(0x484, "NPC dialogue");
    addStdSizedChapter(0xF02, "デパート");
      addStdSizedPage(0xF02, "Main dialogue");
      addNpcNameSizedPage(0x11A4, "NPC list");
      addStdSizedPage(0x11D2, "NPC dialogue");
    addStdSizedChapter(0x12E2, "酒場");
      addStdSizedPage(0x12E2, "Main dialogue");
      addNpcNameSizedPage(0x1596, "NPC list");
      addStdSizedPage(0x1644, "NPC dialogue");
    addStdSizedChapter(0x23EE, "ハロゲイト本社");
      addStdSizedPage(0x23EE, "Main dialogue");
      addNpcNameSizedPage(0x2626, "NPC list");
      addStdSizedPage(0x266A, "NPC dialogue");
  
  addAndSetScriptFile(150, "Script file 150: クロンメル");
    addStdSizedChapter(0x14C, "街角");
      addStdSizedPage(0x14C, "Main dialogue");
      addNpcNameSizedPage(0x45E, "NPC list");
      addStdSizedPage(0x4AE, "NPC dialogue");
    addStdSizedChapter(0xEB0, "ショールーム");
      addStdSizedPage(0xEB0, "Main dialogue");
      addNpcNameSizedPage(0xF30, "NPC list");
      addStdSizedPage(0xF78, "NPC dialogue");
    addStdSizedChapter(0x179A, "酒場");
      addStdSizedPage(0x179A, "Main dialogue");
      addNpcNameSizedPage(0x1942, "NPC list");
      addStdSizedPage(0x1994, "NPC dialogue");
    addStdSizedChapter(0x1EA8, "クロンメル本社");
      addStdSizedPage(0x1EA8, "Main dialogue");
      addNpcNameSizedPage(0x1F42, "NPC list");
      addStdSizedPage(0x1F88, "NPC dialogue");
  
  addAndSetScriptFile(152, "Script file 152: クロンメル研究所");
    addStdSizedChapter(0xCC, "クロンメル研究所");
      addStdSizedPage(0xCC, "Main dialogue");
      addNpcNameSizedPage(0x27E, "NPC list");
      addStdSizedPage(0x2AE, "NPC dialogue");
    addStdSizedChapter(0x486, "坑道入り口");
      addStdSizedPage(0x486, "Main dialogue");
      addNpcNameSizedPage(0x5C8, "NPC list");
      addStdSizedPage(0x5E4, "NPC dialogue");
    addStdSizedChapter(0x730, "社長室");
      addStdSizedPage(0x730, "Main dialogue");
      addNpcNameSizedPage(0x8C6, "NPC list");
      addStdSizedPage(0x8D2, "NPC dialogue");
    addStdSizedChapter(0x94C, "新ヴェローチェ");
      addStdSizedPage(0x94C, "Main dialogue");
      addNpcNameSizedPage(0xADE, "NPC list");
      addStdSizedPage(0xB0E, "NPC dialogue");
  
  addAndSetScriptFile(154, "Script file 154: 巨大倉庫群");
    addStdSizedChapter(0xE8, "第一倉庫");
      addStdSizedPage(0xE8, "Main dialogue");
      addWorkSizedPage(0x3EC, "Job info");
      addNpcNameSizedPage(0x42C, "NPC list");
      addStdSizedPage(0x45C, "NPC dialogue");
    addStdSizedChapter(0x616, "第二倉庫");
      addStdSizedPage(0x616, "Main dialogue");
      addNpcNameSizedPage(0xB48, "NPC list");
      addStdSizedPage(0xB88, "NPC dialogue");
  
  addAndSetScriptFile(156, "Script file 156: 郊外の住宅地");
    addStdSizedChapter(0xA0, "印刷工場");
      addStdSizedPage(0xA0, "Main dialogue");
      addNpcNameSizedPage(0x246, "NPC list");
      addStdSizedPage(0x286, "NPC dialogue");
    addStdSizedChapter(0x834, "街角");
      addStdSizedPage(0x834, "Main dialogue");
      addNpcNameSizedPage(0x9EA, "NPC list");
      addStdSizedPage(0xA4A, "NPC dialogue");
  
  addAndSetScriptFile(158, "Script file 158: 農園");
    addStdSizedChapter(0xEC, "ブドウ畑");
      addStdSizedPage(0xEC, "Main dialogue");
      addNpcNameSizedPage(0x37E, "NPC list");
      addStdSizedPage(0x3C8, "NPC dialogue");
    addStdSizedChapter(0x7D4, "麻の群生地");
      addStdSizedPage(0x7D4, "Main dialogue");
  
  addAndSetScriptFile(160, "Script file 160: 廃棄場");
    addStdSizedChapter(0x1E8, "スクラップ置き場");
      addStdSizedPage(0x1E8, "Main dialogue");
      addNpcNameSizedPage(0x7EE, "NPC list");
      addStdSizedPage(0x7FC, "NPC dialogue");
    addStdSizedChapter(0x81E, "不燃ゴミ置き場");
      addStdSizedPage(0x81E, "Main dialogue");
      addNpcNameSizedPage(0xE24, "NPC list");
      addStdSizedPage(0xE32, "NPC dialogue");
    addStdSizedChapter(0x1046, "カラスの巣");
      addStdSizedPage(0x1046, "Main dialogue");
      addNpcNameSizedPage(0x16D0, "NPC list");
      addStdSizedPage(0x1700, "NPC dialogue");
  
  addAndSetScriptFile(162, "Script file 162: 海岸沿いの農場");
    addStdSizedChapter(0x40, "ブドウの農園");
      addStdSizedPage(0x40, "Main dialogue");
      addNpcNameSizedPage(0x1CC, "NPC list");
      addStdSizedPage(0x216, "NPC dialogue");
  
  addAndSetScriptFile(164, "Script file 164: 郊外の工場群");
    addStdSizedChapter(0xC4, "プレス工場");
      addStdSizedPage(0xC4, "Main dialogue");
      addWorkSizedPage(0x370, "Job info");
      addNpcNameSizedPage(0x3C0, "NPC list");
      addStdSizedPage(0x3EA, "NPC dialogue");
    addStdSizedChapter(0x63C, "部品工場");
      addStdSizedPage(0x63C, "Main dialogue");
      addNpcNameSizedPage(0x7D4, "NPC list");
      addStdSizedPage(0x7E2, "NPC dialogue");
    addStdSizedChapter(0x870, "カンヅメ工場");
      addStdSizedPage(0x870, "Main dialogue");
      addWorkSizedPage(0xA2E, "Job info");
      addNpcNameSizedPage(0xA7E, "NPC list");
      addStdSizedPage(0xABA, "NPC dialogue");
  
  addAndSetScriptFile(166, "Script file 166: プレストン");
    addStdSizedChapter(0x120, "デイリーサン");
      addStdSizedPage(0x120, "Main dialogue");
      addNpcNameSizedPage(0x31E, "NPC list");
      addStdSizedPage(0x396, "NPC dialogue");
    addStdSizedChapter(0x1490, "鉄道駅");
      addStdSizedPage(0x1490, "Main dialogue");
      addNpcNameSizedPage(0x1540, "NPC list");
      addStdSizedPage(0x158E, "NPC dialogue");
    addStdSizedChapter(0x1BEC, "図書館");
      addStdSizedPage(0x1BEC, "Main dialogue");
      addNpcNameSizedPage(0x1EC6, "NPC list");
      addStdSizedPage(0x1F2E, "NPC dialogue");
  
  addAndSetScriptFile(168, "Script file 168: コルチェスター");
    addStdSizedChapter(0x154, "大学病院");
      addStdSizedPage(0x154, "Main dialogue");
      addWorkSizedPage(0x45E, "Job info");
      addNpcNameSizedPage(0x4B8, "NPC list");
      addStdSizedPage(0x4F8, "NPC dialogue");
    addStdSizedChapter(0x119A, "研究室");
      addStdSizedPage(0x119A, "Main dialogue");
      addWorkSizedPage(0x15DA, "Job info");
      addNpcNameSizedPage(0x161E, "NPC list");
      addStdSizedPage(0x166A, "NPC dialogue");
    addStdSizedChapter(0x2608, "薬局");
      addStdSizedPage(0x2608, "Main dialogue");
      addNpcNameSizedPage(0x2782, "NPC list");
      addStdSizedPage(0x279E, "NPC dialogue");
  
  addAndSetScriptFile(170, "Script file 170: 廃棄場");
    addStdSizedChapter(0x1B0, "スクラップ置き場");
      addStdSizedPage(0x1B0, "Main dialogue");
    addStdSizedChapter(0x7C0, "スクラップの城");
      addStdSizedPage(0x7C0, "Main dialogue");
    addStdSizedChapter(0xDDC, "スクラップの城");
      addStdSizedPage(0xDDC, "Main dialogue");
  
  addAndSetScriptFile(172, "Script file 172: 廃棄場");
    addStdSizedChapter(0x120, "スクラップ置き場");
      addStdSizedPage(0x120, "Main dialogue");
    addStdSizedChapter(0x76A, "不燃ゴミ置き場");
      addStdSizedPage(0x76A, "Main dialogue");
  
  addAndSetScriptFile(174, "Script file 174: 郊外の工場群");
    addStdSizedChapter(0x10C, "パトリック工房");
      addStdSizedPage(0x10C, "Main dialogue");
      addNpcNameSizedPage(0x194, "NPC list");
      addStdSizedPage(0x1A8, "NPC dialogue");
    addStdSizedChapter(0x4B2, "パトリック工房");
      addStdSizedPage(0x4B2, "Main dialogue");
      addNpcNameSizedPage(0x918, "NPC list");
      addStdSizedPage(0x968, "NPC dialogue");
    addStdSizedChapter(0xDB6, "パーツセンター");
      addStdSizedPage(0xDB6, "Main dialogue");
      addNpcNameSizedPage(0x1048, "NPC list");
      addStdSizedPage(0x1084, "NPC dialogue");
  
  addAndSetScriptFile(176, "Script file 176: ポートパトリック");
    addStdSizedChapter(0x160, "街角");
      addStdSizedPage(0x160, "Main dialogue");
      addNpcNameSizedPage(0x3B4, "NPC list");
      addStdSizedPage(0x41C, "NPC dialogue");
    addStdSizedChapter(0x1030, "ワックマン邸");
      addStdSizedPage(0x1030, "Main dialogue");
      addNpcNameSizedPage(0x1204, "NPC list");
      addStdSizedPage(0x124A, "NPC dialogue");
    addStdSizedChapter(0x151A, "骨董屋");
      addStdSizedPage(0x151A, "Main dialogue");
      addNpcNameSizedPage(0x170A, "NPC list");
      addStdSizedPage(0x174A, "NPC dialogue");
    addStdSizedChapter(0x1BA0, "パトリック本社");
      addStdSizedPage(0x1BA0, "Main dialogue");
      addNpcNameSizedPage(0x1D6E, "NPC list");
      addStdSizedPage(0x1DB0, "NPC dialogue");
  
  addAndSetScriptFile(178, "Script file 178: ケインズ港");
    addStdSizedChapter(0xF4, "製鉄所");
      addStdSizedPage(0xF4, "Main dialogue");
      addNpcNameSizedPage(0x23A, "NPC list");
      addStdSizedPage(0x26A, "NPC dialogue");
    addStdSizedChapter(0x8D4, "造船所");
      addStdSizedPage(0x8D4, "Main dialogue");
      addNpcNameSizedPage(0xA62, "NPC list");
      addStdSizedPage(0xA9E, "NPC dialogue");
    addStdSizedChapter(0x10FE, "酒場");
      addStdSizedPage(0x10FE, "Main dialogue");
      addNpcNameSizedPage(0x12BE, "NPC list");
      addStdSizedPage(0x1306, "NPC dialogue");
  
  addAndSetScriptFile(180, "Script file 180: ケインズ");
    addStdSizedChapter(0x1E0, "街角");
      addStdSizedPage(0x1E0, "Main dialogue");
      addNpcNameSizedPage(0x4C6, "NPC list");
      addStdSizedPage(0x54E, "NPC dialogue");
    addStdSizedChapter(0x9C8, "酒場");
      addStdSizedPage(0x9C8, "Main dialogue");
      addNpcNameSizedPage(0xC98, "NPC list");
      addStdSizedPage(0xD0E, "NPC dialogue");
    addStdSizedChapter(0x1498, "工務店");
      addStdSizedPage(0x1498, "Main dialogue");
      addNpcNameSizedPage(0x1738, "NPC list");
      addStdSizedPage(0x1762, "NPC dialogue");
    addStdSizedChapter(0x1940, "ケインズ本社");
      addStdSizedPage(0x1940, "Main dialogue");
      addNpcNameSizedPage(0x1B22, "NPC list");
      addStdSizedPage(0x1B66, "NPC dialogue");
  
  addAndSetScriptFile(182, "Script file 182: 船着き場");
    addStdSizedChapter(0xC4, "国境");
      addStdSizedPage(0xC4, "Main dialogue");
      addNpcNameSizedPage(0x3A0, "NPC list");
      addStdSizedPage(0x3E2, "NPC dialogue");
    addStdSizedChapter(0x81A, "架橋工事現場");
      addStdSizedPage(0x81A, "Main dialogue");
      addNpcNameSizedPage(0xA54, "NPC list");
      addStdSizedPage(0xA94, "NPC dialogue");
  
  for (int i = 184; i <= 194; i += 2) {
    addAndSetScriptFile(i, "Miracle Jim dupe (dummy)");
      addStdSetSize(0);
  }
  
  addAndSetScriptFile(196, "Script file 196: コルバ");
    addStdSizedChapter(0x12C, "酒場");
      addStdSizedPage(0x12C, "Main dialogue");
      addNpcNameSizedPage(0x3FC, "NPC list");
      addStdSizedPage(0x468, "NPC dialogue");
    addStdSizedChapter(0x11DA, "工務店");
      addStdSizedPage(0x11DA, "Main dialogue");
      addNpcNameSizedPage(0x149E, "NPC list");
      addStdSizedPage(0x14B8, "NPC dialogue");
    addStdSizedChapter(0x16B6, "国境");
      addStdSizedPage(0x16B6, "Main dialogue");
      addNpcNameSizedPage(0x179E, "NPC list");
      addStdSizedPage(0x182C, "NPC dialogue");
  
  for (int i = 198; i <= 198; i += 2) {
    addAndSetScriptFile(i, "Miracle Jim dupe (dummy)");
      addStdSetSize(0);
  }
  
  addAndSetScriptFile(200, "Script file 200: ゴム林");
    addStdSizedChapter(0x120, "自生ゴム林");
      addStdSizedPage(0x120, "Main dialogue");
    addStdSizedChapter(0x72A, "湖岸の湿地帯");
      addStdSizedPage(0x72A, "Main dialogue");
  
  for (int i = 202; i <= 204; i += 2) {
    addAndSetScriptFile(i, "Miracle Jim dupe (dummy)");
      addStdSetSize(0);
  }
  
  addAndSetScriptFile(206, "Script file 206: 鉱山");
    addStdSizedChapter(0x80, "坑道入り口");
      addStdSizedPage(0x80, "Main dialogue");
      addWorkSizedPage(0x328, "Job info");
      addNpcNameSizedPage(0x386, "NPC list");
      addStdSizedPage(0x3C6, "NPC dialogue");
  
  for (int i = 208; i <= 228; i += 2) {
    addAndSetScriptFile(i, "Miracle Jim dupe (dummy)");
      addStdSetSize(0);
  }
  
  addAndSetScriptFile(230, "Script file 230: 離れ小島");
    addStdSizedChapter(0xE0, "海岸沿いの洞穴");
      addStdSizedPage(0xE0, "Main dialogue");
    addStdSizedChapter(0x748, "石油王の屋敷");
      addStdSizedPage(0x748, "Main dialogue");
      addNpcNameSizedPage(0x9D2, "NPC list");
      addStdSizedPage(0xA0E, "NPC dialogue");
  
  // TODO
  for (int i = 1478; i <= 1776; i += 2) {
    addAndSetScriptFile_noBook(i, "");
    // HACK
    if (i == 1478) addBook(0, "Dialogue cutscenes");
    
    std::string name = "";
    switch (i) {
    case 1478:
      name = "After debt payment #1";
      break;
    case 1480:
      name = "After debt payment #3";
      break;
    case 1482:
      name = "After debt payment #4";
      break;
    case 1484:
      name = "After debt payment #5";
      break;
    case 1486:
      name = "After debt payment #6??";
      break;
    case 1488:
      name = "After debt payment #8";
      break;
    case 1490:
      name = "Tutorial if 機械部品の調達１ request passed";
      break;
    case 1492:
      name = "Tutorial if 機械部品の調達１ request failed";
      break;
    case 1494:
      name = "Tutorial after completing フエの調達 request";
      break;
    case 1496:
      name = "Tutorial if ガラス玉の調達 request failed";
      break;
    case 1498:
      name = "Tutorial after 樽の調達 request";
      break;
    case 1500:
      name = "Tutorial if 鉄板の調達 request passed";
      break;
    case 1502:
      name = "After completing 斧の修理 request";
      break;
    case 1504:
      name = "Tutorial if ゴムホースの調達 request failed";
      break;
    case 1506:
      name = "Tutorial if 木炭の調達 request failed";
      break;
    case 1508:
      name = "After completing ロープの調達 request";
      break;
    case 1510:
      name = "If 自動精肉装置の作成 request passed";
      break;
    case 1512:
      name = "After completing 自動精肉装置の作成 request";
      break;
    case 1514:
      name = "If 養卵器の作成 request passed";
      break;
    case 1516:
      name = "After completing 紙と鉛筆の調達 request";
      break;
    case 1518:
      name = "After completing 双眼鏡の調達 request";
      break;
    case 1520:
      name = "After completing ミネラル水の調達 request";
      break;
    case 1522:
      name = "After completing 紡績機の修理の調達 request";
      break;
    case 1524:
      name = "After 井戸の修理 request passed";
      break;
    case 1526:
      name = "After completing 井戸の修理 request";
      break;
    case 1528:
      name = "After 蓄音機の作成 request passed";
      break;
    case 1530:
      name = "After 蓄音機の作成 request failed";
      break;
    case 1532:
      name = "After completing 望遠鏡の作成 request";
      break;
    case 1534:
      name = "Tutorial after completing 自転車の作成 request";
      break;
    case 1536:
      name = "After completing 山狩り request";
      break;
    case 1538:
      name = "After ステンレス鋼の調達 request failed (probably)";
      break;
    case 1540:
      name = "After completing トロッコの修理 request";
      break;
    case 1542:
      name = "After 黒色火薬の調達 request failed";
      break;
    case 1544:
      name = "After タイヤの調達 request passed";
      break;
    case 1546:
      name = "If all grapes taken from 製材工場's 薄暗い森";
      break;
    case 1548:
      name = "If all trees cut down in 研究所の森";
      break;
    case 1550:
      name = "If all trees cut down in 村長の森";
      break;
    case 1552:
      name = "If all クズ鉄 taken from スクラップ置き場 west of プレストン";
      break;
    case 1554:
      name = "If all 壊れた紡績機 taken from スクラップの城 west of プレストン";
      break;
    case 1556:
      name = "If all コンテナ taken from スクラップの城 west of プレストン";
      break;
    case 1558:
      name = "Stopping on 物騒な街道 at appropriate point in the plot";
      break;
    case 1560:
      name = "After hearing conversation script_124_str_0x968 (bandit hideout abandoned)";
      break;
    case 1562:
      name = "After hearing e.g. conversation script_168_str_0xD22 (cyborg surgery)";
      break;
    case 1564:
      name = "After debt payment #9";
      break;
    case 1566:
      name = "After debt payment #10";
      break;
    case 1568:
      name = "After debt payment #11";
      break;
    case 1570:
      name = "After debt payment #12";
      break;
    case 1572:
      name = "After debt payment #14 1";
      break;
    case 1574:
      name = "After debt payment #14 2";
      break;
    case 1576:
      name = "After completing 黒色火薬の調達４ request?";
      break;
    case 1578:
      name = "After completing 指輪の作成 request";
      break;
    case 1580:
      name = "After first アルバイト completed at ケインズ鉱山	";
      break;
    case 1582:
      name = "After first アルバイト completed at 第一倉庫";
      break;
    case 1584:
      name = "After first アルバイト completed at 大学病院";
      break;
    case 1586:
      name = "After hearing conversation script_140_str_0x4D02 (crying doll)";
      break;
    case 1588:
      name = "After hearing conversation script_140_str_0x4AF6 (doll with growing hair)";
      break;
    case 1590:
      name = "After hearing conversation script_180_str_0x3DEC (new propeller idea)";
      break;
    case 1592:
      name = "Probably after failing mine pump request";
      break;
    case 1594:
      name = "After 汲水ポンプの作成１ request passed";
      break;
    case 1596:
      name = "After 汲水ポンプの作成１ request passed";
      break;
    case 1598:
      name = "After completing レース用車体の作成 request";
      break;
    case 1600:
      name = "After 秘密兵器 request passed";
      break;
    case 1604:
      name = "After 秘密兵器 request failed";
      break;
    case 1606:
      name = "After 形見の機械時計 request passed";
      break;
    case 1608:
      name = "After 形見の機械時計 request failed";
      break;
    case 1610:
      name = "After 南海の石油王 request passed";
      break;
    case 1612:
      name = "After completing 幻のワイン request";
      break;
    case 1614:
      name = "After failing 幻のワイン request";
      break;
    case 1616:
      name = "After ブルブルマシーンの調達 request passed";
      break;
    case 1618:
      name = "After 化粧水の調達 request passed";
      break;
    case 1620:
      name = "After 国境橋の設計図の作成 request passed";
      break;
    case 1622:
      name = "After 茶器の調達 request passed";
      break;
    case 1624:
      name = "After 鉄板の調達 request passed";
      break;
    case 1626:
      name = "After チューブタイヤ2の調達 request passed";
      break;
    case 1630:
      name = "After オレの武器 request passed";
      break;
    case 1632:
      name = "After ボードゲームの調達 request passed";
      break;
    case 1634:
      name = "After 電話器の調達 request passed";
      break;
    case 1636:
      name = "After スケッチの依頼 request passed";
      break;
    case 1638:
      name = "After 冷蔵庫の調達 request passed";
      break;
    case 1640:
      name = "After フィリップの遺作 request passed";
      break;
    case 1642:
      name = "After ドリルマシーン request passed";
      break;
    case 1644:
      name = "After 資材の調達３ request passed";
      break;
    case 1646:
      name = "After debt payment #16";
      break;
    case 1648:
      name = "After debt payment #17";
      break;
    case 1650:
      name = "After debt payment #18";
      break;
    case 1652:
      name = "After 木炭の調達２ request failed";
      break;
    case 1654:
      name = "After completing ニトログリセリンの調達 request?";
      break;
    case 1656:
      name = "After completing ドリルマシーン２ request";
      break;
    case 1658:
      name = "After debt payment #19";
      break;
    case 1660:
      name = "After debt payment #20";
      break;
    case 1662:
      name = "After debt payment #21";
      break;
    case 1664:
      name = "After debt payment #22 1";
      break;
    case 1666:
      name = "After debt payment #22 2";
      break;
    case 1668:
      name = "After debt payment #23";
      break;
    case 1670:
      name = "After completing ユクカワノナガレハ… request 1";
      break;
    case 1672:
      name = "After completing ユクカワノナガレハ… request 2";
      break;
    case 1674:
      name = "After completing ユクカワノナガレハ… request 3";
      break;
    case 1676:
      name = "After second 時限式強力爆薬の依頼 request passed 1";
      break;
    case 1678:
      name = "After second 時限式強力爆薬の依頼 request passed 2";
      break;
    case 1680:
      name = "After 新型モデル車の依頼 request passed";
      break;
    case 1682:
      name = "Intro";
      break;
    case 1684:
      name = "After 眼鏡の作成 request passed";
      break;
    case 1686:
      name = "After completing 黒色火薬の調達３ request";
      break;
    case 1688:
      name = "After 愛の射撃手 request passed";
      break;
    case 1690:
      name = "After 電子ヲルガンの調達 request passed";
      break;
    case 1692:
      name = "After 高級紅茶セットの調達 request passed";
      break;
    case 1694:
      name = "After completing 浮き輪の調達１ request (if initial debt not paid?)";
      break;
    case 1696:
      name = "New car model announcement, non-Max route (349+ lab reputation?)";
      break;
    case 1698:
      name = "After completing 打ち上げ花火の調達 request 1";
      break;
    case 1700:
      name = "After completing 打ち上げ花火の調達 request 2";
      break;
    case 1702:
      name = "After completing 打ち上げ花火の調達 request 3";
      break;
    case 1704:
      name = "After completing 打ち上げ花火の調達 request 4";
      break;
    case 1706:
      name = "After 魔法瓶の調達 request passed";
      break;
    case 1708:
      name = "After first visit to ネコハウス";
      break;
    case 1710:
      name = "Part-time work at hospital";
      break;
    case 1712:
      name = "Genre tutorial";
      break;
    case 1714:
      name = "After リュックサックの調達 request passed";
      break;
    case 1716:
      name = "After さよならジム request passed 1";
      break;
    case 1718:
      name = "After さよならジム request passed 2";
      break;
    case 1720:
      name = "After さよならジム request passed 3";
      break;
    case 1722:
      name = "After 磁気式録音機の調達 request passed";
      break;
    case 1724:
      name = "After completing コンプレッサーの調達 request";
      break;
    case 1726:
      name = "Unused?";
      break;
    default:
      break;
    }
    
    std::string finalName = std::string("Cutscene script file ")
      + TStringConversion::intToString(i);
    
    if (!name.empty()) {
      finalName = finalName + ": " + name;
    }
    
    addStdSizedChapter(0, finalName);
//    addStdSetSize(0);
//    addStdSizedChapter(0xE0, "海岸沿いの洞穴");
  }
}

void ToysScriptFileLayout::setCurrentScript(int index) {
  currentScript = index;
}

void ToysScriptFileLayout::addAndSetScriptFile(int index, std::string name) {
  setCurrentScript(index);
  scripts[currentScript].name = name;
  // HACK
  addBook(0, name);
}

void ToysScriptFileLayout::addAndSetScriptFile_noBook(int index, std::string name) {
  setCurrentScript(index);
  scripts[currentScript].name = name;
}

void ToysScriptFileLayout::addSetSize(int pos, int w, int h) {
  Division div;
  div.position = pos;
  div.type = Division::type_setSize;
  div.w = w;
  div.h = h;
  scripts.at(currentScript).divisions.push_back(div);
}

void ToysScriptFileLayout::addStdSetSize(int pos) {
  addSetSize(pos, stdBoxW, stdBoxH);
}

void ToysScriptFileLayout::addResetSize(int pos) {
  addSetSize(pos, -1, -1);
}

void ToysScriptFileLayout::addSetFailOnOverflow(int pos, bool on) {
  Division div;
  div.position = pos;
  if (on)
    div.type = Division::type_setFailOnOverflowOn;
  else
    div.type = Division::type_setFailOnOverflowOff;
  scripts.at(currentScript).divisions.push_back(div);
}

void ToysScriptFileLayout::addBook(int pos, std::string name) {
  Division div;
  div.position = pos;
  div.type = Division::type_book;
  div.name = name;
  scripts.at(currentScript).divisions.push_back(div);
}

void ToysScriptFileLayout::addChapter(int pos, std::string name) {
  Division div;
  div.position = pos;
  div.type = Division::type_chapter;
  div.name = name;
  scripts.at(currentScript).divisions.push_back(div);
}

void ToysScriptFileLayout::addSizedChapter(int pos, std::string name, int w, int h) {
  addChapter(pos, name);
  addSetSize(pos, w, h);
}

void ToysScriptFileLayout::addStdSizedChapter(int pos, std::string name) {
  addChapter(pos, name);
  addSetSize(pos, stdBoxW, stdBoxH);
}

void ToysScriptFileLayout::addNpcNameSizedChapter(int pos, std::string name) {
  addChapter(pos, name);
  addSetSize(pos, stdNpcNameBoxW, stdNpcNameBoxH);
}

void ToysScriptFileLayout::addPage(int pos, std::string name) {
  Division div;
  div.position = pos;
  div.type = Division::type_page;
  div.name = name;
  scripts.at(currentScript).divisions.push_back(div);
}

void ToysScriptFileLayout::addSizedPage(int pos, std::string name, int w, int h) {
  addPage(pos, name);
  addSetSize(pos, w, h);
}

void ToysScriptFileLayout::addStdSizedPage(int pos, std::string name) {
  addPage(pos, name);
  addSetSize(pos, stdBoxW, stdBoxH);
}

void ToysScriptFileLayout::addWorkSizedPage(int pos, std::string name) {
  addPage(pos, name);
  addSetSize(pos, stdWorkBoxW, stdWorkBoxH);
}

void ToysScriptFileLayout::addNpcNameSizedPage(int pos, std::string name) {
  addPage(pos, name);
  addSetSize(pos, stdNpcNameBoxW, stdNpcNameBoxH);
}

void ToysScriptFileLayout::addComment(int pos, std::string name) {
  Division div;
  div.position = pos;
  div.type = Division::type_comment;
  div.name = name;
  scripts.at(currentScript).divisions.push_back(div);
}

void ToysScriptFileLayout::addPlaceholder(int pos, std::string name) {
  addComment(pos, name);
  
  Division div;
  div.position = pos;
  div.type = Division::type_placeholder;
//  div.name = name;
  scripts.at(currentScript).divisions.push_back(div);
}


}
