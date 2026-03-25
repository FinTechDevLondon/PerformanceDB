#ifndef MYFORMAT_H
#define MYFORMAT_H

#include <iterator>
#include <algorithm>
#include <string>
#include <stdexcept>
#include <iostream>

class myformat
{

    public:

    template<typename T>
    static std::string to_string(T arg);

    template<typename... Ts>
    static std::string format(std::string format_string, Ts... args);

    template<typename T, typename... Ts>
    static void format_internal(std::string& format_string, T arg, Ts... args);

/*
    template<typename T>
    static void format_internal(std::string& format_string, T arg)
    {
        format1(format_string, arg);
    }
*/

    static void format1(std::string& format_string, const std::string& arg);

    static void do_test();

    static void do_test_1();

};

#endif // MYFORMAT_H