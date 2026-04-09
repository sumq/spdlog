#include "business_logger_manager.h"

int main() {
    // 创建不同业务类型的日志管理器
    BusinessLoggerManager screen_logger("screen");
    BusinessLoggerManager keyboard_logger("keyboard");
    BusinessLoggerManager sound_logger("sound");
    BusinessLoggerManager desktop_logger("desktop");
    
    // 写入日志
    screen_logger.log_info("屏幕录制日志");
    keyboard_logger.log_info("键盘输入日志");
    sound_logger.log_info("音频播放日志");
    desktop_logger.log_info("桌面操作日志");
    
    return 0;
}