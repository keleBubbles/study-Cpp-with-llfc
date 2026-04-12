/*
before:  [prev_node] <-> [current]

step1:   new_node->next  = current
step2:   new_node->prev  = prev_node
step3:   prev_node->next = new_node
step4:   current->prev   = new_node

after:   [prev_node] <-> [new_node] <-> [current]
*/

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
    // 简单迭代器，暂时只用指针代替，阶段5再封装成完整Iterator类
    using iterator = Node<T>*;

    List() {
        head = new Node<T>();
        tail = new Node<T>();
        head->next = tail;
        tail->prev = head;
    }

    ~List() {
        clear();
        delete head;
        delete tail;
    }

    // 在 pos 之前插入
    iterator insert(iterator pos, const T& value) {
        Node<T>* current   = pos;
        Node<T>* new_node  = new Node<T>(value);
        Node<T>* prev_node = current->prev;

        new_node->next  = current;   // step1
        new_node->prev  = prev_node; // step2
        prev_node->next = new_node;  // step3
        current->prev   = new_node;  // step4

        return new_node;
    }

    // 删除 pos 指向的节点，返回下一个节点
    iterator erase(iterator pos) {
        Node<T>* current = pos;
        if (current == head || current == tail) return pos;

        Node<T>* prev_node = current->prev;
        Node<T>* next_node = current->next;
        prev_node->next = next_node;
        next_node->prev = prev_node;
        delete current;

        return next_node;
    }

    void clear() {
        Node<T>* current = head->next;
        while (current != tail) {
            Node<T>* temp = current;
            current = current->next;
            delete temp;
        }
        head->next = tail;
        tail->prev = head;
    }

    bool empty() const { return head->next == tail; }

    iterator begin() const { return head->next; }
    iterator end()   const { return tail; }

    void print() const {
        Node<T>* current = head->next;
        while (current != tail) {
            std::cout << current->data << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }

private:
    Node<T>* head;
    Node<T>* tail;
};

void test_insert_erase() {
    std::cout << "=== 阶段3: insert/erase 测试 ===" << std::endl;

    List<int> lst;

    // insert 到 end()
    auto it = lst.insert(lst.end(), 10);
    assert(it->data == 10);      // 修正：用 -> 访问 data
    lst.print();  // 预期: 10

    // insert 到 begin()
    lst.insert(lst.begin(), 5);
    assert(lst.begin()->data == 5);  // 修正：用 -> 访问 data
    lst.print();  // 预期: 5 10

    // erase 返回下一个节点
    it = lst.begin();
    it = lst.erase(it);
    assert(it->data == 10);      // 修正：用 -> 访问 data
    lst.print();  // 预期: 10

    // erase 哨兵节点应安全返回，不崩溃
    auto end_it = lst.end();
    auto ret = lst.erase(end_it);
    assert(ret == lst.end());

    std::cout << "insert/erase 测试全部通过" << std::endl;
}

int main() {
    test_insert_erase();
    return 0;
}