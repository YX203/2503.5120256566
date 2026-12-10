// ============================================================
// 图书馆借阅管理系统 —— 主程序
//
// 题目：面向对象程序设计（C++）实验指导书 · 基础题目三
//       （项目答辩 / 设计报告2）
//
// 六个实验的知识点分别落在下面这些地方：
//   实验一 类与对象   —— Resource / Reader / Book ... 的封装、构造函数
//   实验二 组合与依赖 —— Library 里放资源和借阅人；Reader 里放 vector<BorrowRecord>；
//                        Reader::borrowResource(Resource&) 用对象引用做参数
//   实验三 继承与派生 —— Resource -> Book / Magazine / EBook
//                        Reader   -> Student / Teacher
//   实验四 多态与虚函数 —— 纯虚函数、抽象类、虚析构、基类指针容器、操作符重载
//   实验五 模板与 vector —— 用 std::vector 代替定长数组，放对象也放对象指针
//   实验六 输入输出流   —— Storage 用 ofstream / ifstream 存取数据文件
//
// 本文件只负责"菜单 + 键盘输入"，业务都在各个类里。
// ============================================================
#include "Book.h"
#include "Magazine.h"
#include "EBook.h"
#include "Student.h"
#include "Teacher.h"
#include "Library.h"
#include "TimeUtil.h"
#include "Storage.h"

#include <iostream>
#include <string>
#include <cstdlib>

using namespace std;

