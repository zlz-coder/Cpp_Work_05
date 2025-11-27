#include "MyArray.h"
#include <iostream>
using namespace std;

int main() {
	// 测试1：构造函数与打印功能
	cout << "===== 测试1：构造函数 =====" << endl;
	MyArray arr1;                  // 默认构造（空数组）
	MyArray arr2(5, 2);            // 构造长度5，初始值2的数组
	MyArray arr3(3, 5);            // 构造长度3，初始值5的数组
	MyArray arr4(arr2);            // 拷贝构造（深拷贝）

	arr1.printArray();  // 空数组
	arr2.printArray();  // 2 2 2 2 2
	arr3.printArray();  // 5 5 5
	arr4.printArray();  // 2 2 2 2 2（深拷贝，与arr2独立）

	// 测试2：数组合并
	cout << "\n===== 测试2：数组合并 =====" << endl;
	MyArray mergedArr = arr2.merge(arr3);
	mergedArr.printArray();  // 2 2 2 2 2 5 5 5

	// 测试3：四则运算（处理长度不一致）
	cout << "\n===== 测试3：四则运算 =====" << endl;
	MyArray addRes = arr2.add(arr3);    // 2+5=7（前3个元素），长度3
	MyArray subRes = arr2.subtract(arr3);// 2-5=-3（前3个元素），长度3
	MyArray mulRes = arr2.multiply(arr3);// 2*5=10（前3个元素），长度3
	MyArray divRes = arr3.divide(arr2);  // 5/2=2（前3个元素），长度3

	cout << "加法结果："; addRes.printArray();
	cout << "减法结果："; subRes.printArray();
	cout << "乘法结果："; mulRes.printArray();
	cout << "除法结果："; divRes.printArray();

	// 测试4：边界情况（除数为0、空数组运算）
	cout << "\n===== 测试4：边界情况 =====" << endl;
	MyArray arr5(2, 0);  // 除数为0的数组
	MyArray divRes2 = arr3.divide(arr5);  // 第0、1个元素除数为0
	divRes2.printArray();  // 0 0（警告信息）

	MyArray emptyArr;
	MyArray addEmpty = arr2.add(emptyArr);
	addEmpty.printArray();  // 数组为空（长度0）

	// 测试5：赋值运算符（深拷贝）
	cout << "\n===== 测试5：赋值运算符 =====" << endl;
	MyArray arr6;
	arr6 = arr3;  // 赋值操作（深拷贝）
	arr6.printArray();  // 5 5 5
	arr3.getData()[0] = 10;  // 修改原数组arr3的第一个元素
	arr3.printArray();  // 10 5 5（原数组变化）
	arr6.printArray();  // 5 5 5（赋值后的数组不受影响，深拷贝成功）

	return 0;
}