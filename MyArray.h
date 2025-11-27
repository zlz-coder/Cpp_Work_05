#ifndef MYARRAY_H
#define MYARRAY_H

class MyArray {
private:
	int* p;       // 动态数组指针
	int N;        // 数组元素个数

public:
	// 1. 构造函数与析构函数
	MyArray();                          // 默认构造（空数组）
	explicit MyArray(int size, int initVal = 0);  // 带默认参数的构造（指定长度+初始化值）
	MyArray(const MyArray& other);      // 拷贝构造（深拷贝）
	~MyArray();                         // 析构函数（释放内存）

	// 2. 公共接口
	int getSize() const;                // 获取数组长度
	int* getData() const;               // 获取数组指针（只读）
	void printArray() const;            // 打印数组内容

	// 3. 数组合并
	MyArray merge(const MyArray& other) const;  // 合并当前对象与other，返回新数组

	// 4. 四则运算（成员函数版）
	MyArray add(const MyArray& other) const;     // 加法：对应元素相加
	MyArray subtract(const MyArray& other) const;// 减法：对应元素相减
	MyArray multiply(const MyArray& other) const;// 乘法：对应元素相乘
	MyArray divide(const MyArray& other) const;  // 除法：对应元素相除（处理除数为0）

	// 重载赋值运算符（深拷贝，避免浅拷贝问题）
	MyArray& operator=(const MyArray& other);
};

#endif // MYARRAY_H