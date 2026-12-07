#pragma once

#include<iostream>
#include<functional>

//ypedef std::function<void()> task_t;
using task_t = std::function<void()>;

void Download()
{
    std::cout<<"download a task ... "<<std::endl;
}


// class Task
// {
// public:
//     Task(){}
//     Task(int x, int y): _x(x),_y(y)
//     {

//     }
//     void Execute()
//     {
//         _result =  _x + _y; 
//     }
//     std::string debug()
//     {
//         std::string msg = std::to_string(_x) +"+" +std::to_string(_y) + " = ?";
//         return msg;
//     }
//     std::string result()
//     {
//         std::string msg = std::to_string(_x) +"+" +std::to_string(_y) + " = "+std::to_string(_result);
//         return msg;
//     }
//     ~Task(){}

// private:
//     int _x;
//     int _y;
//     int _result;
// };