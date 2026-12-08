#pragma once
#ifndef TEACHER_H
#define TEACHER_H

#include "Reader.h"

// ============================================================
// Teacher：教师借阅人（公有继承 Reader）
//   教师特有属性：职称、所属学院；默认最多借 10 本。
// ============================================================
class Teacher : public Reader {
private:
    std::string title;    // 职称
    std::string college;  // 所属学院

public:
    Teacher();
    Teacher(const std::string& tid, const std::string& tname,
            const std::string& dept, int max = 10,
            const std::string& titleName = "讲师",
            const std::string& collegeName = "未填写");

    std::string getReaderType() const override;
    void        print(std::ostream& os) const override;
    void        saveTo(std::ostream& os) const override;

    void        setTitle(const std::string& t) { title = t; }
    void        setCollege(const std::string& c) { college = c; }
    std::string getTitle() const { return title; }
    std::string getCollege() const { return college; }
};

#endif
