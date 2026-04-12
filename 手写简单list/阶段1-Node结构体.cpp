#include <iostream>
#include <cassert>

template<typename T>
struct Node {
    T data;
    Node* prev;
    Node* next;
    Node(const T& value = T()) : data(value), prev(nullptr), next(nullptr) {}
};

void test_node() {
    std::cout << "=== 阶段1: Node 测试 ===" << std::endl;

    // 默认构造
    Node<int> n;
    //断言，正确通过，错误直接报错
    assert(n.data == 0);
    assert(n.prev == nullptr);
    assert(n.next == nullptr);

    // 带值构造
    Node<int> n2(42);
    assert(n2.data == 42);

    // 手动连接两个节点
    Node<int> a(1), b(2);
    a.next = &b;
    b.prev = &a;
    assert(a.next->data == 2);
    assert(b.prev->data == 1);

    std::cout << "Node 测试全部通过" << std::endl;
}

int main() {
    test_node();
    return 0;
}