#ifndef LETA_INCLUDE_LEATA_LOGGER_APPENDER_H
#define LETA_INCLUDE_LEATA_LOGGER_APPENDER_H
#include<memory>
#include<string>
#include"Leta/export.h"
#include"Leta/logger/log_level.h"
namespace Leta{
namespace detail{
    class AppenderAccess;
}
//给外部暴露的接口,加上了API标记，和export.h中的宏，可以实现向外部导出可见的接口，用来给外部调用内部的方法（但是
//生产还是隐藏，交给工厂）Appender设计是用来封装方法，实现日志的刷盘，打印，发送网络等功能的，本身不装缓冲区
class LETA_API Appender final
{
public:
class Impl;
~Appender()=default;
Appender(const Appender&)=delete;
Appender(Appender&&)=delete;
Appender&operator=(const Appender&)=delete;
Appender&operator=(Appender&&)=delete;
//设置/获取日志等级
void setLevel(LogLevel::Level level)noexcept;
[[nodiscard]]LogLevel::Level getLevel()const noexcept;
void flush();
void sync();



private:
explicit Appender(std::unique_ptr<Impl>impl)noexcept;
std::unique_ptr<Impl>m_impl;
friend class detail::AppenderAccess;
};

using AppenderPtr=std::shared_ptr<Appender>;
[[nodiscard]] LETA_API AppenderPtr MakeStdoutAppender();
[[nodiscard]] LETA_API AppenderPtr MakeFileAppender(std::string file_name);
}



#endif