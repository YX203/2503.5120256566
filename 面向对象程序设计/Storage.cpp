#include "Storage.h"
#include "Library.h"
#include "Book.h"
#include "Magazine.h"
#include "EBook.h"
#include "Student.h"
#include "Teacher.h"
#include "BorrowRecord.h"
#include "TimeUtil.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

namespace {

const char* RES_FILE = "resources.txt";   // 馆藏资源//54
const char* RDR_FILE = "readers.txt";     // 借阅人
const char* REC_FILE = "records.txt";     // 借阅记录
const char* RPT_FILE = "report.txt";      // 可读报表

// 把 "a|b|c" 拆成 {"a","b","c"}
vector<string> split(const string& line) {
    vector<string> f;
    string s;
    istringstream iss(line);
    while (getline(iss, s, '|')) f.push_back(s);
    return f;
}

// 按下标取字段，越界就返回空串（防止文件缺少字段时崩溃）
string fld(const vector<string>& f, size_t i) {
    return i < f.size() ? f[i] : string();
}
int       fldInt(const vector<string>& f, size_t i) { return atoi(fld(f, i).c_str()); }
double    fldDouble(const vector<string>& f, size_t i) { return atof(fld(f, i).c_str()); }
time_t    fldTime(const vector<string>& f, size_t i) {
    return static_cast<time_t>(atoll(fld(f, i).c_str()));
}

}   // namespace

// ============================================================
// 保存：ofstream 写文件
// ============================================================
bool Storage::saveAll(const Library& lib) {
    // 1) 馆藏资源：每行由对象自己的 saveTo() 生成（虚函数，各派生类字段不同）
    ofstream outRes(RES_FILE);
    if (!outRes) {
        cout << "保存失败：无法创建 " << RES_FILE << "。" << endl;
        return false;
    }
    for (Resource* r : lib.getResources()) r->saveTo(outRes);
    outRes.close();

    // 2) 借阅人
    ofstream outRdr(RDR_FILE);
    if (!outRdr) {
        cout << "保存失败：无法创建 " << RDR_FILE << "。" << endl;
        return false;
    }
    for (Reader* r : lib.getReaders()) r->saveTo(outRdr);
    outRdr.close();

    // 3) 借阅记录：记录本身不知道"是谁借的"，所以行首补上借阅人编号
    ofstream outRec(REC_FILE);
    if (!outRec) {
        cout << "保存失败：无法创建 " << REC_FILE << "。" << endl;
        return false;
    }
    for (Reader* r : lib.getReaders()) {
        for (const BorrowRecord& b : r->getRecords()) {
            outRec << r->getId() << '|' << b.getBarcode() << '|' << b.getTitle()
                << '|' << b.getTypeName()
                << '|' << static_cast<long long>(b.getBorrowTime())
                << '|' << static_cast<long long>(b.getDueTime())
                << '|' << static_cast<long long>(b.getReturnTime())
                << '|' << (b.isReturned() ? 1 : 0)
                << '|' << b.getFineRate() << '|' << b.getFine() << '\n';
        }
    }
    outRec.close();

    cout << "保存完成：" << RES_FILE << " " << lib.getResources().size() << " 行、"
        << RDR_FILE << " " << lib.getReaders().size() << " 行。" << endl;
    return true;
}

