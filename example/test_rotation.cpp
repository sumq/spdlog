#include "spdlog/spdlog.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include <iostream>
#include <sstream>

int main() {
    try {
        std::cout << "Starting log rotation test..." << std::endl;
        
        std::string filename = "logs/test_rotation.log";
        
        std::cout << "Creating rotating logger with: max_size=1024 bytes, max_files=3" << std::endl;
        auto logger = spdlog::rotating_logger_mt("test_rotation", filename, 1024, 3);
        logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] %v");
        logger->set_level(spdlog::level::trace);
        
        std::cout << "Writing lots of logs..." << std::endl;
        
        for (int i = 0; i < 1000; i++) {
            std::ostringstream oss;
            oss << "Test log message #" << i << " - ";
            for (int j = 0; j < 50; j++) {
                oss << "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
            }
            logger->info(oss.str());
            
            if (i % 100 == 0) {
                std::cout << "Wrote " << i << " messages..." << std::endl;
            }
        }
        
        logger->flush();
        spdlog::shutdown();
        
        std::cout << std::endl;
        std::cout << "Test completed!" << std::endl;
        std::cout << "Please check the logs/ directory to verify that:" << std::endl;
        std::cout << "1. Only 3 log files exist (test_rotation.log, test_rotation.1.log, test_rotation.2.log)" << std::endl;
        std::cout << "2. Each file is approximately 1KB in size" << std::endl;
        
    } catch (const spdlog::spdlog_ex& ex) {
        std::cerr << "Test failed: " << ex.what() << std::endl;
        return 1;
    }
    
    return 0;
}
