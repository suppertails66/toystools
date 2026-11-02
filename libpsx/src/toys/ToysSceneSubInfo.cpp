#include "toys/ToysSceneSubInfo.h"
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


ToysSceneSubInfo::Info::Info()
  : grpPackId(0),
    spriteSheetDefId(0),
    targetGrpIndex(0),
    basePage(0),
    numPages(0),
    baseGrpX(0) { }

ToysSceneSubInfo::Info::Info(int grpPackId, int spriteSheetDefId)
  : grpPackId(grpPackId),
    spriteSheetDefId(spriteSheetDefId),
    targetGrpIndex(0),
    basePage(0),
    numPages(0),
    baseGrpX(0) { }
  
ToysSceneSubInfo::Info::Info(int grpPackId, int spriteSheetDefId, int targetGrpIndex,
     int basePage, int numPages, int baseGrpX = 0)
   : grpPackId(grpPackId),
    spriteSheetDefId(spriteSheetDefId),
    targetGrpIndex(targetGrpIndex),
    basePage(basePage),
    numPages(numPages),
    baseGrpX(baseGrpX) { }

ToysSceneSubInfo::InfoCollection ToysSceneSubInfo::getSceneList() {
  InfoCollection result;
  
/*  result.push_back(Info(1024, 1029));
  result.push_back(Info(1034, 1037));
  result.push_back(Info(1041, 1046));
  result.push_back(Info(1051, 1054));
  result.push_back(Info(1059, 1062));
  result.push_back(Info(1066, 1067));
  result.push_back(Info(1070, 1073));
  result.push_back(Info(1078, 1081));
  result.push_back(Info(1086, 1089));
  result.push_back(Info(1094, 1097));
  result.push_back(Info(1101, 1106));
  result.push_back(Info(1111, 1116));
  result.push_back(Info(1121, 1124));
  result.push_back(Info(1129, 1134));
  result.push_back(Info(1139, 1144));
  result.push_back(Info(1149, 1154));
  result.push_back(Info(1160, 1165));
  result.push_back(Info(1170, 1173));
  result.push_back(Info(1177, 1182));
  result.push_back(Info(1188, 1191));
  result.push_back(Info(1195, 1198));
  result.push_back(Info(1203, 1206));
  result.push_back(Info(1211, 1214));
  result.push_back(Info(1218, 1221));
  result.push_back(Info(1225, 1228));
  result.push_back(Info(1233, 1236));
  result.push_back(Info(1240, 1243));
  result.push_back(Info(1247, 1250));
  result.push_back(Info(1254, 1257));
  result.push_back(Info(1261, 1264));
  result.push_back(Info(1269, 1272));
  result.push_back(Info(1276, 1279));
  result.push_back(Info(1283, 1284));
  result.push_back(Info(1287, 1288));
  result.push_back(Info(1291, 1294));
  result.push_back(Info(1298, 1301));
  result.push_back(Info(1305, 1306));
  result.push_back(Info(1310, 1313));
  result.push_back(Info(1317, 1320));
  result.push_back(Info(1324, 1325));
  result.push_back(Info(1328, 1329));
  result.push_back(Info(1332, 1335));
  result.push_back(Info(1339, 1342));
  result.push_back(Info(1346, 1347));
  result.push_back(Info(1351, 1354));
  result.push_back(Info(1358, 1361));
  result.push_back(Info(1365, 1366));
  result.push_back(Info(1369, 1370));
  result.push_back(Info(1373, 1376));
  result.push_back(Info(1380, 1383));
  result.push_back(Info(1387, 1390));
  result.push_back(Info(1394, 1395));
  result.push_back(Info(1399, 1402));
  result.push_back(Info(1406, 1409));
  result.push_back(Info(1413, 1414));
  result.push_back(Info(1417, 1418));
  result.push_back(Info(1421, 1424));
  result.push_back(Info(1428, 1429));
  result.push_back(Info(1433, 1436));
  result.push_back(Info(1440, 1443));
  result.push_back(Info(1447, 1448));
  result.push_back(Info(1451, 1452));
  result.push_back(Info(1455, 1458));
  result.push_back(Info(1463, 1466));*/
  
  result.push_back(Info(1024, 1029, 1, 0x19, 2, 0)); // 0
  result.push_back(Info(1034, 1037, 1, 0x1A, 1, 0)); // 1
  result.push_back(Info(1041, 1046, 1, 0x19, 2, 0)); // 2
  result.push_back(Info(1051, 1054, 1, 0x18, 3, 0)); // 3
  result.push_back(Info(1059, 1062, 1, 0x19, 2, 0)); // 4
  result.push_back(Info(1066, 1067, 0, 0x1A, 1, 0)); // 5
  result.push_back(Info(1070, 1073, 1, 0x1A, 1, 0)); // 6
  result.push_back(Info(1078, 1081, 1, 0x18, 3, 0)); // 7
  result.push_back(Info(1086, 1089, 1, 0x19, 2, 0)); // 8
  result.push_back(Info(1094, 1097, 0, 0x19, 2, 1016)); // 9
  result.push_back(Info(1101, 1106, 1, 0x1A, 1, 0)); // 10
  result.push_back(Info(1111, 1116, 1, 0x19, 2, 0)); // 11
  result.push_back(Info(1121, 1124, 1, 0x19, 2, 0)); // 12
  result.push_back(Info(1129, 1134, 1, 0x19, 2, 0)); // 13
  result.push_back(Info(1139, 1144, 1, 0x19, 2, 0)); // 14
  result.push_back(Info(1149, 1154, 1, 0x19, 2, 0)); // 15
  result.push_back(Info(1160, 1165, 1, 0x1A, 1, 0)); // 16
  result.push_back(Info(1170, 1173, 1, 0x19, 2, 0)); // 17
  result.push_back(Info(1177, 1182, 1, 0x1A, 1, 0)); // 18
  result.push_back(Info(1188, 1191, 1, 0x1A, 1, 0)); // 19
  result.push_back(Info(1195, 1198, 1, 0x18, 3, 0)); // 20
  result.push_back(Info(1203, 1206, 1, 0x18, 3, 0)); // 21
  result.push_back(Info(1211, 1214, 1, 0x18, 3, 0)); // 22
  result.push_back(Info(1218, 1221, 1, 0x1A, 1, 0)); // 23
  result.push_back(Info(1225, 1228, 1, 0x1A, 1, 0)); // 24
  result.push_back(Info(1233, 1236, 1, 0x1A, 1, 0)); // 25
  result.push_back(Info(1240, 1243, 1, 0x1A, 1, 0)); // 26
  result.push_back(Info(1247, 1250, 0, 0x1A, 1, 0)); // 27
  result.push_back(Info(1254, 1257, 1, 0x1A, 1, 0)); // 28
  result.push_back(Info(1261, 1264, 1, 0x19, 2, 0)); // 29
  result.push_back(Info(1269, 1272, 1, 0x19, 2, 0)); // 30
  result.push_back(Info(1276, 1279, 1, 0x1A, 1, 0)); // 31
  result.push_back(Info(1283, 1284, 0, 0x19, 2, 0)); // 32
  result.push_back(Info(1287, 1288, 1, 0x19, 2, 0)); // 33
  result.push_back(Info(1291, 1294, 0, 0x1A, 1, 0)); // 34
  result.push_back(Info(1298, 1301, 0, 0x1A, 1, 0)); // 35
  result.push_back(Info(1305, 1306, 0, 0x1A, 1, 0)); // 36
  result.push_back(Info(1310, 1313, 1, 0x19, 2, 0)); // 37
  result.push_back(Info(1317, 1320, 1, 0x1A, 1, 0)); // 38
  result.push_back(Info(1324, 1325, 0, 0x19, 2, 0)); // 39
  result.push_back(Info(1328, 1329, 1, 0x19, 2, 0)); // 40
  result.push_back(Info(1332, 1335, 0, 0x1A, 1, 0)); // 41
  result.push_back(Info(1339, 1342, 1, 0x1A, 1, 0)); // 42
  result.push_back(Info(1346, 1347, 0, 0x1A, 1, 0)); // 43
  result.push_back(Info(1351, 1354, 1, 0x19, 2, 0)); // 44
  result.push_back(Info(1358, 1361, 1, 0x1A, 1, 0)); // 45
  result.push_back(Info(1365, 1366, 0, 0x19, 2, 0)); // 46
  result.push_back(Info(1369, 1370, 1, 0x19, 2, 0)); // 47
  result.push_back(Info(1373, 1376, 0, 0x1A, 1, 0)); // 48
  result.push_back(Info(1380, 1383, 0, 0x1A, 1, 0)); // 49
  result.push_back(Info(1387, 1390, 0, 0x1A, 1, 0)); // 50
  result.push_back(Info(1394, 1395, 0, 0x1A, 1, 0)); // 51
  result.push_back(Info(1399, 1402, 1, 0x19, 2, 0)); // 52
  result.push_back(Info(1406, 1409, 1, 0x1A, 1, 0)); // 53
  result.push_back(Info(1413, 1414, 0, 0x19, 2, 0)); // 54
  result.push_back(Info(1417, 1418, 1, 0x19, 2, 0)); // 55
  result.push_back(Info(1421, 1424, 1, 0x1A, 1, 0)); // 56
  result.push_back(Info(1428, 1429, 1, 0x1A, 1, 0)); // 57
  result.push_back(Info(1433, 1436, 1, 0x19, 2, 0)); // 58
  result.push_back(Info(1440, 1443, 1, 0x1A, 1, 0)); // 59
  result.push_back(Info(1447, 1448, 0, 0x19, 2, 0)); // 60
  result.push_back(Info(1451, 1452, 1, 0x19, 2, 0)); // 61
  result.push_back(Info(1455, 1458, 0, 0x19, 2, 0)); // 62
  result.push_back(Info(1463, 1466, 0, 0x1A, 1, 0)); // 63
  
  return result;
}


}
