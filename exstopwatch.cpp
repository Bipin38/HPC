#include "Stopwatch.h"


int main() {
    // 1. Create a Stopwatch object (starts automatically)
    Stopwatch sw;

    std::cout << "Stopwatch started. Doing some work..." << std::endl;

    // 2. Simulate some work (e.g., a 2-second delay)
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // 3. Get and print the elapsed time
    long long ms = sw.elapsed_milliseconds();
    double seconds = sw.elapsed_seconds();
    
    std::cout << "Work finished." << std::endl;
    std::cout << "Elapsed time in milliseconds: " << ms << "ms" << std::endl;
    std::cout << "Elapsed time in seconds: " << seconds << "s" << std::endl;

    // 4. Restart the stopwatch and time another action
    sw.start(); 
    std::cout << "\nStopwatch restarted. Doing more work..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500)); 
    // 0.5 second delay
    std::cout << "More work finished." << std::endl;
    std::cout << "Elapsed time for second task: " << sw.elapsed_milliseconds()
              << "ms" << std::endl;

    return 0;
}
