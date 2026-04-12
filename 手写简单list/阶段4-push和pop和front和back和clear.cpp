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

    iterator insert(iterator pos, const T& value) {
        Node<T>* current   = pos;
        Node<T>* new_node  = new Node<T>(value);
        Node<T>* prev_node = current->prev;

        new_node->next  = current;
        new_node->prev  = prev_node;
        prev_node->next = new_node;
        current->prev   = new_node;

        return new_node;
    }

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

    // ── 新增部分 ──────────────────────────────

    void push_front(const T& value) { insert(begin(), value); }
    void push_back(const T& value)  { insert(end(), value); }

    void pop_front() {
        if (!empty()) erase(begin());
    }

    void pop_back() {
        if (!empty()) {
            // end() 指向 tail 哨兵，需要先退一步才是最后一个真实节点
            iterator last = end();
            last = last->prev;
            erase(last);
        }
    }

    T& front() { return head->next->data; }
    T& back()  { return tail->prev->data; }

    // ─────────────────────────────────────────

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

    size_t size() const {
        size_t count = 0;
        for (auto it = begin(); it != end(); it = it->next) ++count;
        /*while (current !=tail)
        {
            count++;
            current = current->next;
        }*/
        return count;
    }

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

void test_push_pop() {
    std::cout << "=== 阶段4: push/pop/front/back/clear 测试 ===" << std::endl;

    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);   // [1, 2, 3]
    lst.print();

    assert(lst.front() == 1);
    assert(lst.back()  == 3);
    assert(lst.size()  == 3);

    lst.push_front(0);  // [0, 1, 2, 3]
    lst.print();
    assert(lst.front() == 0);
    assert(lst.size()  == 4);

    lst.pop_front();    // [1, 2, 3]
    lst.print();
    assert(lst.front() == 1);

    lst.pop_back();     // [1, 2]
    lst.print();
    assert(lst.back()  == 2);
    assert(lst.size()  == 2);

    lst.clear();
    assert(lst.empty() == true);

    // clear 后可以继续使用
    lst.push_back(99);
    assert(lst.front() == 99);
    assert(lst.size()  == 1);

    std::cout << "push/pop/front/back/clear 测试全部通过" << std::endl;
}

int main() {
    test_push_pop();
    return 0;
}