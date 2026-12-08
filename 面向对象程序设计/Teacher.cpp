#include "Teacher.h"

using namespace std;

Teacher::Teacher()
    : Reader("T0001", "李老师", "计算机学院", 10),
      title("讲师"), college("计算机学院") {
}

Teacher::Teacher(const string& tid, const string& tname,
                 const string& dept, int max,
                 const string& titleName, const string& collegeName)
    : Reader(tid, tname, dept, max), title(titleName), college(collegeName) {
}

string Teacher::getReaderType() const { return "教师"; }

void Teacher::print(ostream& os) const {
    Reader::print(os);
    os << " | 职称：" << title << " | 所属学院：" << college;
}

void Teacher::saveTo(ostream& os) const {
    Reader::saveTo(os);
    os << '|' << title << '|' << college << '\n';
}
