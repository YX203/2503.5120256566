#pragma once
#ifndef STUDENT_H
#define STUDENT_H

#include "Reader.h"

// ============================================================
// Student：学生借阅人（公有继承 Reader）
//   学生特有属性：专业、年级；默认最多借 5 本。
// ============================================================
class Student : public Reader {
private:
    std::string major;   // 专业
    int         grade;   // 年级

public:
    Student();
    Student(const std::string& sid, const std::string& sname,
            const std::string& dept, int max = 5,
            const std::string& majorName = "未填写", int gradeNo = 1);

    std::string getReaderType() const override;
    void        print(std::ostream& os) const override;
    void        saveTo(std::ostream& os) const override;

    void        setMajor(const std::string& m) { major = m; }
    void        setGrade(int g) { grade = g; }
    std::string getMajor() const { return major; }
    int         getGrade() const { return grade; }
};

#endif
