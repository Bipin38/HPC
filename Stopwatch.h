#ifndef H_STOPWATCH
#define H_STOPWATCH

#include <iostream>
#include <chrono>
#include <thread> // Required for std::this_thread::sleep_for

    using namespace std;
    using namespace chrono;


class Stopwatch {

public:
    // Constructor starts the stopwatch automatically
    Stopwatch();
    void start();
    long long elapsed_milliseconds();
    double elapsed_seconds();

private:
//  std::chrono::steady_clock::time_point start_time;
    steady_clock::time_point start_time;

};

#endif  // H_STOPWATCH

