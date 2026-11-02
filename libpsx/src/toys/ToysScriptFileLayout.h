#pragma once


#include "util/TStream.h"
#include "util/TThingyTable.h"
#include <string>
#include <vector>
#include <map>

namespace Psx {


class ToysScriptFileLayout {
public:
  ToysScriptFileLayout();
  
  struct Division {
    enum Type {
      type_book,
      type_chapter,
      type_page,
      type_comment,
      type_setSize,
      type_placeholder,
      type_setFailOnOverflowOn,
      type_setFailOnOverflowOff
    };
    
    Type type;
    int position;
    int w;
    int h;
    std::string name;
  };
  
  typedef std::vector<Division> DivisionList;
  
  struct ScriptFile {
    std::string name;
    DivisionList divisions;
  };
  
  typedef std::map<int, ScriptFile> ScriptFileMap;
  
  ScriptFileMap scripts;
protected:
  static int currentScript;
  static void setCurrentScript(int index);
  
  const static int stdBoxW = 16 * 12;
  const static int stdBoxH = 3;
  // resized for translation
//  const static int stdNpcNameBoxW = 8 * 12;
  const static int stdNpcNameBoxW = 10 * 12;
  const static int stdNpcNameBoxH = 1;
  const static int stdWorkBoxW = 16 * 12;
  const static int stdWorkBoxH = 6;
  
  void addAndSetScriptFile(int index, std::string name);
  void addAndSetScriptFile_noBook(int index, std::string name);
  void addSetSize(int pos, int w, int h);
  void addStdSetSize(int pos);
  void addResetSize(int pos);
  void addSetFailOnOverflow(int pos, bool on);
  void addBook(int pos, std::string name);
  void addChapter(int pos, std::string name);
  void addSizedChapter(int pos, std::string name, int w, int h);
  void addStdSizedChapter(int pos, std::string name);
  void addNpcNameSizedChapter(int pos, std::string name);
  void addPage(int pos, std::string name);
  void addSizedPage(int pos, std::string name, int w, int h);
  void addStdSizedPage(int pos, std::string name);
  void addWorkSizedPage(int pos, std::string name);
  void addNpcNameSizedPage(int pos, std::string name);
  void addComment(int pos, std::string name);
  void addPlaceholder(int pos, std::string comment);
};


}
