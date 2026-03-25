#include <memory>
#include <map>
#include <string>

class ThingBase
{

};

template<typename T>
class Thing : public ThingBase
{
    public:

    Thing(T data)
        : data(data)
    {

    }

    T data;
};

std::map<std::string, std::shared_ptr<ThingBase>> the_map;

/*
template<typename T, typename... Args>
static void extract(std::string& name_out, T& value_out,
                    std::string& name_in, T& value_in,
                    Args... values)
{
    name_out = name_in;
    value_out = value_in;
}

template<typename T, typename... Args>
void test_function(Args... args)
{

    // expect arguments in pairs like this
    std::string name;
    T value;

    (extract(name, value, args), ...);

    the_map.insert(name, std::make_shared(Thing<T>(value)));
}
*/

template<typename T, typename... Args>
void test_function(const std::string& name, const T& value, Args... values)
{
    the_map.insert({name, std::make_shared<Thing<T>>(value)});

    if constexpr(sizeof...(values) > 0)
    {
        test_function(values...);
    }
}

int main()
{

    test_function("argument 1", 1, "argument 2", 2, "argument 3", 3);
    test_function("argument 1", 1, "argument 2", 2, "argument 3", "three");

    return 0;
}