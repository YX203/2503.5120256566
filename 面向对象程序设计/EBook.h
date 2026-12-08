#pragma once
#ifndef EBOOK_H
#define EBOOK_H

#include "Resource.h"

// ============================================================
// EBook：电子资源（公有继承 Resource）
//   新增两个属性：文件大小、下载链接。
//
//   实验四的重点就在这里：电子资源可以被多人同时借阅，不占馆藏副本，
//   所以重写基类的 borrowOne / returnOne / getStockDesc 三个虚函数，
//   同名函数在不同派生类里表现不同 —— 这就是多态。
// ============================================================
class EBook : public Resource {
private:
    double      fileSize;      // 文件大小（MB）
    std::string downloadLink;  // 下载链接

public:
    EBook();
    EBook(const std::string& bc, const std::string& t, const std::string& p,
          double pr, double size, const std::string& link, int count = 1);

    std::string getTypeName() const override;
    int         getLendDays() const override;
    double      getFinePerDay() const override;
    void        print(std::ostream& os) const override;
    void        saveTo(std::ostream& os) const override;

    // 重写虚函数：电子资源不限份数
    bool        borrowOne() override;
    bool        returnOne() override;
    std::string getStockDesc() const override;

    void        setFileSize(double size) { fileSize = size; }
    void        setDownloadLink(const std::string& link) { downloadLink = link; }
    double      getFileSize() const { return fileSize; }
    std::string getDownloadLink() const { return downloadLink; }
};

#endif
