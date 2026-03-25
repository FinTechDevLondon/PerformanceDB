#include <vector>
#include <list>
#include <map>
#include <memory>
#include <iostream>
#include <stdexcept>



class DBTable
{

    public:

    typedef std::size_t columnId_t;
    typedef std::size_t rowId_t;


    class DBColumn
    {
        public:

        DBColumn(const columnId_t id, const std::string& name, const bool nullable = true)
            : id(id)
            , name(name)
            , nullable{nullable}
        {
        }

        columnId_t id;
        std::string name;
        bool nullable;

    };

    class DBRow
    {
        public:

        DBRow(const rowId_t id, std::shared_ptr<std::list<std::shared_ptr<DBColumn>>> ref_to_columns)
            : id(id)
            , ref_to_columns(ref_to_columns)
        {
            // loop through all columns and check that null is ok
            for(auto &column_p : *ref_to_columns)
            {
                if(!column_p->nullable)
                {
                    std::string message(std::string("Error: DBRow::DBRow() column ") + column_p->name + std::string(" cannot be null!"));
                    throw std::runtime_error(message);
                }
            }

            // Note: should init the data here too, currently have not done this
            for(auto &column_p : *ref_to_columns)
            {
                //std::string name = column_p->name;
                const columnId_t id = column_p->id;
                try
                {
                    data.insert(id, std::shared_ptr());
                }
                catch() // what type to catch here
                {
                    // some error output, rethrow
                }
            }
        }
    /*
        template<typename T, Args... values>
        static void extract(std::string& name_out, T& value_out,
                            std::string& name_in, T& value_in,
                            Args... values)
        {
            name_out = name_in;
            value_out = value_in;
        }

        template<typename T, typename... Args>
        DBRow(const rowId_t id, std::shared_ptr<std::list<std::shared_ptr<DBColumn>>> ref_to_columns,
              Args... values)
        {
            // a function with an unknown number of arguments

            // the arguments are expected to be formatted like
            std::string name;
            T value;

            (extract(name, value, values), ...);
        }

        template<typename T, typename... Args>
        DBRow(const rowId_t id, std::shared_ptr<std::list<std::shared_ptr<DBColumn>>> ref_to_columns,
              const std::string &name, const T& value,
              Args... values)
        {
            // Note: I am searching the data here, not the columns

            auto lambda = [const &name] (auto &map_elem)
            {
                return map_elem.second->name == name;
            };

            const auto it{std::find_if(data.begin(), data.end(), lambda)};
            
            if(it != data.cend())
            {
                // it should never be possible to insert two columns with the same name
                // so a check for this is not required here

                //data.insert ???
            }
        }
    */

        template<typename T, typename... Args>
        DBRow(const rowId_t id, std::shared_ptr<std::list<std::shared_ptr<DBColumn>>> ref_to_columns,
              Args... values)
        {
            // a function with an unknown number of arguments

            initialize(values...);
        }

        template<typename T, typename Args...>
        void initialize(std::string name, const T& value, Args... values)
        {
            // the arguments are expected to be formatted like
            //std::string name;
            //T value;

            // inserting as if the map is std::string->shared_ptr<T> which it isn't
            data.insert({name, std::make_shared<DBData>(value)});

            if constexpr (sizeof...(values...) > 0)
            {
                initialize(values...)
            }
        }

        rowId_t id;
        std::shared_ptr<std::list<std::shared_ptr<DBColumn>>> ref_to_columns;

        // this used to be in the DBTable class
        std::map<columnId_t, std::shared_ptr<DBData>> data;
    };

    class AbstractDataElement;

    class DBData
    {
        public:

        columnId_t column_id;
        rowId_t row_id;

        std::shared_ptr<AbstractDataElement> data_element;

    };

    class AbstractDataElement
    {
        public:

        virtual ~AbstractDataElement() = 0;

    };

    DataElement::~DataElement() {}

    template<typename T>
    class DataElement<T> : public AbstractDataElement
    {
        public:

        DataElement(T data)
            : pdata(std::make_shared<T>(data))
        {
        }

        bool IsNull() const
        {
            return pdata == nullptr;
        }

        T& Get()
        {
            if(IsNull())
            {
                throw std::runtime_error("DataElement::Get() attempt to dereference null value");
            }

            return *pdata;
        }

        std::shared_ptr<T> pdata;
    };

    // use the template class DataElement<T> to compiler-construct
    // a set of 3 derived classes
    typedef DataElement<std::string> DBStringData;
    typedef DataElement<double> DBDoubleData;
    typedef DataElement<long long> DBLongIntegerData;

    static columnId_t generateColumnId()
    {
        static columnId_t next_id{0};

        columnId_t id = next_id;
        ++ next_id;

        return id;
    }

    static rowId_t generateRowId()
    {
        static rowId_t next_id{0};

        rowId_t id = next_id;
        ++ next_id;

        return id;
    }


    public:

    // should these functions be visitors

    void AddColumn(const std::string& name)
    {
        columnId_t id = generateColumnId();
        columns.push_back(std::make_shared(id, name));
        // but this isn't a different type of column
    }

    // remove column by column id
    void RemoveColumn(columnId_t column_id)
    {

    }

    // remove column by name
    void RemoveColumn(const std::string& column_name)
    {

    }

    // this will work if the database can contain null elements
    // in all the columns, otherwise the number of data provided
    // must match the number of rows
    // this could be done using ...
    void AddRow(const std::string& name, args ...)
    {

    }

    // add a row to a table which contains a single column,
    // or to the last column of a table containing multiple
    // columns
    template<typename T, typename... Args>
    void AddRow(const std::string& name, const T& value, Args... args)
    {
        // questions:
        // how to add to the second-to-last column, and others
        // do columns maintain order in the vector of columns,
        // if so why would the name be required for lookup
        // the name is required because the user may pass
        // the columns in ANY order
        // can args be null? it should be permitted

        // find the column name
        // get the column id
        // insert the data to the list of data
        columns.find_if(column name matches name)
        {
            do: ->push_back(DataElement<T>(value));
        }

        // does the compiler:
        // 1: ensure column names are not repeated? [no]
        // 2: ensure all column names are used? [no]
        // how can we enforce this?

        // create a pending row object?
        // insert all values into the pending row
        // only add the whole row to the DB if it passes checks for the existance of each column name
        // use a set to enforce the uniqueness of column names?
        // this implies the db data should be organized as a list of rows

    }

    template<typename... Args>
    void AddRow(Args... values)
    {
        try
        {
            std::shared_ptr<DBRow> new_row{std::make_shared(generateRowId(), columns, values)};
        }
        catch(const std::runtime_error &e) // TODO: change the error class
        {
            // do something - re throw after printing a warning?
            // note: this will not compile, need to write a function to print the errors using the template expansion
            std::cerr << "Error: DBTable::AddRow() unable to add row with values" << values << std::endl;
        }
    }

    // eg: Table::AddRow("id", 1, "name", "user", "phone number", 01234 567 890)
    template<typename... Args>
    void AddRow(Args... args)
    {
        AddRow(args...); // expand the args, one should slot into the consumer function, removing 2 values from the args list
    }

    std::shared_ptr<std::list<std::shared_ptr<DBColumn>>> columns;
    std::list<std::shared_ptr<DBRow>> rows;
    
    //std::list<std::shared_ptr<DBData>> data;

};


int main(int argc, char* argv[])
{


    vector<DBTable> tables;


    return 0;
}