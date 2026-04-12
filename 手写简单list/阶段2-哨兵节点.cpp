#include <iostream>
#include <cassert>

template<typename T>
struct Node {
    T data;
    Node* prev;
    Node* next;
    Node(const T& value = T()) : data(value), prev(nullptr), next(nullptr) {}
};

template<typename T>
class List {
public:
    // 构造函数：建立两个哨兵节点
    List() {
        head = new Node<T>();
        tail = new Node<T>();
        head->next = tail;
        tail->prev = head;
    }

    // 析构函数
    ~List() {
        delete head;
        delete tail;
    }

    bool empty() const {
        return head->next == tail;
    }

private:
    Node<T>* head;  // 头哨兵
    Node<T>* tail;  // 尾哨兵
};

void test_sentinel() {
    std::cout << "=== 阶段2: 哨兵节点测试 ===" << std::endl;

    List<int> lst;

    // 初始为空
    assert(lst.empty() == true);

    std::cout << "哨兵节点测试全部通过" << std::endl;
}

int main() {
    test_sentinel();
    return 0;
}