#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include "Employee.h"

int main(int argc, char* argv[]) {
    if (argc < 4) return 1;

    std::string binFile = argv[1];
        std::string reportFile = argv[2];
        double hourlyRate = std::stod(argv[3]);

        std::ifstream inFile(binFile, std::ios::binary);
        std::ofstream outFile(reportFile);

        if (!inFile || !outFile) return 1;

            outFile << "Report with bin file: \"" << binFile << "\"\n";
            outFile << "Employee id, name, working hours, salary\n";

            employee emp;
    while (inFile.read(reinterpret_cast<char*>(&emp), sizeof(employee))) {
        double salary = emp.hours * hourlyRate;
            outFile << emp.num << ", " << emp.name << ", " << emp.hours << ", " << salary << "\n";
    }

    inFile.close();
    outFile.close();
        return 0;
}