#include "MyArray.h"
#include <iostream>
#include <cstring>  // 用于memset
using namespace std;

// 1. 构造函数实现
MyArray::MyArray() : p(nullptr), N(0) {}  // 默认构造：空数组

// 带默认参数的构造：size为数组长度，initVal为初始化值（默认0）
MyArray::MyArray(int size, int initVal) : N(size) {
	if (size < 0) {
		cout << "数组长度不能为负数！创建空数组。" << endl;
		p = nullptr;
		N = 0;
		return;
	}
	p = new int[size];  // 动态分配内存
	memset(p, initVal, size * sizeof(int));  // 初始化所有元素为initVal
}

// 拷贝构造：深拷贝（关键！避免指针悬空）
MyArray::MyArray(const MyArray& other) : N(other.N) {
	if (other.p == nullptr) {
		p = nullptr;
		return;
	}
	p = new int[N];  // 重新分配内存
	for (int i = 0; i < N; i++) {
		p[i] = other.p[i];  // 逐元素拷贝
	}
}

// 析构函数：释放动态内存（避免内存泄漏）
MyArray::~MyArray() {
	if (p != nullptr) {
		delete[] p;  // 释放数组内存
		p = nullptr; // 避免野指针
		N = 0;
	}
}

// 2. 公共接口实现
int MyArray::getSize() const {
	return N;
}

int* MyArray::getData() const {
	return p;
}

void MyArray::printArray() const {
	if (N == 0) {
		cout << "数组为空！" << endl;
		return;
	}
	cout << "数组元素（长度：" << N << "）：";
	for (int i = 0; i < N; i++) {
		cout << p[i] << " ";
	}
	cout << endl;
}

// 3. 数组合并：当前数组 + other数组 → 新数组
MyArray MyArray::merge(const MyArray& other) const {
	int newSize = N + other.N;
	MyArray newArray(newSize);  // 创建新数组

	// 拷贝当前数组元素
	for (int i = 0; i < N; i++) {
		newArray.p[i] = p[i];
	}
	// 拷贝other数组元素
	for (int i = 0; i < other.N; i++) {
		newArray.p[N + i] = other.p[i];
	}

	return newArray;
}

// 4. 四则运算实现（处理数组长度不一致：以较短数组为准，超出部分忽略）
MyArray MyArray::add(const MyArray& other) const {
	int minSize = (N < other.N) ? N : other.N;
	MyArray result(minSize);

	for (int i = 0; i < minSize; i++) {
		result.p[i] = p[i] + other.p[i];
	}
	return result;
}

MyArray MyArray::subtract(const MyArray& other) const {
	int minSize = (N < other.N) ? N : other.N;
	MyArray result(minSize);

	for (int i = 0; i < minSize; i++) {
		result.p[i] = p[i] - other.p[i];
	}
	return result;
}

MyArray MyArray::multiply(const MyArray& other) const {
	int minSize = (N < other.N) ? N : other.N;
	MyArray result(minSize);

	for (int i = 0; i < minSize; i++) {
		result.p[i] = p[i] * other.p[i];
	}
	return result;
}

MyArray MyArray::divide(const MyArray& other) const {
	int minSize = (N < other.N) ? N : other.N;
	MyArray result(minSize);

	for (int i = 0; i < minSize; i++) {
		if (other.p[i] == 0) {
			cout << "警告：第" << i << "个元素除数为0，结果设为0！" << endl;
			result.p[i] = 0;
		}
		else {
			result.p[i] = p[i] / other.p[i];  // 整数除法
		}
	}
	return result;
}

// 赋值运算符重载（深拷贝）
MyArray& MyArray::operator=(const MyArray& other) {
	if (this == &other) {  // 避免自赋值
		return *this;
	}

	// 释放当前对象的内存
	if (p != nullptr) {
		delete[] p;
	}

	// 深拷贝other的数据
	N = other.N;
	if (other.p != nullptr) {
		p = new int[N];
		for (int i = 0; i < N; i++) {
			p[i] = other.p[i];
		}
	}
	else {
		p = nullptr;
	}

	return *this;
}