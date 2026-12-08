#pragma once
#ifndef STORAGE_H
#define STORAGE_H

// ============================================================
// Storage：文件的输入 / 输出模块（实验六）
//
//   cin / cout 处理键盘与屏幕，fstream 处理磁盘文件。
//   "对象的保存" = 把对象的成员变量值写进文件；
//   "对象的读取" = 按文件里的数据重新 new 出对象。
//
//   两个要点（也是实验六的思考题）：
//   1) 存盘用虚函数 saveTo()：基类写公共字段，派生类补自己的字段，
//      所以一个容器里混装 Book / Magazine / EBook 也能一次写完。
//   2) 读盘只能靠行首的"类型标记"来决定 new 哪一个派生类。
//
//   三个数据文件（都放在程序当前目录）每行一条记录，字段用 '|' 分隔：
//     resources.txt  类型|条码|名称|出版社|价格|可借数|总数|子类字段...
//     readers.txt    身份|编号|姓名|院系|最大借阅|子类字段...
//     records.txt    借阅人编号|条码|名称|类型|借出|应还|归还|是否已还|日罚金|罚金
// ============================================================

class Library;

namespace Storage {

    bool saveAll(const Library& lib);      // 保存全部数据到三个文件
    bool loadAll(Library& lib);            // 从三个文件读回全部数据
    bool exportReport(const Library& lib); // 导出可读报表 report.txt
    void showDataFiles();                  // 把数据文件内容打印到屏幕

}   // namespace Storage

#endif
