#pragma once
#include <chrono>
#include "utils.hpp"

// Domain struct

struct Benchmark {

    public:

        static void __stdcall start(std::string benchmarkName);
        static void __stdcall stop();

    private:

        static std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
};