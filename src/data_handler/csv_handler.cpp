// *************************
// File   : csv_handler.cpp
// Author : Shahil Sharma
// *************************

#include "backtester/data_handler/base.hpp"
#include "backtester/core/market_event.hpp"

#include<fstream>
#include<sstream>
#include <iostream>

namespace backtester{

    // constructor
    DataHandler::DataHandler(const std::string &filepath){
        load_CSV(filepath);
        current_index = 0;
    }

    bool DataHandler::hasNext() const{
        return current_index < bars.size();
    }

    void DataHandler::streamNextEvent(std::queue<std::unique_ptr<Event>>& eventQueue){
        Bar b = bars[current_index++];
        eventQueue.push(std::make_unique<MarketEvent>(b));
    }

    void DataHandler::load_CSV(const std::string &filepath){
        std::ifstream file(filepath);
        if(!file.is_open()){
            std::cerr<<"error opening file "<<filepath<<std::endl;
        }

        std::string line;
        std::getline(file, line);

        while(std::getline(file,line)){
            if(line.empty())continue;

            std::stringstream ss(line);
            std::string token;
            Bar b;

            std::getline(ss, b.date, ',');
            std::getline(ss, token, ',');b.open = std::stod(token);
            std::getline(ss, token, ','); b.high = std::stod(token);
            std::getline(ss, token, ','); b.low = std::stod(token);
            std::getline(ss, token, ','); b.close = std::stod(token);
            std::getline(ss, token, ','); b.volume = std::stoll(token);

            bars.push_back(b);
        }
    }
}
