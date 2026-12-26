#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <string_view>

bool StringToInt(std::string_view text, int &result);
bool ContainsTextInsensitive(std::string_view text, std::string_view keyword);
std::string TrimText(std::string_view text);

#endif
