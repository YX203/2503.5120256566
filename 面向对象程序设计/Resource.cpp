#include "Resource.h"

using namespace std;

Resource::Resource()
    : barcode(""), title(""), publisher(""), price(0.0), stock(0), totalCount(0) {
}

Resource::Resource(const string& bc, const string& t,
                   const string& p, double pr, int count)
    : barcode(bc), title(t), publisher(p), price(pr),
      stock(count), totalCount(count) {
}

// 输出通用信息；派生类重写 print 时先调用它，再补自己的字段
void Resource::print(ostream& os) const {
    os << "[" << getTypeName() << "] "
        << "条码：" << barcode
        << " | 名称：" << title
        << " | 出版社：" << publisher
        << " | 价格：" << price << "元"
        << " | 可借：" << getStockDesc()
        << " | 借期：" << getLendDays() << "天"
        << " | 日罚金：" << getFinePerDay() << "元";
}

void Resource::show() const {
    print(cout);
    cout << endl;
}

// 存盘（实验六）：按 "类型|条码|名称|出版社|价格|可借数|总数" 写成一行，
// 行尾不换行，由派生类接着写自己的字段再换行 —— 一个容器混装三种资源也能一次存完。
void Resource::saveTo(ostream& os) const {
    os << getTypeName() << '|' << barcode << '|' << title << '|' << publisher
        << '|' << price << '|' << stock << '|' << totalCount;
}

bool Resource::borrowOne() {
    if (stock <= 0) return false;
    --stock;
    return true;
}

bool Resource::returnOne() {
    if (stock < totalCount) ++stock;
    return true;
}

string Resource::getStockDesc() const {
    return to_string(stock) + "/" + to_string(totalCount) + "本";
}

string Resource::getBarcode() const { return barcode; }
string Resource::getTitle() const { return title; }
string Resource::getPublisher() const { return publisher; }
double Resource::getPrice() const { return price; }
int    Resource::getStock() const { return stock; }
int    Resource::getTotalCount() const { return totalCount; }
bool   Resource::getAvailable() const { return stock > 0; }

void Resource::setTitle(const string& t) { title = t; }
void Resource::setPublisher(const string& p) { publisher = p; }
void Resource::setPrice(double pr) { price = pr; }

void Resource::setStock(int n) {
    stock = n;
    if (totalCount < n) totalCount = n;
}

void Resource::addStock(int n) {
    stock += n;
    totalCount += n;
}

void Resource::reduceStock(int n) {
    if (n > stock) n = stock;   // 最多减到 0，不会出现负数
    stock -= n;
    totalCount -= n;
}

// 重载 << ：内部调用虚函数 print，所以输出的是派生类的格式
ostream& operator<<(ostream& os, const Resource& r) {
    r.print(os);
    return os;
}
