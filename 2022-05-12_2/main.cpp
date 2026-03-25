
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <cctype>

#include <stdexcept>



class DBData
{

    public:


};

class DBDataInt : public DBData
{


    private:

    int data;
};

class DBDataString : public DBData
{


    private:

    std::string data;
};

class DBDataDouble : public DBData
{


    private:

    double data;
}


class Factory1
{

    public:




    static Factory1& getFactory()
    {
        static Factory1 factory;
        return factory;
    }

    DBData* create(const std::string_view sType, const std::string_view sValue)
    {
        if(sType == getIntToken())
        {
            if(isValidInt(sValue))
            {
                DBData *data{new DBDataInt(sValue)};
                return data;
            }
        }
        else if(sType == getDoubleToken())
        {
            if(isValidDouble(sValue))
            {
                DBData *data{new DBDataDouble(sValue)};
                return data;
            }
        }
        else if(sType == getStringToken())
        {
            if(isValidString(sValue))
            {
                DBData *data{new DBDataString(sValue)};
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

    static bool isValidString(const std::string_view& value)
    {
        auto lambda = [](auto elem)
        {
            return elem >= ' ' && elem <= '~';
        }
        return std::all_of(value.begin(), value.end(), lambda);
    }

    static bool isValidInt(const std::string_view& value)
    {
        return std::all_of(value.begin(), value.end(), [](auto elem){ return std::isdigit(elem); });
    }

    static bool isValidDouble(const std::string_view& value)
    {
        // a floating point number is represented in string format like this
        //
        // -3.14e+20
        //
        // <SIGN> [N1] [.] <N2> <[e] <SIGN2> [N3]>
        //
        // < ... > means optional
        // [ ... ] means mandatory
        //
        //  if the first character is "+" or "-" or a digit then ok
        //  if not the first character
        //      then an integer value must be seen

        bool first_char = true; // needed to check if symbol is "+" or "-" at start
        bool first_char_after_exponent_delimiter = false; // needed to check if symbol is "+" or "-" after "e"
        //bool has_pos = false;
        //bool has_neg = false;
        bool seen_period_delimiter = false;
        bool seen_exponent_delimiter = false;

        auto lambda = [&](auto elem)
        {
            if(elem == '+' || elem == '-')
            {
                if(!first_char && !first_char_after_exponent_delimiter)
                {
                    return false;
                }

            }
            else if(elem == 'e')
            {
                if(!seen_valid_number)
                {
                    return false;
                }
                first_char_after_exponent_delimiter = true;
                first_char = false;
            }
            else
            {
                first_char = false;
                first_char_after_exponent_delimiter = false;
            }
        }

        return std::all_of(value.begin(), value.end(), lambda);
    }


    static bool isValidDouble(const std::string_view& value)
    {
        std::size_t index{0};
        std::size_t max{value.size()};

        if(std::isdigit(value.at(index)))
        {
            ++ index;
            if(index < max)
            {
                // do nothing
            }
            else
            {
                return false; // a single digit is not a valid floating point number, nor is a single '+' or '-' character
            }

            // loop sucking up digits
            for(;;)
            {
                if(std::isdigit(value.at(index)))
                {
                    ++ index;
                    if(index < max)
                    {
                        continue;
                    }
                    else
                    {
                        return false; // seen only digits, this is an integer not floating point
                    }
                }
                else if(value.at(index) == '.')
                {
                    ++ index;
                    if(index < max)
                    {
                        break;
                    }
                    else
                    {
                        return true; // digits followed by '.' is a valid floating point number
                    }
                }
                else if(value.at(index) == 'e')
                {
                    // do something here
                }
                else
                {
                    return false; // bad character found
                }
            }

            // loop sucking up digits
            // since the decimal delimiter has been seen already, it cannot be seen again
            for(;;)
            {
                if(std::isdigit(value.at(index)))
                {
                    ++ index;
                    if(index < max)
                    {
                        continue;
                    }
                    else
                    {
                        return true; // seen digits followed by '.' and then 0 or more digits this is a valid floating point
                    }
                }
                else if(value.at(index) == 'e')
                {
                    // do something here
                }
                else
                {
                    return false; // bad character found
                }
            }
            

        }
        else if(value.at(index) == '-' || value.at(index) == '+')
        {
            // same as above, but one level indented
        }
        else
        {
            return false; // bad character found
        }

    /*
        if(std::isdigit(value.at(index))
        {
            if(index + 1 < max)
            {   
                ++ index;
            }
            else
            {
                return true; // a single 
            }
        }
        else
        {
            return false;
        }
    */

    }


    static inline std::string convertToString(const std::string& value) { return value; }
    
    static int convertToInt(const std::string& value)
    {
        return std::stoi(value);
    }

    static double convertToDouble(const std::string& value)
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


valid_double_test()
{

}


int main()
{

    // test double validation
    const std::map<std::string, bool> expected_results
    {
        "3.", true,
        "-3.", true,
        "+3.", true,
        "3", false,
        "-3", false,
        "-3.", true,
        "3.0", true,
        "3.e", false,
        "3e", false,
        "3e0", true,
        "3.e0", true,
        "3.0e+1", true,
        "3.0e-1", true,
        "3.14", true,
        "3.14e0", true,
        "3.14e+0", true,
        "3.14e-1", true
    };

    std::map<std::string, bool> actual_results;
    for(auto [key, value]: expected_results)
    {
        bool actual_value{Factory1::valid_double_test(key)};
        actual_results.insert(std::make_pair(key, actual_value));
    }

    std::asssert(actual_results == expected_results);

    // now check stod works
    for(auto [_, value]: actual_results)
    {
        std::stod(value);
    }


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