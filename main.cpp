
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <memory>
#include <algorithm>
#include <cctype>

#include <regex>

#include <stdexcept>


// it is permitted to initialize these objects directly
// use of the factory class is not mandatory

class DBData
{

    public:

    DBData()
    {
    }

    virtual
    ~DBData()
    {
    }

    public:

};

// could changes these for templates
class DBDataInt final : public DBData
{

    public:

    DBDataInt(const int data)
        : data{data}
    {
    }

    private:

    int data;
};

class DBDataDouble final : public DBData
{

    public:

    DBDataDouble(const double data)
        : data{data}
    {
    }

    private:

    double data;
};

class DBDataString final : public DBData
{

    public:

    DBDataString(const std::string data)
        : data{std::move(data)}
    {
    }

    private:

    std::string data;
};


class DBDataFactory
{

    public:

    static DBDataFactory& getFactory()
    {
        static DBDataFactory factory;
        return factory;
    }

    std::unique_ptr<DBData> create(const std::string& sType, const std::string& sValue)
    {
        if(sType == getIntToken())
        {
            regexValidateInt(sValue);

            int value{convertToInt(sValue)};

            std::unique_ptr<DBData> data{new DBDataInt(value)};
            return data;
        }
        else if(sType == getDoubleToken() || sType == getFloatToken())
        {
            regexValidateDouble(sValue);

            double value{convertToDouble(sValue)};

            std::unique_ptr<DBData> data{new DBDataDouble(value)};
            return data;
        }
        else if(sType == getStringToken())
        {
            regexValidateString(sValue);

            std::string value{convertToString(sValue)};
            
            std::unique_ptr<DBData> data{new DBDataString(value)};
            return data;
        }
        else
        {
            throw std::runtime_error("Invalid type token");
        }
    }

    private:

    DBDataFactory()
    {

    }

    static inline void regexValidateInt(const std::string& value)
    {
        std::regex r("^[+-]?[0-9]+$");
        if(!std::regex_match(value, r))
        {
            throw std::runtime_error("Invalid string format for integer type");
        }
    }

    static inline void regexValidateDouble(const std::string& value)
    {
        std::regex r("^[+-]?[0-9]+[.][0-9]*([e][+-]?[0-9]+)?$");
        if(!std::regex_match(value, r))
        {
            throw std::runtime_error("Invalid string format for floating point type");
        }
    }

    static inline void regexValidateString(const std::string& value)
    {
        std::regex r("^[[:print:]]*$");
        if(!std::regex_match(value, r))
        {
            throw std::runtime_error("Invalid string format for string type");
        }
    }

    static inline std::string convertToString(const std::string& value)
    {
        auto lambda = [](auto elem)
        {
            return std::isprint(elem);
        };

        if(!std::all_of(value.begin(), value.end(), lambda))
        {
            throw std::runtime_error("Invalid non-printable character");
        }

        return value;
    }
    
    static int convertToInt(const std::string& value)
    {
        std::size_t index;
        int converted_value{std::stoi(value, &index)};

        if(index != value.size())
        {
            throw std::runtime_error("Bad format input");
        }

        return converted_value;
    }

    static double convertToDouble(const std::string& value)
    {
        return std::stod(value);
    }
    
    static const std::string mStringToken;
    static const std::string mIntToken;
    static const std::string mFloatToken;
    static const std::string mDoubleToken;
    static std::string getStringToken() { return mStringToken; }
    static std::string getIntToken() { return mIntToken; }
    static std::string getFloatToken() { return mFloatToken; }
    static std::string getDoubleToken() { return mDoubleToken; }

};

const std::string DBDataFactory::mStringToken{"string"};
const std::string DBDataFactory::mIntToken{"int"};
const std::string DBDataFactory::mFloatToken{"float"};
const std::string DBDataFactory::mDoubleToken{"double"};



#include "dbtable.h"



int main()
{

    std::vector<std::string> tokens
    {
        "int", "42",
        "float", "3.14",
        "double", "3.14",
        "int", "2.8", // this is a failure
        "string", "hello world",
        "invalid", "anything"
    };

    DBDataFactory &f1{DBDataFactory::getFactory()};

    std::vector<std::unique_ptr<DBData>> vector_data;

    for(auto it{tokens.begin()}; ; )
    {
        std::string s1{*it};
        ++ it;

        std::cout << "s1=" << s1 << std::endl;

        if(it == tokens.end())
        {
            break;
        }

        std::string s2{*it};
        ++ it;

        std::unique_ptr<DBData> t(nullptr);
        try
        {
            t = f1.create(s1, s2);
            vector_data.push_back(std::move(t));
        }
        catch(const std::runtime_error& e)
        {
            const std::string acceptable_error("Invalid non-printable character");

            if(e.what() == acceptable_error)
            {
                std::cout << e.what() << std::endl;
            }
            else if(s2 == std::string("2.8"))
            {
                std::cout << e.what() << std::endl;
            }
            else if(e.what() == std::string("Invalid type token"))
            {
                std::cout << e.what() << std::endl;
            }
            else
            {
                throw;
            }
        }

        if(it == tokens.end()) break;
    }



    std::vector<std::string> table_creation_commands
    {
        "create table table1"
    };

    std::list<std::unique_ptr<DBTable>> dbtables;

    for(auto it: table_creation_commands)
    {
        std::unique_ptr<DBTable> table(DBTableFactory::getFactory().create(it));

        dbtables.insert(std::move(table));
    }




    return 0;
}