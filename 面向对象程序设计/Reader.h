#pragma once
#ifndef READER_H
#define READER_H

#include <string>
#include <iostream>
#include <vector>
#include "BorrowRecord.h"

class Resource;

// ============================================================
// Reader：借阅人基类（抽象类）
//
//   实验三：被 Student（学生）、Teacher（教师）公有继承。
//   实验四：有纯虚函数 getReaderType，所以是抽象类；
//           Library 用 Reader* 统一管理不同身份的借阅人。
//   实验二：records 是 BorrowRecord 的集合 —— 组合关系；
//           borrowResource(Resource&) 参数是另一个类的对象引用 —— 依赖关系。
//   实验五：records 用 std::vector 存放对象，容量按需增长，
//           不用再写 records[50] 这种定长数组。
// ============================================================
class Reader {
protected:
    std::string id;           // 学号 / 工号
    std::string name;         // 姓名
    std::string department;   // 院系
    int         maxBorrow;    // 最大可借数量
    std::vector<BorrowRecord> records;   // 借阅记录（vector 里放对象）

public:
    Reader();
    Reader(const std::string& rid, const std::string& rname,
           const std::string& dept, int max);

    virtual ~Reader() {}

    // 纯虚函数：不同身份的借阅人，类型名不同
    virtual std::string getReaderType() const = 0;

    virtual void print(std::ostream& os) const;
    virtual void saveTo(std::ostream& os) const;   // 存盘：写一行

    // ---------- 借还业务 ----------
    bool borrowResource(Resource& res);   // 借：参数是资源对象的引用
    bool returnResource(Resource& res);   // 还：结算逾期罚金

    // ---------- 记录 ----------
    const std::vector<BorrowRecord>& getRecords() const { return records; }
    void addRecord(const BorrowRecord& rec) { records.push_back(rec); }  // 读文件时补记录
    void showRecords() const;

    // ---------- 统计 ----------
    int    getBorrowedCount() const;   // 当前未归还的册数
    int    getOverdueCount() const;    // 当前逾期的册数
    double getUnpaidFine() const;      // 未还部分产生的罚金

    void show() const;

    // ---------- 读取 / 修改 ----------
    std::string getId() const { return id; }
    std::string getName() const { return name; }
    std::string getDepartment() const { return department; }
    int         getMaxBorrow() const { return maxBorrow; }

    void setName(const std::string& rname) { name = rname; }
    void setDepartment(const std::string& dept) { department = dept; }
    void setMaxBorrow(int max) { maxBorrow = max; }

    friend std::ostream& operator<<(std::ostream& os, const Reader& r);
};

#endif
