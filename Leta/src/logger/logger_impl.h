#ifndef LETA_SRC_LOGGER_LOGGER_IMPL_H
#define LETA_SRC_LOGGER_LOGGER_IMPL_H
#include<atomic>
#include<memory>
#include<shared_mutex>
#include<string>
#include<vector>
#include"Leta/logger/logger.h"
#include"formatter.h"
#include"log_record.h"

namespace Leta{

class Logger::Impl
{
public:
//会给formatter赋值，使用的默认parttern创建一个formatter
explicit Impl(std::string name);
[[nodiscard]]bool shouldLog(LogLevel::Level level)const noexcept;
void submit(const detail::LogRecordView&record)noexcept;
void setLevel(LogLevel::Level level)noexcept;
[[nodiscard]] LogLevel::Level getLevel()const noexcept;
[[nodiscard]] std::string_view getName()const noexcept;
void setFormatter(std::shared_ptr<const detail::Formatter>formatter);
[[nodiscard]]std::shared_ptr<const detail::Formatter>getFormatter()const noexcept;
void addAppender(AppenderPtr appender);
void removeAppender(const AppenderPtr&appender);
void clearAppenders();
void flush();
void sync();

void setRoot(const LoggerPtr&root)noexcept;
private:
std::string m_name;

std::atomic<LogLevel::Level>m_level{LogLevel::Level::LOG_LV_DEBUG};
//锁修饰，在shouldlog中要查看appender列表，未来如果有扩展网络appender，列表有可能动态变化，shouldlog是const，锁的开关就要mutable修饰
mutable std::shared_mutex m_mutex;
std::vector<AppenderPtr>m_appenders;
std::shared_ptr<const detail::Formatter>m_formatter;
LoggerPtr m_root;
};

namespace detail{


class LoggerAccess final
{

public:
static void Submit(Logger&logger,const LogRecordView&record)noexcept;
static void SetRoot(Logger&logger,const LoggerPtr&root)noexcept;
};


}





}


#endif

