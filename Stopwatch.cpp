#include "Stopwatch.h"

Stopwatch::Stopwatch()
{ 
    start();
};

void Stopwatch::start() 
{ 
    start_time = chrono::steady_clock::now();
};

long long Stopwatch::elapsed_milliseconds()
{
    auto end_time = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    return duration.count();
};

double Stopwatch::elapsed_seconds()
{
    auto end_time = std::chrono::steady_clock::now();
    // Use duration<double> to store the seconds with a floating-point 
    // representation
    std::chrono::duration<double> duration = end_time - start_time;
    return duration.count();
};
