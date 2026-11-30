#ifndef LETA_SRC_LOGGER_FORMATTER_H
#define LETA_SRC_LOGGER_FORMATTER_H
#include<memory>
#include<string>
#include<string_view>
#include<vector>
#include"buffer.h"
#include"buffer_config.h"
#include"logger/log_record.h"
namespace Leta::detail
{
    //
using FormattedRecordBuffer=InlineBuffer<FORMATTED_RECORD_INLINE_CAPACITY>;
class Formatter final
{
public:
class FormatItem
{
public:
virtual~FormatItem()=default;
virtual void format(const LogRecordView&record,FormattedRecordBuffer&output)const =0;

};

explicit Formatter(std::string_view pattern);
void format(const LogRecordView&record,FormattedRecordBuffer&output)const;
[[nodiscard]] const std::string& getPattern()const noexcept {return m_pattern;}
private:
int parse();
void addLiteral(std::string&literal);

std::string m_pattern;
std::vector<std::unique_ptr<FormatItem>>m_items;//在构造函数parse解析完pattern之后，pattern的每一个部分对应的item都存在这里
};



} // namespace Leta










#endif