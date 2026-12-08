#pragma once
#ifndef BORROWRECORD_H
#define BORROWRECORD_H

#include <string>
#include <iostream>
#include <ctime>

// ============================================================
// BorrowRecord：一条借阅记录
//
//   实验二（组合）：它是 Reader 的成员变量，一个借阅人"包含"
//                   若干条借阅记录，是整体—部分（has-a）关系。
//
//   它的职责：记住借出日期、应还日期、归还日期，
//            并据此算出逾期天数和罚金。
// ============================================================
class BorrowRecord {
private:
    std::string barcode;     // 资源条码
    std::string title;       // 资源名称（存一份，查询时不用再去查资源）
    std::string typeName;    // 资源类型
    time_t      borrowTime;  // 借出日期
    time_t      dueTime;     // 应还日期
    time_t      returnTime;  // 实际归还日期
    bool        returned;    // 是否已归还
    double      fineRate;    // 该资源的日罚金（借出时从资源那里取）
    double      fine;        // 实际罚金

public:
    BorrowRecord();
    // 借书时用：借出日期取"现在"，应还日期 = 现在 + 借期
    BorrowRecord(const std::string& bc, const std::string& t,
                 const std::string& type, int lendDays, double rate);
    // 从文件读回时用：所有字段直接由文件里的数据还原
    BorrowRecord(const std::string& bc, const std::string& t, const std::string& type,
                 time_t bt, time_t dt, time_t rt, bool ret,
                 double rate, double fineValue);

    bool   isOverdue() const;      // 是否已经逾期
    int    overdueDays() const;    // 逾期天数（未逾期返回 0）
    double computeFine() const;    // 按日罚金算应缴罚金
    double doReturn();             // 办理归还：登记日期、结算罚金

    std::string getBarcode() const;
    std::string getTitle() const;
    std::string getTypeName() const;
    bool        isReturned() const;
    double      getFine() const;
    double      getFineRate() const;
    time_t      getBorrowTime() const;
    time_t      getDueTime() const;
    time_t      getReturnTime() const;

    void print(std::ostream& os) const;
    void show() const;

    friend std::ostream& operator<<(std::ostream& os, const BorrowRecord& b);
};

#endif
