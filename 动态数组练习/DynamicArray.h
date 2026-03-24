#pragma once
#include <iostream>
#include <cstdlib>
//实现一个动态数组，支持添加元素、访问元素和自动扩展

class DynamicArray
{
public:
	// 默认构造函数：初始化容量为 0 或一个初始值，指针置空
	DynamicArray() :capacity(0), size(0), data(nullptr) {}
	// 带参构造函数
	DynamicArray(size_t c,size_t s) :capacity(c),size(s){
		data = (int*)malloc(capacity * sizeof(int));
		if (data == nullptr) {
			std::cerr << "malloc fail" << std::endl;
			throw std::bad_alloc{};
		}
	}
	
	~DynamicArray() {
		if (data) {
			free(data);
			data = nullptr;
		}
	}
	//访问元素
	int getData(size_t a) const
	{
		if (a >= size) {
			throw std::out_of_range{"out of range"};
		}
		return data[a];
	}
	//增加元素
	void push_back(int val) {
		if (capacity == 0) {
			resize(1);
		}

		if (capacity == size) {
			resize(2 * capacity);
		}
		data[size++] = val;
	}

	
	std::size_t capacity;//容量
	std::size_t size;//大小

private:
	
	int* data;//数据指针

	void resize(size_t new_capacity) {
		if (new_capacity == 0) {
			if (data) {
				free(data);
				data = nullptr;
			}
			capacity = 0;
			return;
		}
		int* temp = (int*)realloc(data, new_capacity*sizeof(int));
		if (temp == nullptr) {
			throw std::bad_alloc{};
		}
		data = temp;
		capacity = new_capacity;
		
	}
};

