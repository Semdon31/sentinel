#include "CpuMonitor.hpp"
#include "ReadFile.hpp"

#include<sstream>
#include<iostream>
#include<string>
#include<fstream>
#include<chrono>
#include<thread>
#include<iomanip>
#include<stdexcept>

std::string ReadFile::rFile(){
    std::ifstream file("/proc/stat");

    std::string line;

    if(!file.is_open()){
        throw std::runtime_error("Error: Unable to oepn /proc/stat.\n");
    }

    if(!std::getline(file, line)){
        throw std::runtime_error("Error: Unable to read /proc/stat.\n");
    }

    return line;
}

void CpuMonitor::displayCpuUsage(){

    long long changeInIdleTime = -1;
    long long changeInCpuTime = -1;

    ReadFile readFile;

    std::string firstRead = readFile.rFile();
    long long firstIdleTime = CpuMonitor::getTotalIdleTime(firstRead);
    long long firstCpuTime = CpuMonitor::getTotalCpuTime(firstRead);
    
    std::this_thread::sleep_for(std::chrono::seconds(1));

    std::string secondRead = readFile.rFile();
    long long secondIdleTime = CpuMonitor::getTotalIdleTime(secondRead);
    long long secondCpuTime = CpuMonitor::getTotalCpuTime(secondRead);

    if((secondIdleTime - firstIdleTime) > 0){
        changeInIdleTime = secondIdleTime - firstIdleTime;
    }else{
        throw std::runtime_error("Error: Invalid idle time.\n");
    }
    if((secondCpuTime - firstCpuTime) > 0){
        changeInCpuTime = secondCpuTime - firstCpuTime;
    }else{
        throw std::runtime_error("Error: Invalid CPU time.\n");
    }
    
    double cpuUsage = (1.0 - static_cast<double>(changeInIdleTime) / changeInCpuTime) * 100.0;

    std::cout << std::fixed << std::setprecision(2)
          << "CPU Usage: " << cpuUsage << "%\n";

}

long long CpuMonitor::getTotalCpuTime(const std::string& line){
    std::istringstream s(line);
    std::string label;

    long long user = 0, nice = 0, system = 0, idle = 0, iowait = 0;
    long long irq = 0, softirq = 0, steal = 0;

    if(!(s >> label >> user >> nice >> system >> idle
           >> iowait >> irq >> softirq >> steal)){
            std::cerr << "Error: Invalid CPU statistics\n";
            return -1;
           }

    long long totalCpuTime = user + nice + system + idle + iowait + 
                            irq + softirq + steal;

    return totalCpuTime;
}

long long CpuMonitor::getTotalIdleTime(const std::string& line){
    std::istringstream s(line);
    std::string label;
    long long user = 0, nice = 0, system = 0, idle = 0, iowait = 0;

    if(!(s >> label >> user >> nice >> system >> idle >> iowait)){
        std::cerr << "Error: Invalid CPU statistics\n";
        return -1;
    }

    long long totalIdleTime = iowait + idle;

    return totalIdleTime;
}