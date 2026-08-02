// ***************************
// File   : signal_events.hpp
// Author : Shahil Sharma
// ***************************

#pragma once
#include "backtester/core/events.hpp"
#include<string>

namespace backtester {
    enum class Direction {LONG, SHORT, FLAT};

    class SignalEvent : public Event{
    public:
        std::string symbol;
        Direction direction;

        SignalEvent(const std::string& sym, Direction dir) : symbol(sym), direction(dir){}

        EventType getType() const override{
            return EventType::SIGNAL;
        }
    };

}