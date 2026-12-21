#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include <unistd.h>

const static std::string sep = ": ";

class Dict
{
private:
    void Load_Dict(const std::string &dict_path)
    {
        std::ifstream in(dict_path);
        if (!in.is_open())
        {
            exit(1);
        }
        std::string line;
        while (std::getline(in, line))
        {
            if (line.empty())
            {
                continue;
            }
            auto pos = line.find(sep);

            if(pos == std::string::npos)
            {
                continue;
            }

            std::string key = line.substr(0,pos);
            if(key.empty())
            {
                continue;
            }

            std::string value = line.substr(pos+sep.size());    //找到该行结束
            if(value.empty())
            {
                continue;
            }
            _dict.insert(std::make_pair(key,value));

        }

        in.close();
    }

public:
    Dict(const std::string &dict_path)
        : _dict_path(dict_path)
    {
        Load_Dict(_dict_path);
    }

    std::string Tranlate(std::string word)
    {
        if(word.empty())
        {
            return "NULL";
        }
        auto iter = _dict.find(word);
        if(iter == _dict.end())
        {
            return "NULL";
        }
        else
        {
            return iter->second;
        }
    }

    ~Dict() {}

private:
    std::unordered_map<std::string, std::string> _dict;
    std::string _dict_path;
};