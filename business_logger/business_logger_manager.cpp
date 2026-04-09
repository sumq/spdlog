#include "business_logger_manager.h"
#include <filesystem>

BusinessLoggerManager::BusinessLoggerManager(const std::string& business_type) {
    // 创建 logs 目录
    std::filesystem::create_directories("build/logs");
    
    // 创建每日滚动日志
    std::string log_file = "build/logs/" + business_type + ".log";
    auto sink = std::make_shared<spdlog::sinks::daily_file_sink_mt>(log_file, 0, 0);
    logger_ = std::make_shared<spdlog::logger>(business_type, sink);
    logger_->set_level(spdlog::level::info);
}

void BusinessLoggerManager::log_info(const std::string& message) {
    logger_->info("通过业务类型标记写入: {}", message);
}

void BusinessLoggerManager::log_error(const std::string& message) {
    logger_->error("通过业务类型标记写入: {}", message);
}