#include <iostream>
#include <cassert>
#include <vector>

// ============================================================
// Node
// ============================================================
template<typename T>
struct Node {
    T data;
    Node* prev;
    Node* next;
    Node(const T& value = T()) : data(value), prev(nullptr), next(nullptr) {}
};

// ============================================================
// 前向声明（Iterator 里要用到 List）
// ============================================================
template<typename T>
class List;

// ============================================================
// Iterator
// ============================================================
template<typename T>
class Iterator {
public:
    using self_type         = Iterator<T>;
    using value_type        = T;
    using reference         = T&;
    using pointer           = T*;
    using iterator_category = std::bidirectional_iterator_tag;
    using difference_type   = std::ptrdiff_t;

    Iterator(Node<T>* ptr = nullptr) : node_ptr(ptr) {}

    // *it 直接得到 data
    reference operator*()  const { return node_ptr->data; }
    pointer   operator->() const { return &(node_ptr->data); }

    // 前置 ++
    self_type& operator++() {
        if (node_ptr) node_ptr = node_ptr->next;
        return *this;
    }
    // 后置 ++
    self_type operator++(int) {
        self_type temp = *this;
        ++(*this);
        return temp;
    }
    // 前置 --
    self_type& operator--() {
        if (node_ptr) node_ptr = node_ptr->prev;
        return *this;
    }
    // 后置 --
    self_type operator--(int) {
        self_type temp = *this;
        --(*this);
        return temp;
    }

    bool operator==(const self_type& other) const { return node_ptr == other.node_ptr; }
    bool operator!=(const self_type& other) const { return node_ptr != other.node_ptr; }

private:
    Node<T>* node_ptr;
    friend class List<T>;  // List 可以访问私有的 node_ptr
};

// ============================================================
// List
// ============================================================
template<typename T>
class List {
public:
    using iterator = Iterator<T>;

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
        Node<T>* current   = pos.node_ptr;   // 通过 friend 访问私有成员
        Node<T>* new_node  = new Node<T>(value);
        Node<T>* prev_node = current->prev;

        new_node->next  = current;
        new_node->prev  = prev_node;
        prev_node->next = new_node;
        current->prev   = new_node;

        return iterator(new_node);
    }

    iterator erase(iterator pos) {
        Node<T>* current = pos.node_ptr;
        if (current == head || current == tail) return pos;

        Node<T>* prev_node = current->prev;
        Node<T>* next_node = current->next;
        prev_node->next = next_node;
        next_node->prev = prev_node;
        delete current;

        return iterator(next_node);
    }

    void push_front(const T& value) { insert(begin(), value); }
    void push_back(const T& value)  { insert(end(), value); }

    void pop_front() {
        if (!empty()) erase(begin());
    }
    void pop_back() {
        if (!empty()) {
            iterator last = end();
            --last;
            erase(last);
        }
    }

    T& front() { return head->next->data; }
    T& back()  { return tail->prev->data; }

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
        Node<T>* current = head->next;
        while (current != tail) {
            count++;
            current = current->next;
        }
        return count;
    }

    iterator begin() const { return iterator(head->next); }
    iterator end()   const { return iterator(tail); }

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

// ============================================================
// 测试
// ============================================================
void test_iterator() {
    std::cout << "=== 阶段5: Iterator 测试 ===" << std::endl;

    List<int> lst;
    lst.push_back(1);
    lst.push_back(2);
    lst.push_back(3);   // [1, 2, 3]

    // 前向遍历，*it 直接得到 data
    std::vector<int> result;
    for (auto it = lst.begin(); it != lst.end(); ++it) {
        result.push_back(*it);
    }
    assert(result == std::vector<int>({1, 2, 3}));

    // 逆向遍历
    auto it = lst.end();
    --it; assert(*it == 3);
    --it; assert(*it == 2);
    --it; assert(*it == 1);

    // 后置 ++ 的语义：返回旧值，自身推进
    auto it2 = lst.begin();
    auto old = it2++;
    assert(*old == 1);
    assert(*it2 == 2);

    // 基于范围的 for
    std::vector<int> result2;
    for (auto val : lst) {
        result2.push_back(val);
    }
    assert(result2 == std::vector<int>({1, 2, 3}));

    std::cout << "Iterator 测试全部通过" << std::endl;
}

int main() {
    test_iterator();
    return 0;
}