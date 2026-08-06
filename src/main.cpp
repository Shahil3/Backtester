#include "backtester/data_handler/base.hpp"
#include "backtester/core/market_event.hpp"
#include "backtester/strategy/moving_average.hpp"
#include "backtester/core/order_event.hpp"
#include "backtester/portfolio/portfolio.hpp"

#include <queue>
#include <memory>
#include <iostream>

int main(){
    std::string csv_filepath = "data/raw/AAPL.csv";
    backtester::DataHandler handler(csv_filepath);
    backtester::Portfolio portfolio(1000);

    std::queue<std::unique_ptr<backtester::Event>> eventQueue;
    backtester::MAStrategy strategy(2);

    while (handler.hasNext()) {
        // 1. Ask the data handler to push the next bar as an event
        handler.streamNextEvent(eventQueue);

        // 2. Drain the queue completely before asking for the next bar
        while (!eventQueue.empty()) {
            std::unique_ptr<backtester::Event> event = std::move(eventQueue.front());
            eventQueue.pop();

            switch (event->getType()) {
                case backtester::EventType::MARKET: {
                    auto* marketEvent = static_cast<backtester::MarketEvent*>(event.get());
                    strategy.onMarketEvent(*marketEvent, eventQueue);
                    break;
                }
                case backtester::EventType::SIGNAL: {
                    auto* signalEvent = static_cast<backtester::SignalEvent*>(event.get());
                    portfolio.onSignalEvent(*signalEvent, eventQueue);
                    std::cout << "Signal -> Order generated for " << signalEvent->symbol << "\n";
                    break;
                }
                case backtester::EventType::ORDER: {
                    auto* orderEvent = static_cast<backtester::OrderEvent*>(event.get());
                    std::cout << "Order placed: " << (orderEvent->side == backtester::Side::BUY ? "BUY " : "SELL ")
                               << orderEvent->quantity << " " << orderEvent->symbol << "\n";
                    break;
                }
                default:
                    break;
            }
        }
    }

    return 0;
}