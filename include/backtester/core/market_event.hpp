// ***************************
// File   : market_events.hpp
// Author : Shahil Sharma
// ***************************

#pragma once
#include "backtester/core/events.hpp"
#include "backtester/data_handler/base.hpp"


namespace backtester {

    class MarketEvent : public Event{
    public:
        Bar bar;
        explicit MarketEvent(const Bar& b) : bar(b){};

        EventType getType() const override {
            return EventType::MARKET;
        }
    };
}