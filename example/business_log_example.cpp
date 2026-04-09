#include "spdlog/spdlog.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include <map>
#include <memory>
#include <string>

enum class BusinessType {
    RECORD_SCREEN,
    OPEN_DESKTOP,
    RECORD_KEYBOARD,
    RECORD_AUDIO
};

class BusinessLogger {
public:
    static BusinessLogger& instance() {
        static BusinessLogger logger;
        return logger;
    }

    void init() {
        create_logger(BusinessType::RECORD_SCREEN, "record_screen");
        create_logger(BusinessType::OPEN_DESKTOP, "open_desktop");
        create_logger(BusinessType::RECORD_KEYBOARD, "record_keyboard");
        create_logger(BusinessType::RECORD_AUDIO, "record_audio");
    }

    void log(BusinessType type, spdlog::level::level_enum level, const std::string& msg) {
        auto it = loggers_.find(type);
        if (it != loggers_.end()) {
            it->second->log(level, msg);
        }
    }

    void info(BusinessType type, const std::string& msg) {
        log(type, spdlog::level::info, msg);
    }

    void warn(BusinessType type, const std::string& msg) {
        log(type, spdlog::level::warn, msg);
    }

    void error(BusinessType type, const std::string& msg) {
        log(type, spdlog::level::err, msg);
    }

    void debug(BusinessType type, const std::string& msg) {
        log(type, spdlog::level::debug, msg);
    }

private:
    BusinessLogger() = default;
    ~BusinessLogger() {
        for (auto& pair : loggers_) {
            pair.second->flush();
        }
        spdlog::shutdown();
    }

    void create_logger(BusinessType type, const std::string& name) {
        std::string filename = "logs/business_" + name + ".log";
        auto logger = spdlog::rotating_logger_mt(name, filename, 30 * 1024 * 1024, 3);
        logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] [thread %t] %v");
        logger->set_level(spdlog::level::trace);
        loggers_[type] = logger;
    }

    std::map<BusinessType, std::shared_ptr<spdlog::logger>> loggers_;
};

int main() {
    try {
        BusinessLogger::instance().init();

        spdlog::info("Business logger initialized");

        BusinessLogger::instance().info(BusinessType::RECORD_SCREEN, "开始录制屏幕");
        BusinessLogger::instance().info(BusinessType::RECORD_SCREEN, "屏幕录制中...");
        BusinessLogger::instance().warn(BusinessType::RECORD_SCREEN, "磁盘空间不足");

        BusinessLogger::instance().info(BusinessType::OPEN_DESKTOP, "打开桌面");
        BusinessLogger::instance().debug(BusinessType::OPEN_DESKTOP, "桌面已连接");

        BusinessLogger::instance().info(BusinessType::RECORD_KEYBOARD, "开始录制键盘输入");
        BusinessLogger::instance().error(BusinessType::RECORD_KEYBOARD, "键盘录制失败");

        BusinessLogger::instance().info(BusinessType::RECORD_AUDIO, "开始录制声音");
        BusinessLogger::instance().info(BusinessType::RECORD_AUDIO, "音量: 80%");

        spdlog::info("All business logs written successfully");

    } catch (const spdlog::spdlog_ex& ex) {
        spdlog::error("Log initialization failed: {}", ex.what());
        return 1;
    }

    return 0;
}
