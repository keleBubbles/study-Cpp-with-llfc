#pragma once
#include <ostream>

// MyString: 一个简单的 C 风格字符串封装类
// - 管理动态分配的 `char*` 缓冲区
// - 实现了“五法则”：默认构造、拷贝构造、移动构造、拷贝赋值、移动赋值、析构
// - 提供字符串连接（operator+）和流输出支持
// 注意：这是教学示例，未实现所有边界情况或异常安全的最优策略。

class MyString
{
private:
	char* data;
public:
	MyString();
    // 构造函数：从 C 字符串创建（深拷贝）
	MyString(const char* str);
	MyString(const MyString& other);
    // 移动构造：接管 other 的资源，并将 other 置为 nullptr
	MyString(MyString&& other) noexcept;//告诉编译器这个函数不会抛出异常
	MyString& operator= (const MyString& other);
    // 移动赋值：释放自身资源并接管 other 的资源
	MyString& operator= (MyString&& other);
	MyString operator+ (const MyString& other);
	~MyString();

	friend std::ostream& operator << (std::ostream& os, const MyString& str);
};
