#include "Deque.h"

#include <deque>
#include <iostream>

int main() {

  MyDeque dq(5);

  dq.push_back(1);  // [1]
  dq.push_back(2);  // [1, 2]
  dq.push_front(0); // [0, 1, 2]

  std::cout << dq.front() << "\n"; // 0
  std::cout << dq.back() << "\n";  // 2

  dq.pop_front(); // [1, 2]
  dq.pop_back();  // [1]

  std::cout << dq.front() << "\n"; // 1
  std::cout << dq.size() << "\n";  // 1
}
