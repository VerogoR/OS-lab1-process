#include <iostream>
#include <string>
#include <windows.h>
#include <fstream>
#include "Employee.h"

void startProcess(std::string cmdLine) {
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(STARTUPINFO));
    si.cb = sizeof(STARTUPINFO);

    if (!CreateProcessA(NULL, &cmdLine[0], NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
        std::cerr << "CreateProcess failed (" << GetLastError() << ")." << std::endl;
        return;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);

        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
}

int main() {
    std::string binFile;
    int count;

    std::cout << "Enter binary file name: ";
    std::cin >> binFile;
    std::cout << "Enter number of records: ";
    std::cin >> count;

        std::string creatorCmd = "Creator.exe " + binFile + " " + std::to_string(count);
    startProcess(creatorCmd);

        std::ifstream inBin(binFile, std::ios::binary);
    employee emp;
    std::cout << "\nBinary file content:\n";
    while (inBin.read(reinterpret_cast<char*>(&emp), sizeof(employee))) {
        std::cout << emp.num << " " << emp.name << " " << emp.hours << "\n";
    }
    inBin.close();

    std::string reportFile;
    double rate;
    std::cout << "\nEnter report file name: ";
    std::cin >> reportFile;
    std::cout << "Enter hourly rate: ";
    std::cin >> rate;

        std::string reporterCmd = "Reporter.exe " + binFile + " " + reportFile + " " + std::to_string(rate);
    startProcess(reporterCmd);

        std::ifstream inReport(reportFile);
    std::string line;
    std::cout << "\nReport content:\n";
    while (std::getline(inReport, line)) {
        std::cout << line << "\n";
    }
    inReport.close();

    return 0;
}