#include <string>
#ifndef CPU_MONITOR_HPP
#define CPU_MONITOR_HPP

class CpuMonitor{
public:
    void displayCpuUsage();


private:
    long long getTotalCpuTime(const std::string& line);
    long long getTotalIdleTime(const std::string& line);
};

#endif