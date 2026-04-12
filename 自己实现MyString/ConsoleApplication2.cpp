// ConsoleApplication2.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include "test.h"
int main()
{
	std::cout << "Hello World!\n";
	std::cout << "中文\n";

	MyString s1;
	std::cout << s1 << std::endl;
	MyString s2("Hello");
	std::cout << s2 << std::endl;
	MyString s3(s2);
	std::cout << s3 << std::endl;
	MyString s4 = s2;
	std::cout << s4 << std::endl;
	MyString s5 = std::move(s2);
	std::cout << s5 << std::endl;
	MyString s6(std::move(s5));
	std::cout << s6 << std::endl;
	MyString s7;
	s7 = s3;
	std::cout << s7 << std::endl;
	MyString s8("现在存在s8,我会把s9变成这句话");
	MyString s9;
	std::cout << s8 << std::endl;
	s9 = std::move(s8);
	std::cout << s9 << std::endl;
	std::cout << s8 << std::endl;//这里应该是空的，因为s8的资源已经被移动到s9了

	MyString s10 = s6 + s7;
	std::cout<< s10 << std::endl;
	

}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件
