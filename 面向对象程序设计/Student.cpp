#include "Student.h"

using namespace std;

Student::Student()
    : Reader("20230001", "张三", "计算机学院", 5),
      major("计算机科学与技术"), grade(2) {
}

Student::Student(const string& sid, const string& sname,
                 const string& dept, int max,
                 const string& majorName, int gradeNo)
    : Reader(sid, sname, dept, max), major(majorName), grade(gradeNo) {
}

string Student::getReaderType() const { return "学生"; }

void Student::print(ostream& os) const {
    Reader::print(os);   // 先输出基类通用信息
    os << " | 专业：" << major << " | 年级：" << grade << " 年级";
}

void Student::saveTo(ostream& os) const {
    Reader::saveTo(os);
    os << '|' << major << '|' << grade << '\n';
}
