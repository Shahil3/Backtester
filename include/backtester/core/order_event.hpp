// *************************
// File   : order_event.hpp
// Author : Shahil Sharma
// *************************

#pragma once
#include "backtester/core/events.hpp"
#include<string>

namespace backtester{
    enum class OrderType {MARKET};
    enum class Side {BUY, SELL};

    class OrderEvent : public Event{
    public:
        std::string symbol;
        OrderType orderType;
        int quantity;
        Side side;

        OrderEvent(const std::string& sym, OrderType type, int qt, Side side) : symbol(sym), orderType(type), quantity(qt), side(side){}

        EventType getType() const override {
            return EventType::ORDER;
        }
    };
}