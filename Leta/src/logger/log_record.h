#ifndef LETA_SRC_LOGGER_LOGRECORD_H
#define LETA_SRC_LOGGER_LOGRECORD_H
#include<chrono>
#include<string_view>
#include<Leta/types.h>
#include<Leta/logger/log_level.h>
namespace Leta::detail{
    //封装日志各种信息的结构体
struct LogRecordView
{
    LogLevel::Level m_level=LogLevel::Level::LOG_LV_DEBUG;
    std::string_view m_loggerName;//日志名
    std::string_view m_message;//日志内容
    std::chrono::system_clock::time_point m_timestamp;//时间戳
    std::chrono::steady_clock::duration m_elapsed;//距离服务器开始的时间间隔
    u64 m_threadId=0;//线程ID
    u64 m_fiberId=0;//协程ID
    std::string_view m_threadName;//线程名
    std::string_view m_fileName;//文件名
    u32 m_line=0;//行号
};


}




#endif