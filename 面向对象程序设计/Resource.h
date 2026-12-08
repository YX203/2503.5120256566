#pragma once
#ifndef RESOURCE_H
#define RESOURCE_H

#include <string>
#include <iostream>

// ============================================================
// Resource：图书资源基类（抽象类）
//
//   实验三（继承）：Book / Magazine / EBook 都公有继承它。
//   实验四（多态）：里面有纯虚函数，所以 Resource 是抽象类，
//                   不能直接创建对象，只能用基类指针 new 派生类，
//                   再通过基类指针调用虚函数 —— 这就是多态。
// ============================================================
class Resource {
protected:
    std::string barcode;     // 条码号（资源的唯一标识）
    std::string title;       // 名称
    std::string publisher;   // 出版社
    double      price;       // 价格（元）
    int         stock;       // 当前可借数量
    int         totalCount;  // 馆藏总数量

public:
    Resource();
    Resource(const std::string& bc, const std::string& t,
             const std::string& p, double pr, int count);

    // 虚析构：delete 基类指针时，派生类的析构函数也会被调用
    virtual ~Resource() {}

    // ---------- 纯虚函数：派生类必须实现（Resource 因此是抽象类） ----------
    virtual std::string getTypeName() const = 0;     // 资源类型名称
    virtual int         getLendDays() const = 0;     // 借期（天）
    virtual double      getFinePerDay() const = 0;   // 每逾期一天的罚金

    // ---------- 虚函数：有默认实现，派生类可以重写 ----------
    virtual void        print(std::ostream& os) const;   // 输出到指定流
    virtual void        saveTo(std::ostream& os) const;  // 存盘：把自己写进文件流
    virtual bool        borrowOne();                     // 借出一本：可借数 -1
    virtual bool        returnOne();                     // 归还一本：可借数 +1
    virtual std::string getStockDesc() const;            // 可借数量的显示文字

    void show() const;   // 输出到屏幕（内部调用 print）

    // ---------- 读取 ----------
    std::string getBarcode() const;
    std::string getTitle() const;
    std::string getPublisher() const;
    double      getPrice() const;
    int         getStock() const;
    int         getTotalCount() const;
    bool        getAvailable() const;   // 还有没有可借的副本

    // ---------- 修改 ----------
    void setTitle(const std::string& t);
    void setPublisher(const std::string& p);
    void setPrice(double pr);
    void setStock(int n);      // 从文件读回时用：还原可借数量

    // ---------- 数量增减 ----------
    void addStock(int n);      // 增加 n 本（可借数与总数一起加）
    void reduceStock(int n);   // 减少 n 本（可借数与总数一起减）

    // ---------- 操作符重载（实验四）：cout << *res 就能输出资源信息 ----------
    friend std::ostream& operator<<(std::ostream& os, const Resource& r);
};

#endif
