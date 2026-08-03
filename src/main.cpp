#include "backtester/data_handler/base.hpp"
#include "backtester/core/market_event.hpp"
#include "backtester/strategy/moving_average.hpp"

#include <queue>
#include <memory>
#include <iostream>

int main(){
    std::string csv_filepath = "data/raw/AAPL.csv";
    backtester::DataHandler handler(csv_filepath);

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
                    std::cout << "Processed bar for: " << marketEvent->bar.date
                              << " | Close: " << marketEvent->bar.close << "\n";
                    
                    strategy.onMarketEvent(*marketEvent, eventQueue);
                    break;
                }
                case backtester::EventType::SIGNAL: {
                    std::cout << "Buying Symbol" << std::endl;
                    break;
                }
                default:
                    break; // SIGNAL, ORDER, FILL not used yet
            }
        }
    }

    return 0;
}