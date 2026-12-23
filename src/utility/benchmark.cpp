#include "benchmark.hpp"

std::chrono::time_point<std::chrono::high_resolution_clock> Benchmark::startTime;

void __stdcall Benchmark::start(std::string benchmarkName) {

    
#ifdef DEBUG_ENABLED
    
    Terminal::log("Benchmark is not accurate, no optimisation is enabled", LogType::WARNING);
#endif

    Terminal::log("Starting Benchmark: " + benchmarkName);

    startTime = std::chrono::high_resolution_clock::now();
}

void __stdcall Benchmark::stop() {

    const std::chrono::time_point<std::chrono::high_resolution_clock> 
        endTime = std::chrono::high_resolution_clock::now();

    const int timeTaken = 
        std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();

    Terminal::log("Ending Benchmark, Time Taken: " + Utils::toString(timeTaken) + " us");
}
