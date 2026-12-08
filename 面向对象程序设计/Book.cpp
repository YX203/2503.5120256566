#include "Book.h"

using namespace std;

// 默认构造函数：初始化列表里先调用基类构造函数，再初始化本类新增成员
Book::Book()
    : Resource("B001", "活着", "人民文学出版社", 39.0, 1),
      isbn("9787020040101"), author("余华"), pages(191) {
}

Book::Book(const string& bc, const string& ib, const string& t,
           const string& a, const string& p, double pr, int pg, int count)
    : Resource(bc, t, p, pr, count), isbn(ib), author(a), pages(pg) {
}

string Book::getTypeName() const { return "普通图书"; }
int    Book::getLendDays() const { return 30; }      // 图书借期 30 天
double Book::getFinePerDay() const { return 0.2; }   // 逾期每天 0.2 元

void Book::print(ostream& os) const {
    Resource::print(os);   // 先输出基类通用信息（复用）
    os << " | ISBN：" << isbn
        << " | 作者：" << author
        << " | 页数：" << pages;
}

// 存盘：基类字段 + 图书特有字段，最后换行
void Book::saveTo(ostream& os) const {
    Resource::saveTo(os);
    os << '|' << isbn << '|' << author << '|' << pages << '\n';
}
