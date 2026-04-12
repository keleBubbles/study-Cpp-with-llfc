//
// Created by xiaojin on 2026/4/12.
//

#ifndef DEQUE_DEQUE_H
#define DEQUE_DEQUE_H
#include <cstddef>
#include <iostream>
#include <stdexcept>

class MyDeque {
  int *buf;
  int head, tail, sz, cap;

public:
  explicit MyDeque(int capacity) : cap(capacity), head(0), tail(0), sz(0) {
    buf = new int[cap];
  }

  ~MyDeque() { delete[] buf; }

  // ---- 写入 ----
  void push_back(int val) {
    if (full())
      throw std::overflow_error("deque is full");
    buf[tail] = val;
    tail = (tail + 1) % cap;
    sz++;
  }

  void push_front(int val) {
    if (full())
      throw std::overflow_error("deque is full");
    head = (head - 1 + cap) % cap;
    buf[head] = val;
    sz++;
  }

  // ---- 删除 ----
  void pop_front() {
    if (empty())
      throw std::underflow_error("deque is empty");
    head = (head + 1) % cap;
    sz--;
  }

  void pop_back() {
    if (empty())
      throw std::underflow_error("deque is empty");
    tail = (tail - 1 + cap) % cap;
    sz--;
  }

  // ---- 查看 ----
  int front() const {
    if (empty())
      throw std::underflow_error("deque is empty");
    return buf[head];
  }

  int back() const {
    if (empty())
      throw std::underflow_error("deque is empty");
    return buf[(tail - 1 + cap) % cap]; // tail 的前一个才是最后元素
  }

  bool empty() const { return sz == 0; }
  bool full() const { return sz == cap; }
  int size() const { return sz; }
};
#endif // DEQUE_DEQUE_H
