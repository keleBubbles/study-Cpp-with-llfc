#include <iostream>
#include <cstring>
#include "test.h"

// 默认构造：初始化为 nullptr，表示空字符串
MyString::MyString() :data(nullptr) {}

// 从 C 字符串构造：对传入的 C 字符串执行深拷贝
// - 若传入为 nullptr，则内部也置为 nullptr
// - 使用 strcpy_s 保证缓冲区边界安全
MyString::MyString(const char* str) {
	if (str == nullptr) data = nullptr;
	else {
		data = new char[strlen(str) + 1];
		strcpy_s(data, strlen(str) + 1, str);
		data[strlen(str)] = '\0';
	}
	std::cout << "调用了有参构造" << std::endl;
}

// 拷贝构造：对 other 的数据进行深拷贝，互不影响
MyString::MyString(const MyString& other) {
	if (other.data == nullptr) data = nullptr;
	else {
		data = new char[strlen(other.data) + 1];
		strcpy_s(data, strlen(other.data) + 1, other.data);
		data[strlen(other.data)] = '\0';
	}
	std::cout << "调用了拷贝构造" << std::endl;
}

// 移动构造：直接接管 other 的内部指针，避免拷贝开销
// 将 other.data 置为 nullptr，保证析构时不会重复释放
MyString::MyString(MyString&& other) noexcept {
	if (other.data == nullptr) {
		data = nullptr;
	}
	else {
		data = other.data;
		other.data = nullptr;
	}
	std::cout << "调用了移动构造" << std::endl;
}

// 拷贝赋值运算符：自我赋值检查 -> 释放旧资源 -> 深拷贝新资源
MyString& MyString::operator= (const MyString& other) {
	if (this == &other) return *this;
	delete[] data;
	if (other.data == nullptr) data = nullptr;
	else {
		data = new char[strlen(other.data) + 1];
		strcpy_s(data, strlen(other.data) + 1, other.data);
		data[strlen(other.data)] = '\0';
	}

	std::cout << "调用了拷贝赋值运算符" << std::endl;
	return *this;
}

// 移动赋值运算符：自我赋值检查 -> 释放旧资源 -> 接管 other 的资源
MyString& MyString::operator= (MyString&& other) {
	if (this == &other) return *this;
	delete[] data;
	if (other.data == nullptr) data = nullptr;
	else {
		data = other.data;
		other.data = nullptr;

	}

	std::cout << "调用了移动赋值运算符" << std::endl;
	return *this;

}

// 字符串连接：返回一个新的 MyString，包含两个字符串的拼接结果
// 注意：操作会为结果分配新的缓冲区（调用者负责析构）
MyString MyString::operator+ (const MyString& other) {
	MyString result;
	size_t len_a = (this->data == nullptr)? 0 :strlen(this->data);
	size_t len_b = (other.data == nullptr) ? 0:strlen(other.data);
	result.data = new char[len_a + len_b + 1];
	result.data[0] = '\0';
	if(this->data) strcat_s(result.data, len_a + 1, this->data);
	if(other.data) strcat_s(result.data, len_a + len_b + 1, other.data);
	result.data[len_a + len_b] = '\0';
	return result;
}

// 析构函数：释放内部缓冲区（如果有）
MyString::~MyString() {
	delete[] data;
	std::cout << "调用了析构函数" << std::endl;
}

// 流输出运算符：支持 `std::cout << myString`
// - 若内部为 nullptr，输出 "空字符串"；否则输出真实字符串内容
std::ostream& operator << (std::ostream& os, const MyString& str) {
	if (str.data == nullptr) os << "空字符串";
	else {
		os << str.data;
	}
	return os;
}