// ---------------- 输入小工具 ----------------
// 所有输入都"读一整行"，再从字符串转成数字。
// 好处：不会出现 cin >> 之后 getline 读到空行的问题，输入非数字也只是变成 0。
string readString(const string& prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

int readInt(const string& prompt) {
    return atoi(readString(prompt).c_str());
}

double readDouble(const string& prompt) {
    return atof(readString(prompt).c_str());
}

// ---------------- 菜单 ----------------
void showMenu() {
    cout << "\n================== 图书馆借阅管理系统 ==================" << endl;
    cout << "  1. 显示全部馆藏资源" << endl;
    cout << "  2. 添加新资源（普通图书 / 杂志 / 电子资源）" << endl;
    cout << "  3. 增加已有资源的数量" << endl;
    cout << "  4. 减少已有资源的数量" << endl;
    cout << "  5. 删除某一资源" << endl;
    cout << "  6. 查询某一资源" << endl;
    cout << "  7. 添加借阅人（学生 / 教师）" << endl;
    cout << "  8. 显示全部借阅人" << endl;
    cout << "  9. 借阅资源" << endl;
    cout << " 10. 归还资源（自动计算逾期罚金）" << endl;
    cout << " 11. 查看逾期情况" << endl;
    cout << " 12. 查看全部借阅记录" << endl;
    cout << " 13. 模拟时间推进（用于演示逾期罚金）" << endl;
    cout << " 14. 修改资源信息" << endl;
    cout << " 15. 修改借阅人信息" << endl;
    cout << " 16. 查询某一借阅人" << endl;
    cout << " 17. 注销借阅人" << endl;
    cout << " 18. 保存全部数据到文件" << endl;
    cout << " 19. 从文件读取全部数据" << endl;
    cout << " 20. 导出报表 report.txt" << endl;
    cout << " 21. 查看数据文件内容" << endl;
    cout << "  0. 退出系统" << endl;
    cout << "========================================================" << endl;
}

// ---------------- 2. 添加资源 ----------------
void addResourceUI(Library& lib) {
    cout << "\n资源类型：1. 普通图书   2. 杂志   3. 电子资源" << endl;
    int type = readInt("类型编号: ");

    string barcode = readString("条码号: ");
    string title   = readString("名称: ");
    string pub     = readString("出版社/出品方: ");
    double price   = readDouble("价格(元): ");
    int    count   = readInt("入库数量(册): ");

    // 基类指针接收派生类对象 —— 多态的起点
    Resource* res = nullptr;
    if (type == 1) {
        string isbn   = readString("ISBN: ");
        string author = readString("作者: ");
        int    pages  = readInt("页数: ");
        res = new Book(barcode, isbn, title, author, pub, price, pages, count);
    }
    else if (type == 2) {
        string issue  = readString("期号: ");
        string editor = readString("主编: ");
        res = new Magazine(barcode, title, pub, price, issue, editor, count);
    }
    else if (type == 3) {
        double size = readDouble("文件大小(MB): ");
        string link = readString("下载链接: ");
        res = new EBook(barcode, title, pub, price, size, link, count);
    }
    else {
        cout << "类型不正确，添加失败。" << endl;
        return;
    }

    lib.addResource(res);
    cout << "添加成功：" << res->getTypeName() << "《" << res->getTitle()
        << "》，借期 " << res->getLendDays() << " 天。" << endl;
}

// ---------------- 7. 添加借阅人 ----------------
void addReaderUI(Library& lib) {
    cout << "\n借阅人身份：1. 学生   2. 教师" << endl;
    int type = readInt("身份编号: ");

    string id   = readString(type == 1 ? "学号: " : "工号: ");
    string name = readString("姓名: ");
    string dept = readString("院系: ");
    int    max  = readInt(type == 1 ? "最大借阅数量(学生一般 5): " : "最大借阅数量(教师一般 10): ");

    Reader* r = nullptr;
    if (type == 1) {
        string major = readString("专业: ");
        int    grade = readInt("年级(1-5): ");
        r = new Student(id, name, dept, max, major, grade);
    }
    else if (type == 2) {
        string title   = readString("职称: ");
        string college = readString("所属学院: ");
        r = new Teacher(id, name, dept, max, title, college);
    }
    else {
        cout << "身份不正确，添加失败。" << endl;
        return;
    }

    lib.addReader(r);
    cout << "添加成功：" << r->getReaderType() << " " << r->getName()
        << "，最多可借 " << r->getMaxBorrow() << " 本。" << endl;
}

// ---------------- 14. 修改资源信息 ----------------
void modifyResourceUI(Library& lib) {
    string barcode = readString("要修改的资源条码: ");
    Resource* res = lib.findResource(barcode);
    if (res == nullptr) {
        cout << "没有找到这个资源。" << endl;
        return;
    }

    cout << "\n修改前：" << *res << endl;   // 这里用的是重载的 operator<<
    cout << "可修改：1 名称  2 出版社  3 价格  4 馆藏总数量  5 该类型专属信息  0 取消" << endl;
    int sel = readInt("请选择: ");

    if (sel == 1) {
        res->setTitle(readString("新名称: "));
    }
    else if (sel == 2) {
        res->setPublisher(readString("新出版社: "));
    }
    else if (sel == 3) {
        res->setPrice(readDouble("新价格: "));
    }
    else if (sel == 4) {
        // 改的是"总数"，算出差值是加还是减，这样可借数和总数始终对得上
        int newTotal = readInt("新的馆藏总数量: ");
        int delta = newTotal - res->getTotalCount();
        if (delta > 0)      res->addStock(delta);
        else if (delta < 0) res->reduceStock(-delta);
    }
    else if (sel == 5) {
        // 手上只有 Resource*，要改派生类的字段，先向下转型（实验四多态的延伸）
        if (Book* b = dynamic_cast<Book*>(res)) {
            b->setAuthor(readString("新作者: "));
            b->setPages(readInt("新页数: "));
            b->setIsbn(readString("新ISBN: "));
        }
        else if (Magazine* m = dynamic_cast<Magazine*>(res)) {
            m->setIssue(readString("新期号: "));
            m->setEditor(readString("新主编: "));
        }
        else if (EBook* e = dynamic_cast<EBook*>(res)) {
            e->setFileSize(readDouble("新文件大小(MB): "));
            e->setDownloadLink(readString("新下载链接: "));
        }
    }
    else {
        cout << "已取消。" << endl;
        return;
    }

    cout << "\n修改后：" << *res << endl;
}

// ---------------- 15. 修改借阅人信息 ----------------
void modifyReaderUI(Library& lib) {
    string id = readString("要修改的借阅人编号: ");
    Reader* r = lib.findReader(id);
    if (r == nullptr) {
        cout << "没有找到这个借阅人。" << endl;
        return;
    }

    cout << "\n修改前：" << *r << endl;
    cout << "可修改：1 姓名  2 院系  3 最大借阅数量  4 身份专属信息  0 取消" << endl;
    int sel = readInt("请选择: ");

    if (sel == 1) {
        r->setName(readString("新姓名: "));
    }
    else if (sel == 2) {
        r->setDepartment(readString("新院系: "));
    }
    else if (sel == 3) {
        r->setMaxBorrow(readInt("新的最大借阅数量: "));
    }
    else if (sel == 4) {
        if (Student* s = dynamic_cast<Student*>(r)) {
            s->setMajor(readString("新专业: "));
            s->setGrade(readInt("新年级(1-5): "));
        }
        else if (Teacher* t = dynamic_cast<Teacher*>(r)) {
            t->setTitle(readString("新职称: "));
            t->setCollege(readString("新所属学院: "));
        }
    }
    else {
        cout << "已取消。" << endl;
        return;
    }

    cout << "\n修改后：" << *r << endl;
}

// ---------------- 16. 查询某一借阅人 ----------------
void queryReaderUI(Library& lib) {
    string key = readString("请输入借阅人编号或姓名: ");

    Reader* r = lib.findReader(key);   // 先按编号找
    if (r == nullptr) {                // 找不到再按姓名找
        for (Reader* one : lib.getReaders()) {
            if (one->getName() == key) { r = one; break; }
        }
    }
    if (r == nullptr) {
        cout << "没有找到这个借阅人。" << endl;
        return;
    }

    cout << "\n===== 借阅人详情 =====" << endl;
    cout << *r << endl;
    cout << "  还可借 " << (r->getMaxBorrow() - r->getBorrowedCount()) << " 册"
        << " | 未缴罚金 " << r->getUnpaidFine() << " 元" << endl;
    r->showRecords();
}

// ---------------- 演示数据 ----------------
void initDemoData(Library& lib) {
    cout << "\n正在载入演示数据..." << endl;

    lib.addResource(new Book("B001", "9787115585386", "C++ Primer",
                             "Stanley B.Lippman", "人民邮电出版社", 128.0, 838, 3));
    lib.addResource(new Magazine("M001", "读者", "读者出版传媒", 10.0,
                                 "2024年第5期", "编辑部", 5));
    lib.addResource(new EBook("E001", "算法导论 电子版", "机械工业出版社", 50.0,
                              20.5, "http://example.com/algo.pdf"));

    lib.addReader(new Student("5120256566", "江彦辉", "计算机科学与技术学院", 5,
                              "计算机科学与技术", 2));
    lib.addReader(new Teacher("T001", "刘畅", "计算机科学与技术学院", 10,
                              "副教授", "计算机科学与技术学院"));

    cout << "演示数据载入完成。" << endl;
}

// ---------------- 菜单主循环 ----------------
void runMenu(Library& lib) {
    while (true) {
        showMenu();
        int choice = readInt("请输入你的选择(0-21): ");
        if (choice == 0) break;

        if (choice == 1) {
            lib.showAllResources();//
        }
        else if (choice == 2) {
            addResourceUI(lib);
        }
        else if (choice == 3) {
            string bc = readString("资源条码: ");
            int n = readInt("增加册数: ");
            lib.increaseStock(bc, n);
        }
        else if (choice == 4) {
            string bc = readString("资源条码: ");
            int n = readInt("减少册数: ");
            lib.decreaseStock(bc, n);
        }
        else if (choice == 5) {
            string bc = readString("要删除的资源条码: ");
            if (lib.removeResource(bc)) cout << "删除成功。" << endl;
            else                        cout << "没有找到这个资源。" << endl;
        }
        else if (choice == 6) {
            string bc = readString("资源条码: ");
            Resource* res = lib.findResource(bc);
            if (res == nullptr) cout << "没有找到这个资源。" << endl;
            else                cout << *res << endl;
        }
        else if (choice == 7) {
            addReaderUI(lib);
        }
        else if (choice == 8) {
            lib.showAllReaders();
        }
        else if (choice == 9) {
            string id = readString("借阅人编号(学号/工号): ");
            string bc = readString("资源条码: ");
            lib.borrowResource(id, bc);
        }
        else if (choice == 10) {
            string id = readString("借阅人编号(学号/工号): ");
            string bc = readString("资源条码: ");
            lib.returnResource(id, bc);
        }
        else if (choice == 11) {
            lib.showOverdueList();
        }
        else if (choice == 12) {
            lib.showAllRecords();
        }
        else if (choice == 13) {
            int days = readInt("模拟时间推进多少天: ");
            TimeUtil::advance(days);
            cout << "当前日期：" << TimeUtil::toString(TimeUtil::now()) << endl;
        }
        else if (choice == 14) {
            modifyResourceUI(lib);
        }
        else if (choice == 15) {
            modifyReaderUI(lib);
        }
        else if (choice == 16) {
            queryReaderUI(lib);
        }
        else if (choice == 17) {
            string id = readString("要注销的借阅人编号: ");
            if (!lib.removeReader(id)) cout << "没有找到这个借阅人。" << endl;
        }
        else if (choice == 18) {
            Storage::saveAll(lib);
        }
        else if (choice == 19) {
            Storage::loadAll(lib);
        }
        else if (choice == 20) {
            Storage::exportReport(lib);
        }
        else if (choice == 21) {
            Storage::showDataFiles();
        }
        else {
            cout << "无效的选择，请输入 0~21。" << endl;
        }
    }
}

int main() {
    Library lib("西南科技大学逸夫图书馆");

    // 启动时先从文件读回上次的数据；没有数据文件就用演示数据
    if (!Storage::loadAll(lib)) {
        initDemoData(lib);
    }

    runMenu(lib);

    // 退出时自动存盘，下次启动数据还在
    Storage::saveAll(lib);

    cout << "感谢使用，再见！" << endl;
    return 0;
}
