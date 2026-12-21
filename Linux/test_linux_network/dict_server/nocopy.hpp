#pragma once // 确保该头文件只会被编译器包含一次

#include<iostream> // 引入标准输入输出流库（此文件暂未直接使用其中的功能）


class nocopy // 定义一个禁止拷贝的基类
{
public: // 声明下方成员为公有成员
    nocopy(){} // 定义空的默认构造函数
    ~nocopy(){} // 定义空的析构函数

    nocopy(const nocopy&) = delete; // 禁止通过拷贝构造函数复制对象
    const nocopy& operator=(const nocopy&) = delete; // 禁止通过赋值运算符复制对象

}; // 结束 nocopy 类的定义