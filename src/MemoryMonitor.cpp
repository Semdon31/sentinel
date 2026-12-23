#include "MemoryMonitor.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>

void MemoryMonitor::displayMemoryUsage(){
    std::ifstream file("/proc/meminfo"); //read meminfo file

    if(!file.is_open()){
        std::cerr << "Error: Unable to open /proc/meminfo";
        return;
    }

    std:: string line;
    long long totalMemory = 0;
    long long availableMemory = 0;

    while(std::getline(file, line)){
        std::istringstream stream(line);

        std::string label;
        long long value = 0;
        std::string unit;

        if(stream >> label >> value >> unit){
            if(label == "MemAvailable:"){
                availableMemory = value;
            }else if(label == "MemTotal:"){
                totalMemory = value;
            }
        }
    }

    if(totalMemory <= 0 || availableMemory < 0 || availableMemory > totalMemory){
        std::cerr << "Error: Invalid memory information";
        return;
    }

    long long usedMemory = totalMemory - availableMemory;

    double usagePercentage = (static_cast<double>(usedMemory)/totalMemory) * 100.0;

    std::cout << "Total RAM: " << totalMemory / 1024 << " MB\n";
    std::cout << "Available RAM: " << availableMemory / 1024 << " MB\n";
    std::cout << "Used RAM: " << usedMemory / 1024 << " MB\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "RAM Usage: " << usagePercentage << "%\n";
}