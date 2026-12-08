#pragma once
#ifndef LIBRARY_H
#define LIBRARY_H

#include <string>
#include <vector>
#include "Resource.h"
#include "Reader.h"

// ============================================================
// Library：图书馆类（组合类）
//
//   实验二（组合）：一个图书馆"拥有"若干资源和若干借阅人，
//                   它们都是本类的成员，生命周期由图书馆决定。
//   实验四（多态）：两个 vector 里存的是基类指针 Resource* / Reader*，
//                   所以同一个容器里能装 Book / Magazine / EBook
//                   （以及 Student / Teacher），遍历时通过基类指针
//                   调用虚函数，各显各的样子。
//   实验五（vector）：用 std::vector 代替原来的定长数组，
//                   容量按需增长，增删用 push_back / erase。
//
//   析构函数统一 delete 掉堆上的对象（谁 new 谁 delete）。
// ============================================================
class Library {
private:
    std::string name;
    std::vector<Resource*> resources;   // 馆藏资源（基类指针，一个容器装三种派生类）
    std::vector<Reader*>   readers;     // 注册借阅人（基类指针，一个容器装两种派生类）

public:
    Library();
    Library(const std::string& libName);
    ~Library();   // 释放所有资源和借阅人

    // ---------------- 资源管理 ----------------
    void      addResource(Resource* res);                  // 添加（接管所有权）
    bool      removeResource(const std::string& barcode);  // 按条码删除
    Resource* findResource(const std::string& barcode);    // 按条码查找
    void      showAllResources() const;                    // 显示全部（多态输出）
    void      increaseStock(const std::string& barcode, int n);  // 增加数量
    void      decreaseStock(const std::string& barcode, int n);  // 减少数量

    // ---------------- 借阅人管理 ----------------
    void    addReader(Reader* r);
    bool    removeReader(const std::string& id);
    Reader* findReader(const std::string& id);
    void    showAllReaders() const;

    // ---------------- 借还业务 ----------------
    bool borrowResource(const std::string& readerId, const std::string& barcode);
    bool returnResource(const std::string& readerId, const std::string& barcode);

    // ---------------- 查询 ----------------
    void showOverdueList();   // 逾期汇总
    void showAllRecords();    // 全部借阅记录

    // ---------------- 给 Storage（文件存取）用 ----------------
    const std::vector<Resource*>& getResources() const { return resources; }
    const std::vector<Reader*>&   getReaders() const { return readers; }
    void          clear();   // 清空全部数据（delete 所有对象并清空 vector）
    std::string   getName() const { return name; }
};

#endif
