#pragma once

#include <string>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/daily_file_sink.h>

class BusinessLoggerManager {
private:
    std::shared_ptr<spdlog::logger> logger_;
    
public:
    BusinessLoggerManager(const std::string& business_type);
    void log_info(const std::string& message);
    void log_error(const std::string& message);
};