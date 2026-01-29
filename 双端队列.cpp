#include <iostream>
#include <deque>
using namespace std;

// 打印deque的辅助函数
void printDeque(const deque<int>& dq, const string& message = "") {
    if (!message.empty()) {
        cout << message << ": ";
    }
    for (const auto& elem : dq) {
        cout << elem << " ";
    }
    cout << endl;
}

int main() {

    
    // 1. 创建和初始化（查）

    deque<int> dq = {1, 2, 3, 4, 5};

    
    // 2. 增加元素（增）

    
    // 尾部增加
    dq.push_back(6);

    
    dq.emplace_back(7);  // 更高效的尾部添加

    
    // 头部增加
    dq.push_front(0);

    
    dq.emplace_front(-1);  // 更高效的头部添加

    
    // 指定位置插入
    dq.insert(dq.begin() + 2, 99);

    
    // 3. 删除元素（删）

    
    // 尾部删除
    dq.pop_back();
   
    // 头部删除
    dq.pop_front();

    
    // 删除指定位置
    dq.erase(dq.begin() + 3);

    

    
    // 4. 修改元素（改）

    
    // 通过索引修改
    dq[1] = 100;

    
    // 通过at()修改（带边界检查）
    dq.at(2) = 200;

    // 修改首尾元素
    dq.front() = -10;
    dq.back() = 300;

    
    // 5. 查询元素（查）

    
    // 通过索引查询
    cout << "dq[0] = " << dq[0] << endl;
    cout << "dq[1] = " << dq[1] << endl;
    
    // 通过at()查询（带边界检查）
    cout << "dq.at(2) = " << dq.at(2) << endl;
    
    // 查询首尾元素
    cout << "front() = " << dq.front() << endl;
    cout << "back() = " << dq.back() << endl;
    
    // 查询大小和是否为空
    cout << "size() = " << dq.size() << endl;
    cout << "empty() = " << (dq.empty() ? "true" : "false") << endl;
    

    return 0 ;
}