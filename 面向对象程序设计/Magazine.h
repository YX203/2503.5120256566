#pragma once
#ifndef MAGAZINE_H
#define MAGAZINE_H

#include "Resource.h"

// ============================================================
// Magazine：杂志（公有继承 Resource）
//   新增两个属性：期号、主编。
// ============================================================
class Magazine : public Resource {
private:
    std::string issue;   // 期号
    std::string editor;  // 主编

public:
    Magazine();
    Magazine(const std::string& bc, const std::string& t, const std::string& p,
             double pr, const std::string& iss, const std::string& ed,
             int count = 1);

    std::string getTypeName() const override;
    int         getLendDays() const override;
    double      getFinePerDay() const override;
    void        print(std::ostream& os) const override;
    void        saveTo(std::ostream& os) const override;

    void        setIssue(const std::string& iss) { issue = iss; }
    void        setEditor(const std::string& ed) { editor = ed; }
    std::string getIssue() const { return issue; }
    std::string getEditor() const { return editor; }
};

#endif
