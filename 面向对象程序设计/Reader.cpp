#include "Reader.h"
#include "Resource.h"
#include "TimeUtil.h"

using namespace std;

Reader::Reader()
    : id("00000000"), name("无名"), department("未填写"), maxBorrow(5) {
}

Reader::Reader(const string& rid, const string& rname,
               const string& dept, int max)
    : id(rid), name(rname), department(dept), maxBorrow(max) {
}

void Reader::print(ostream& os) const {
    os << "[" << getReaderType() << "] "
        << "编号：" << id
        << " | 姓名：" << name
        << " | 院系：" << department
        << " | 已借/上限：" << getBorrowedCount() << "/" << maxBorrow
        << " | 逾期：" << getOverdueCount() << "册";
    double fine = getUnpaidFine();
    if (fine > 0.0) os << " | 待缴罚金：" << fine << "元";
}

void Reader::show() const {
    print(cout);
    cout << endl;
}

// 存盘：基类字段写一行（派生类补上自己的字段后换行）
void Reader::saveTo(ostream& os) const {
    os << getReaderType() << '|' << id << '|' << name << '|' << department
        << '|' << maxBorrow;
}

// 借阅：同时改变"借阅人"和"资源"双方的状态（依赖关系的体现）
bool Reader::borrowResource(Resource& res) {
    if (!res.getAvailable()) {
        cout << "借阅失败：《" << res.getTitle() << "》暂无可借副本。" << endl;
        return false;
    }
    if (getBorrowedCount() >= maxBorrow) {
        cout << "借阅失败：" << name << " 已达最大借阅数量（" << maxBorrow << " 本）。" << endl;
        return false;
    }

    res.borrowOne();   // 资源可借数 -1（电子资源重写了这个虚函数，所以不扣）
    records.push_back(BorrowRecord(res.getBarcode(), res.getTitle(),
                                  res.getTypeName(), res.getLendDays(),
                                  res.getFinePerDay()));

    const BorrowRecord& rec = records.back();
    cout << "借阅成功：" << name << " 借到《" << res.getTitle() << "》"
        << "（" << res.getTypeName() << "），借期 " << res.getLendDays()
        << " 天，应还日期：" << TimeUtil::toString(rec.getDueTime()) << endl;
    return true;
}

// 归还：找到这条未还记录，登记归还日期并结算罚金
bool Reader::returnResource(Resource& res) {
    for (size_t i = 0; i < records.size(); ++i) {
        if (!records[i].isReturned() && records[i].getBarcode() == res.getBarcode()) {
            int    days = records[i].overdueDays();
            double fine = records[i].doReturn();   // 结算罚金
            res.returnOne();                        // 资源可借数 +1

            cout << "归还成功：" << name << " 归还了《" << res.getTitle() << "》。" << endl;
            if (fine > 0.0)
                cout << "  已逾期 " << days << " 天，应缴罚金 " << fine << " 元。" << endl;
            else
                cout << "  未逾期，无需缴纳罚金。" << endl;
            return true;
        }
    }
    cout << "归还失败：" << name << " 没有《" << res.getTitle() << "》的未还记录。" << endl;
    return false;
}

int Reader::getBorrowedCount() const {
    int n = 0;
    for (const BorrowRecord& r : records) {   // 范围 for：遍历 vector 最简洁的写法
        if (!r.isReturned()) ++n;
    }
    return n;
}

int Reader::getOverdueCount() const {
    int n = 0;
    for (const BorrowRecord& r : records) {
        if (!r.isReturned() && r.isOverdue()) ++n;
    }
    return n;
}

double Reader::getUnpaidFine() const {
    double sum = 0.0;
    for (const BorrowRecord& r : records) {
        if (!r.isReturned()) sum += r.computeFine();
    }
    return sum;
}

void Reader::showRecords() const {
    cout << "-- " << name << "（" << id << "）的借阅记录，共 "
        << records.size() << " 条 --" << endl;
    if (records.empty()) {
        cout << "  （暂无记录）" << endl;
        return;
    }
    for (size_t i = 0; i < records.size(); ++i) {
        cout << "  " << (i + 1) << ". ";
        records[i].show();
    }
}

ostream& operator<<(ostream& os, const Reader& r) {
    r.print(os);
    return os;
}
