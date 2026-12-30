#pragma once

#include <chrono>
#include <iostream>
#include <string>

class Stopwatch {
public:
    Stopwatch() {
        start_ = end_ = std::chrono::steady_clock::now();
        playing_ = false;
    }

    void start() {
        playing_ = true; 
        start_ = std::chrono::steady_clock::now(); 
    }

    void stop() {
        if (!playing_) return;

        playing_ = false;
        end_ = std::chrono::steady_clock::now();
    }

    void print(std::ostream& out, std::string str = "") {
        if (playing_) {
            std::cerr << "Stop clock before printing...\n";
            return;   // Don't output if timer is running...
        }

        out << str;

        auto duration = end_ - start_;
        bool just_print = false;

        auto hours = duration_cast<std::chrono::hours>(duration);  
        duration -= hours;
        if (hours.count() != 0) {
            just_print = true;
            out << hours.count() << "hrs ";
        } 

        auto minutes = duration_cast<std::chrono::minutes>(duration);  
        duration -= minutes;
        if (minutes.count() != 0 || just_print) {
            just_print = true;
            out << minutes.count() << "min ";
        } 

        auto seconds = duration_cast<std::chrono::seconds>(duration);  
        duration -= seconds;
        if (seconds.count() != 0 || just_print) {
            just_print = true;
            out << seconds.count() << "s ";
        } 

        auto milliseconds = duration_cast<std::chrono::milliseconds>(duration);
        if (milliseconds.count() != 0 || just_print) {
            just_print = true;
            out << milliseconds.count() << "ms ";
        } 

        out << '\n';
    }

    void printms(std::ostream& out) {
        auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_ - start_);
        out << elapsed_ms.count();
    }
    
    
private:
    std::chrono::steady_clock::time_point start_, end_;
    bool playing_ = false;
};
