#include <iostream>
#include "MemoryMonitor.hpp"
#include "CpuMonitor.hpp"

int main(){
    std::cout << "Sentinel System Monitor v0.1" << std::endl;
    std::cout << "Intializing system monitoring..." << std::endl;
    std::cout << "---------------------------------" << std::endl;

    MemoryMonitor memoryMonitor;
    CpuMonitor cpuMonitor;

    memoryMonitor.displayMemoryUsage();
    cpuMonitor.displayCpuUsage();

    return 0;
}