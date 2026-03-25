
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <cctype>

#include <stdexcept>


class Factory1
{

    public:




    static Factory1& getFactory()
    {
        static Factory1 factory;
        return factory;
    }

    // does not compile: cannot deduce T*, the type deduction must occur before this function is called
    template<typename T>
    T* create(const std::string_view sType, const std::string_view sValue)
    {
        if(sType == getIntToken())
        {

        }
        else if(sType == getDoubleToken())
        {

        }
        else if(sType == getStringToken())
        {
            if(isValidString(sValue))
            {
                std::string value{convertToString(std::string(sValue))};
            }
        }
        else
        {
            throw std::runtime_error("Invalid type token");
        }
    }

    private:

    Factory1()
    {

    }

    bool isValidString(const std::string_view& value)
    {
        return std::all_of(value.begin(), value.end(), [](auto elem){ return std::isdigit(elem); });
    }

    inline std::string convertToString(const std::string& value) { return value; }
    
    int convertToInt(const std::string& value)
    {
        return std::stoi(value);
    }

    double convertToDouble(const std::string& value)
    {
        return std::stod(value);
    }
    
    static const std::string mStringToken;
    static const std::string mIntToken;
    static const std::string mDoubleToken;
    static std::string getStringToken() { return mStringToken; }
    static std::string getIntToken() { return mIntToken; }
    static std::string getDoubleToken() { return mDoubleToken; }

};

const std::string Factory1::mStringToken{"string"};
const std::string Factory1::mIntToken{"int"};
const std::string Factory1::mDoubleToken{"float"};


int main()
{

    std::vector<std::string> tokens
    {
        "int", "42",
        "double", "3.14",
        "int", "2.8", // this is a failure
        "string", "hello world",
        "invalid", "anything"
    };

    Factory1 &f1{Factory1::getFactory()};

    std::vector<void*> vector_void;

    for(auto it{tokens.begin()}; ; )
    {
        std::string s1{*it};
        ++ it;
        std::string s2{*it};
        ++ it;

        void* t = nullptr;
        t = (void*) f1.create(std::string_view(s1), std::string_view(s2));

        vector_void.push_back(t);

        if(it == tokens.end()) break;
    }





    return 0;
}