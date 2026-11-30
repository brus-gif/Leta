#ifndef LETA_SRC_LOGGER_APPENDER_H
#define LETA_SRC_LOGGER_APPENDER_H
#include"Leta/logger/appender.h"
#include<atomic>
#include<mutex>
#include<cstdio>
#include<string_view>


namespace Leta{
    //按照一般的impl模式，他应该写在cpp，只为appender类提供内部实现，避免被其他文件include
    //但这里的头文件只是为了声明一个impl虚接口，目的是做出更多impl，给继承Appender的每个不同类型的Appender提供不同的内部实现
class Appender::Impl
{
public:
virtual ~Impl()=default;
void append(LogLevel::Level level,std::string_view formatted_reocred)noexcept;
void setLevel(LogLevel::Level level)noexcept;
[[nodiscard]]LogLevel::Level getLevel()const noexcept;
void flush();
void sync();
//这里再次底层封装而不是直接将public的设置为纯虚是为了让上面的函数负责日志级别判断，锁的逻辑，异常处理，调用下层函数
//下面的函数负责真实的功能，希望做到功能划分，避免后面子类重写还要做大量的检验判断
protected:
virtual void writeUnlocked(std::string_view formatted_record)noexcept=0;
virtual void flushUnlocked()noexcept=0;
virtual void syncUnlocked()noexcept=0;

std::mutex m_mutex;
private:
std::atomic<LogLevel::Level>m_level{LogLevel::Level::LOG_LV_DEBUG};

};

namespace detail{
    //负责封装内部impl接口，作为工厂，给对外的接口提供接口，因为只有他能创建Appender对象。工厂隐藏不对外暴露，
    //避免外部看到工厂内部的情况。不加API,写在detail不保证稳定（后续可能加新的产物）
class AppenderAccess final{
public:
[[nodiscard]] static AppenderPtr MakeStdoutAppender();
[[nodiscard]] static AppenderPtr MakeFileAppender(std::string file_name);
static void Append (const AppenderPtr& appender,LogLevel::Level level,std::string_view formatted_record)noexcept;
};

}

}

#endif
