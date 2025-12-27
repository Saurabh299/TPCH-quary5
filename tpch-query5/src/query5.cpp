#include "include/query5.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <thread>
#include <mutex>
#include <algorithm>
#include<string>
#include<map>
#include<vector>
#include "incclude/csv.hpp"
using namespace std;
using namespace csv;


// Function to parse command line arguments
bool parseArgs(int argc, char* argv[], std::string& r_name, std::string& start_date, std::string& end_date, int& num_threads, std::string& table_path, std::string& result_path) {
    // TODO: Implement command line argument parsing
    // Example: --r_name ASIA --start_date 1994-01-01 --end_date 1995-01-01 --threads 4 --table_path /path/to/tables --result_path /path/to/results
    for (int i = 1; i < argc; i++) {
        string arg = argv[i];
        if (arg == "--r_name" && i + 1 < argc) r_name = argv[++i];
        else if (arg == "--start_date" && i + 1 < argc) start_date = argv[++i];
        else if (arg == "--end_date" && i + 1 < argc) end_date = argv[++i];
        else if (arg == "--threads" && i + 1 < argc) num_threads = stoi(argv[++i]);
        else if (arg == "--table_path" && i + 1 < argc) table_path = argv[++i];
        else if (arg == "--result_path" && i + 1 < argc) result_path = argv[++i];
    }
    return !(r_name.empty() || start_date.empty() || end_date.empty() || num_threads <= 0 ||
             table_path.empty() || result_path.empty());

}

// Function to read TPCH data from the specified paths
bool readTPCHData(const std::string& table_path, std::vector<std::map<std::string, std::string>>& customer_data, std::vector<std::map<std::string, std::string>>& orders_data, std::vector<std::map<std::string, std::string>>& lineitem_data, std::vector<std::map<std::string, std::string>>& supplier_data, std::vector<std::map<std::string, std::string>>& nation_data, std::vector<std::map<std::string, std::string>>& region_data) {
    // TODO: Implement reading TPCH data from files
    CSVReader reader(table_path + "/customer.tbl", CSVFormat().delimiter('|'));
        for (CSVRow& row : reader) {
            map<string,string> record;
            record["c_custkey"]   = row[0].get<>();
            record["c_nationkey"] = row[3].get<>();  
            customer_data.push_back(record);
        }

    return false;
}

// Function to execute TPCH Query 5 using multithreading
bool executeQuery5(const std::string& r_name, const std::string& start_date, const std::string& end_date, int num_threads, const std::vector<std::map<std::string, std::string>>& customer_data, const std::vector<std::map<std::string, std::string>>& orders_data, const std::vector<std::map<std::string, std::string>>& lineitem_data, const std::vector<std::map<std::string, std::string>>& supplier_data, const std::vector<std::map<std::string, std::string>>& nation_data, const std::vector<std::map<std::string, std::string>>& region_data, std::map<std::string, double>& results) {
    // TODO: Implement TPCH Query 5 using multithreading
    int chunk=order_data.size()/num_threads;
    for(int i=0;i<num_threads;i++){
        int start=i*chunk;
        int end=(i==num_threads-1)? orders_data.size():(i+1)*chunk;
        threads.emplace_back(works,start,end,r_name,start_date,end_date,ref(customer_data), reef(order_data),ref(supplier_data),ref(nation_data),ref(results));
    }
    for(auto& t:threads)
    t.join();


    return true;
}

// Function to output results to the specified path
bool outputResults(const std::string& result_path, const std::map<std::string, double>& results) {
    // TODO: Implement outputting results to a file
      ofstream out(result_path);
    if (!out.is_open()) return false;

    for (const auto& kv : results) {
        out << kv.first << " | " << kv.second << "\n";
    }
    return true;
}
 