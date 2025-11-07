#include "data_manager.h"

DataManager* DataManager::instance = nullptr;
std::mutex DataManager::mutex;

DataManager* DataManager::getInstance() {
    std::lock_guard<std::mutex> lock(mutex);
    if (instance == nullptr) {
        instance = new DataManager();
    }
    return instance;
}

void DataManager::setBookingResult(const std::string& result) {
    bookingResult = result;
}

std::string DataManager::getBookingResult() const {
    return bookingResult;
}