// ============================================================
// 读取：ifstream 读文件，按行首的类型标记 new 出对应的派生类对象
// ============================================================
bool Storage::loadAll(Library& lib) {
    ifstream inRes(RES_FILE);
    if (!inRes) {
        cout << "读取失败：找不到 " << RES_FILE << "（首次运行属正常）。" << endl;
        return false;
    }
    lib.clear();   // 先清空旧数据，避免重复加载

    string line;

    // 1) 馆藏资源
    while (getline(inRes, line)) {
        if (line.empty()) continue;
        vector<string> f = split(line);
        string type = fld(f, 0);
        Resource* r = nullptr;
        if (type == "普通图书")
            r = new Book(fld(f, 1), fld(f, 7), fld(f, 2), fld(f, 8), fld(f, 3),
                fldDouble(f, 4), fldInt(f, 9), fldInt(f, 6));
        else if (type == "杂志")
            r = new Magazine(fld(f, 1), fld(f, 2), fld(f, 3), fldDouble(f, 4),
                fld(f, 7), fld(f, 8), fldInt(f, 6));
        else if (type == "电子资源")
            r = new EBook(fld(f, 1), fld(f, 2), fld(f, 3), fldDouble(f, 4),
                fldDouble(f, 7), fld(f, 8), fldInt(f, 6));
        if (r == nullptr) continue;

        r->setStock(fldInt(f, 5));   // 构造时可借数 = 总数，这里改回真正的可借数
        lib.addResource(r);
    }
    inRes.close();

    // 2) 借阅人
    ifstream inRdr(RDR_FILE);
    while (getline(inRdr, line)) {
        if (line.empty()) continue;
        vector<string> f = split(line);
        string type = fld(f, 0);
        Reader* rd = nullptr;
        if (type == "学生")
            rd = new Student(fld(f, 1), fld(f, 2), fld(f, 3), fldInt(f, 4),
                fld(f, 5), fldInt(f, 6));
        else if (type == "教师")
            rd = new Teacher(fld(f, 1), fld(f, 2), fld(f, 3), fldInt(f, 4),
                fld(f, 5), fld(f, 6));
        if (rd == nullptr) continue;
        lib.addReader(rd);
    }
    inRdr.close();

    // 3) 借阅记录：先按编号找到人，再给他补一条记录
    ifstream inRec(REC_FILE);
    while (getline(inRec, line)) {
        if (line.empty()) continue;
        vector<string> f = split(line);
        Reader* rd = lib.findReader(fld(f, 0));
        if (rd == nullptr) continue;
        rd->addRecord(BorrowRecord(fld(f, 1), fld(f, 2), fld(f, 3),
            fldTime(f, 4), fldTime(f, 5), fldTime(f, 6),
            fldInt(f, 7) != 0, fldDouble(f, 8), fldDouble(f, 9)));
    }
    inRec.close();

    cout << "读取完成：资源 " << lib.getResources().size() << " 项、借阅人 "
        << lib.getReaders().size() << " 人。" << endl;
    return true;
}

// ============================================================
// 导出一份可以用记事本直接看的报表
// ============================================================
bool Storage::exportReport(const Library& lib) {
    ofstream out(RPT_FILE);
    if (!out) {
        cout << "导出失败：无法创建 " << RPT_FILE << "。" << endl;
        return false;
    }
    out << "============ 图书馆借阅管理系统 数据报表 ============" << endl;
    out << "生成日期：" << TimeUtil::toString(TimeUtil::now()) << endl;

    out << "\n一、馆藏资源（" << lib.getResources().size() << " 项）" << endl;
    for (Resource* r : lib.getResources()) {
        out << "  " << *r << endl;   // 用重载的 operator<< 输出
    }

    out << "\n二、借阅人（" << lib.getReaders().size() << " 人）" << endl;
    for (Reader* r : lib.getReaders()) {
        out << "  " << *r << endl;
        for (const BorrowRecord& b : r->getRecords()) {
            out << "      * " << b << endl;   // 见下面重载的 <<
        }
    }
    out.close();

    cout << "报表已导出到 " << RPT_FILE << "（可用记事本打开）。" << endl;
    return true;
}

// ============================================================
// 把数据文件内容读回屏幕（验证存盘结果）
// ============================================================
void Storage::showDataFiles() {
    const char* files[3] = { RES_FILE, RDR_FILE, REC_FILE };
    for (int k = 0; k < 3; ++k) {
        ifstream in(files[k]);
        cout << "\n===== " << files[k] << " =====" << endl;
        if (!in) {
            cout << "  （文件不存在）" << endl;
            continue;
        }
        string line;
        while (getline(in, line)) cout << "  " << line << endl;
        in.close();
    }
}
