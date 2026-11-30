#include<algorithm>
#include<array>
#include<cctype>
#include<string>
#include"Leta/macros.h"
#include"Leta/logger/log_level.h"


namespace Leta{
    //将日志等级宏转换成字符串eg:LOG_LV_OFF转换为"OFF"
std::string_view LogLevel::ToString(Level level)noexcept
{

switch(level)
{
//定义宏进行判断，成功返回对应的字面量
#define XX(name) case Level::LOG_LV_##name: return #name;
        XX(DEBUG)
        XX(INFO)
        XX(WARN)
        XX(ERROR)
        XX(FATAL)
        XX(OFF)
#undef XX
//取消该宏的定义，避免污染
}
return "UNKONOW";

}
//将对应的字符串(DEBUG,FATAL这些)转换成日志等级宏，也就是数字
LogLevel::Level LogLevel::FromString(std::string_view value)noexcept
{
std::array<char,6>normalized{};
ASSERT_RETVAL(value.size()<normalized.size(),Level::LOG_LV_INFO);
std::transform(value.begin(),value.end(),normalized.begin(),[](unsigned char character)
{
return static_cast<char>(std::toupper(character));
});
const std::string_view upper_value(normalized.data(),value.size());
#define XX(name) if(upper_value== #name) return Level::LOG_LV_##name;
        XX(DEBUG)
        XX(INFO)
        XX(WARN)
        XX(ERROR)
        XX(FATAL)
        XX(OFF)
#undef XX
return Level::LOG_LV_OFF;

}


}