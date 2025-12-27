#include "csv.hpp"
#include <iostream>

int main() {
    simplecsv::CSVReader reader("customer.tbl", '|');

    simplecsv::CSVRow row({});
    while (reader.readRow(row)) {
        std::cout << "First column: " << row[0] << "\n";
    }
}