#include "utils.h"

#include <climits>
#include <cctype>

bool StringToInt(std::string_view text, int &result)
{
    if (text.empty())
    {
        return false;
    }

    std::size_t index = 0;
    bool is_negative = false;

    if (text[index] == '-' || text[index] == '+')
    {
        is_negative = text[index] == '-';
        index++;
    }

    if (index == text.size())
    {
        return false;
    }

    unsigned int limit = is_negative
        ? static_cast<unsigned int>(INT_MAX) + 1U
        : static_cast<unsigned int>(INT_MAX);
    unsigned int value = 0;

    for (; index < text.size(); index++)
    {
        if (text[index] < '0' || text[index] > '9')
        {
            return false;
        }

        unsigned int digit = static_cast<unsigned int>(text[index] - '0');

        if (value > (limit - digit) / 10U)
        {
            return false;
        }

        value = value * 10U + digit;
    }

    if (is_negative)
    {
        if (value == static_cast<unsigned int>(INT_MAX) + 1U)
        {
            result = INT_MIN;
        }
        else
        {
            result = -static_cast<int>(value);
        }
    }
    else
    {
        result = static_cast<int>(value);
    }

    return true;
}

bool ContainsTextInsensitive(std::string_view text, std::string_view keyword)
{
    if (keyword.empty())
    {
        return true;
    }

    if (keyword.size() > text.size())
    {
        return false;
    }

    for (std::size_t start = 0; start <= text.size() - keyword.size(); start++)
    {
        bool is_match = true;

        for (std::size_t index = 0; index < keyword.size(); index++)
        {
            unsigned char text_char = static_cast<unsigned char>(text[start + index]);
            unsigned char key_char = static_cast<unsigned char>(keyword[index]);

            if (std::tolower(text_char) != std::tolower(key_char))
            {
                is_match = false;
                break;
            }
        }

        if (is_match)
        {
            return true;
        }
    }

    return false;
}

std::string TrimText(std::string_view text)
{
    std::size_t first = 0;
    std::size_t last = text.size();

    while (first < last && std::isspace(static_cast<unsigned char>(text[first])))
    {
        first++;
    }

    while (last > first && std::isspace(static_cast<unsigned char>(text[last - 1])))
    {
        last--;
    }

    return std::string(text.substr(first, last - first));
}
