#include "EBook.h"

using namespace std;

EBook::EBook()
    : Resource("E001", "C++ Primer 电子版", "人民邮电出版社", 50.0, 1),
      fileSize(15.5), downloadLink("http://example.com/cpp_primer.pdf") {
}

EBook::EBook(const string& bc, const string& t, const string& p,
             double pr, double size, const string& link, int count)
    : Resource(bc, t, p, pr, count), fileSize(size), downloadLink(link) {
}

string EBook::getTypeName() const { return "电子资源"; }
int    EBook::getLendDays() const { return 3; }      // 电子资源授权 3 天
double EBook::getFinePerDay() const { return 1.0; }  // 逾期每天 1.0 元

void EBook::print(ostream& os) const {
    Resource::print(os);
    os << " | 大小：" << fileSize << "MB"
        << " | 下载链接：" << downloadLink;
}

// 电子资源可以多人同时借阅，所以不扣减、也不增加副本数量
bool EBook::borrowOne() { return true; }
bool EBook::returnOne() { return true; }

// 可借数量不按副本显示
string EBook::getStockDesc() const {
    return "不限份数";
}

void EBook::saveTo(ostream& os) const {
    Resource::saveTo(os);
    os << '|' << fileSize << '|' << downloadLink << '\n';
}
