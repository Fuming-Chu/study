#pragma once
#include<iostream>
#include<string>
#include <thread>


namespace MyThread
{

    class ThreadData
    {
    public:
        ThreadData(const std::string& name,pthread_mutex_t *lock)
            :_name(name)
            ,lock(lock)
        {}

        std::string GetName()
        {
            return _name;
        }

        pthread_mutex_t* GetLock()
        {
            return lock;
        }


    private:
        std::string _name;
        pthread_mutex_t *lock;
    };



    typedef void(*func_t)(ThreadData *td);  //线程执行的回调函数类型
    class Thread
    {
    public:
        void Execute()
        {
            _isrunning = true;  //线程开始执行
            _func(_td);
            _isrunning = false; //线程执行结束
        }

    
    public:

        Thread(const std::string& name,func_t func,ThreadData *td)
            :_name(name)
            ,_func(func)
            ,_td(td)
        { } 
        ~Thread() = default;

        static void* ThreadRoutine(void* arg)
        {
            Thread* self = static_cast<Thread*>(arg);
            self->Execute();
            return nullptr;
        }

        bool start()
        {
            //::函数 表示使用标准库中封装的方法
            int n =  ::pthread_create(&_tid,nullptr,ThreadRoutine,this);
            if(n != 0) return false;
            return true;
        }

        std::string Status()
        {
            if(_isrunning)
            {
                return "Thread is running";
            }
            else
            {
                return "Thread is not running";
            }
        }

        std::string Name() const
        {
            return _name;
        }


        void stop()
        {
            if(_isrunning)
            {
                _isrunning = false; //线程停止执行
            }
            ::pthread_cancel(_tid); //取消线程
            std::cout<<_name<<" is stopped"<<std::endl;
        }


        void join()
        {
            if(!_isrunning) ::pthread_join(_tid,nullptr);
            std::cout<<_name<<" is joined"<<std::endl;
        }



        //void detach();

        //bool isRunning() const;

    private:
        std::string _name;
        pthread_t   _tid;;
        bool        _isrunning;
        func_t     _func;   //线程执行的回调函数
        ThreadData *_td;     //线程数据
        // std::string _result; //线程执行的结果
    };
}