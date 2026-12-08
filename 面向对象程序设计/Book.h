#pragma once
#ifndef BOOK_H
#define BOOK_H

#include "Resource.h"

// ============================================================
// Book：普通图书（公有继承 Resource）
//   在基类基础上新增三个属性：ISBN、作者、页数，
//   并给出"图书"这一类资源的借期和罚金标准。
// ============================================================
class Book : public Resource {
private:
    std::string isbn;    // ISBN 号
    std::string author;  // 作者
    int         pages;   // 页数

public:
    Book();
    Book(const std::string& bc, const std::string& ib, const std::string& t,
         const std::string& a, const std::string& p, double pr,
         int pg, int count = 1);

    // 重写（override）基类的纯虚函数与虚函数
    std::string getTypeName() const override;
    int         getLendDays() const override;
    double      getFinePerDay() const override;
    void        print(std::ostream& os) const override;
    void        saveTo(std::ostream& os) const override;

    // 图书特有属性的设置与获取（实现很短，直接写在类里）
    void        setAuthor(const std::string& a) { author = a; }
    void        setPages(int pg) { pages = pg; }
    void        setIsbn(const std::string& ib) { isbn = ib; }
    std::string getAuthor() const { return author; }
    int         getPages() const { return pages; }
    std::string getIsbn() const { return isbn; }
};

#endif
