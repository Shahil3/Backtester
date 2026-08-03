#include<deque>
#include<memory>
#include <queue>
#include "backtester/core/market_event.hpp"
#include "backtester/core/signal_event.hpp"

namespace backtester {
    class MAStrategy{
    public:
        explicit MAStrategy(int lookback) : lookbackPeriod(lookback), running_sum(0.0){}

        void onMarketEvent(const MarketEvent& event,std::queue<std::unique_ptr<Event>>& eventQueue){
            double close = event.bar.close;
            price_history.push_back(close);
            running_sum += close;

            if(price_history.size() < lookbackPeriod)return;

            if(price_history.size() > lookbackPeriod){
                running_sum -= (price_history.front());
                price_history.pop_front();
            }

            double average = running_sum / lookbackPeriod;

            if(close < average){
                eventQueue.push(std::make_unique<SignalEvent>("Symbol",Direction::LONG));
            }

        }
    private:
        int lookbackPeriod;
        std::deque<double>price_history;
        double running_sum;
    };
}