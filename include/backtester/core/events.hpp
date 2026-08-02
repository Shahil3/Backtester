// ***********************
// File   : events.hpp
// Author : Shahil Sharma
// ***********************

#pragma once
#include<string>

namespace backtester{
    enum class EventType{ MARKET, SIGNAL, ORDER, FILL};

    class Event{
    public:
        virtual ~Event() = default;
        virtual EventType getType() const = 0;
    };
}
