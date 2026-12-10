#include "Library.h"
#include <iostream>

using namespace std;

Library::Library() : name("西南科技大学图书馆") {
}

Library::Library(const string& libName) : name(libName) {
}

// 析构：把 new 出来的对象统一 delete（vector 只存指针，不会自己 delete 对象）
Library::~Library() {
    clear();
}

void Library::clear() {
    for (Resource* r : resources) delete r;
    resources.clear();
    for (Reader* r : readers) delete r;
    readers.clear();
}

// ==================== 资源管理 ====================

void Library::addResource(Resource* res) {
    resources.push_back(res);   // vector::push_back，容量自动增长
}

// 删除资源：先 delete 对象，再用 vector::erase 把指针从容器里去掉
bool Library::removeResource(const string& barcode) {
    for (size_t i = 0; i < resources.size(); ++i) {
        if (resources[i]->getBarcode() == barcode) {
            delete resources[i];
            resources.erase(resources.begin() + i);   // 后面的元素自动前移
            return true;
        }
    }
    return false;
}

Resource* Library::findResource(const string& barcode) {
    for (Resource* r : resources) {
        if (r->getBarcode() == barcode) return r;
    }
    return nullptr;
}

// 遍历容器，通过基类指针调用虚函数 show() —— 多态最典型的用法
void Library::showAllResources() const {
    cout << "=Library::showAllResources()==== 【" << name << "】馆藏资源（共 " << resources.size() << " 项）=====" << endl;
    if (resources.empty()) {
        cout << "  （馆藏为空）" << endl;
        return;
    }
    for (size_t i = 0; i < resources.size(); ++i) {
        cout << "[" << i + 1 << "] ";
        resources[i]->show();
    }
}

void Library::increaseStock(const string& barcode, int n) {
    Resource* r = findResource(barcode);
    if (r == nullptr) {
        cout << "操作失败：没有条码为 " << barcode << " 的资源。" << endl;
        return;
    }
    r->addStock(n);
    cout << "增加成功：《" << r->getTitle() << "》现在可借 "
        << r->getStock() << "/" << r->getTotalCount() << " 本。" << endl;
}

void Library::decreaseStock(const string& barcode, int n) {
    Resource* r = findResource(barcode);
    if (r == nullptr) {
        cout << "操作失败：没有条码为 " << barcode << " 的资源。" << endl;
        return;
    }
    r->reduceStock(n);
    cout << "减少成功：《" << r->getTitle() << "》现在可借 "
        << r->getStock() << "/" << r->getTotalCount() << " 本。" << endl;
}

// ==================== 借阅人管理 ====================

void Library::addReader(Reader* r) {
    readers.push_back(r);
}

bool Library::removeReader(const string& id) {
    for (size_t i = 0; i < readers.size(); ++i) {
        if (readers[i]->getId() == id) {
            cout << "已注销借阅人：" << readers[i]->getName() << "（" << id << "）" << endl;
            delete readers[i];
            readers.erase(readers.begin() + i);
            return true;
        }
    }
    return false;
}

Reader* Library::findReader(const string& id) {
    for (Reader* r : readers) {
        if (r->getId() == id) return r;
    }
    return nullptr;
}

void Library::showAllReaders() const {
    cout << "===== 【" << name << "】注册借阅人（共 " << readers.size() << " 人）=====" << endl;
    if (readers.empty()) {
        cout << "  （暂无借阅人）" << endl;
        return;
    }
    for (size_t i = 0; i < readers.size(); ++i) {
        cout << "[" << i + 1 << "] ";
        readers[i]->show();
    }
}

// ==================== 借还业务 ====================

bool Library::borrowResource(const string& readerId, const string& barcode) {
    Reader* r = findReader(readerId);
    if (r == nullptr) {
        cout << "借阅失败：没有编号为 " << readerId << " 的借阅人。" << endl;
        return false;
    }
    Resource* res = findResource(barcode);
    if (res == nullptr) {
        cout << "借阅失败：没有条码为 " << barcode << " 的资源。" << endl;
        return false;
    }
    // 把资源对象按引用交给借阅人处理，双方状态会一起改变（依赖关系）
    return r->borrowResource(*res);
}

bool Library::returnResource(const string& readerId, const string& barcode) {
    Reader* r = findReader(readerId);
    if (r == nullptr) {
        cout << "归还失败：没有编号为 " << readerId << " 的借阅人。" << endl;
        return false;
    }
    Resource* res = findResource(barcode);
    if (res == nullptr) {
        cout << "归还失败：没有条码为 " << barcode << " 的资源。" << endl;
        return false;
    }
    return r->returnResource(*res);
}

// ==================== 查询 ====================

void Library::showOverdueList() {
    cout << "===== 逾期情况汇总 =====" << endl;
    bool any = false;
    for (Reader* r : readers) {
        if (r->getOverdueCount() > 0) {
            any = true;
            cout << "[" << r->getReaderType() << "] " << r->getName()
                << "（" << r->getId() << "）逾期 " << r->getOverdueCount()
                << " 册，应付罚金 " << r->getUnpaidFine() << " 元" << endl;
            r->showRecords();
        }
    }
    if (!any) cout << "  当前没有任何逾期记录。" << endl;
}

void Library::showAllRecords() {
    cout << "===== 全部借阅记录 =====" << endl;
    if (readers.empty()) {
        cout << "  （暂无借阅人）" << endl;
        return;
    }
    for (Reader* r : readers) {
        r->showRecords();
    }
}
