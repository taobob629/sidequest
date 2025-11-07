#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H

#include <string>
#include <mutex>

class DataManager {
private:
    static DataManager* instance;
    static std::mutex mutex;
    std::string bookingResult;

    DataManager() = default;

public:
    DataManager(const DataManager&) = delete;
    DataManager& operator=(const DataManager&) = delete;

    static DataManager* getInstance();

    void setBookingResult(const std::string& result);
    std::string getBookingResult() const;
};

#endif