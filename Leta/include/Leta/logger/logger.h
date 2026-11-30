#ifndef LETA_INCLUDE_LETA_LOGGER_H
#define LETA_INCLUDE_LETA_LOGGER_H
#include<memory>
#include<string>
#include<string_view>
#include<Leta/export.h>
#include"Leta/logger/appender.h"
#include"Leta/logger/log_level.h"

namespace Leta{

namespace detail{
    class LoggerAccess;
}

class LETA_API Logger final
{
public:
class Impl;
explicit Logger(std::string name ="root");
~Logger();
Logger(const Logger&)=delete;
Logger&operator=(const Logger&)=delete;
Logger(Logger&&)=delete;
Logger&operator=(Logger&&)=delete;
void setLevel(LogLevel::Level level)noexcept;
[[nodiscard]] bool shouldlog(LogLevel::Level level)const noexcept;
[[nodiscard]] std::string_view getName()const noexcept;//得到日志名，就是底层的impl的名字
[[nodiscard]] LogLevel::Level getLevel()const noexcept;//获取日志等级
void setFormatter(std::string_view pattern);//设置日志输出格式
[[nodiscard]] std::string getFormatterPattern()const;//获取日志格式
void addAppender(AppenderPtr appender);
void removeAppender(const AppenderPtr&appender);//移除一个Appender日志追加器
void clearAppenders();//清除所有日志追加器
void flush();//刷到内核缓冲区
void sync();//刷到磁盘
private:
std::unique_ptr<Impl>m_impl;
friend class detail::LoggerAccess;

};

using LoggerPtr=std::shared_ptr<Logger>;
[[nodiscard]] LETA_API LoggerPtr GetRootLogger();
[[nodiscard]] LETA_API LoggerPtr GetLogger(std::string_view name);

}

#endif