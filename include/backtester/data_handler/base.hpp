// ***********************
// File   : base.hpp
// Author : Shahil Sharma
// ***********************

#pragma once
#include<string>
#include<vector>
#include <cstddef>
#include <queue>
#include <memory>
#include "backtester/core/events.hpp"

namespace backtester{

    struct Bar{
        std::string date;
        double open, high, low, close;
        long long volume;
    };

    class DataHandler{
    public:
        // constructor
        explicit DataHandler(const std::string &filepath);

        bool hasNext() const;
        void streamNextEvent(std::queue<std::unique_ptr<Event>>& eventQueue);

    
    private:
        std::vector<Bar>bars;
        size_t current_index;

        void load_CSV(const std::string &filenpath);

    };
}

