#include <iostream>
#include <fstream>
#include <string>
#include "Employee.h"

int main(int argc, char* argv[]) {
    if (argc < 3) {
        return 1;
    }

    std::string fileName = argv[1];
        int recordCount = std::stoi(argv[2]);

        std::ofstream outFile(fileName, std::ios::binary);
        if (!outFile) {
            std::cerr << "Error opening file for writing." << std::endl;
                return 1;
        }

    for (int i = 0; i < recordCount; ++i) {
        employee emp;
        std::cout << "Enter employee ID: ";
        std::cin >> emp.num;
        std::cout << "Enter name (max 10 chars): ";
        std::cin >> emp.name;
        std::cout << "Enter hours: ";
        std::cin >> emp.hours;

            outFile.write(reinterpret_cast<const char*>(&emp), sizeof(employee));
    }

    outFile.close();
        return 0;
}