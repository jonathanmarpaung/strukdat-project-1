#ifndef EXCEPTION_H
#define EXCEPTION_H

#include <string>
#include <string_view>

typedef struct ExceptionElement *ExceptionAddress;

struct ExceptionInfo {
    std::string source;
    std::string message;
};

struct ExceptionElement {
    ExceptionInfo info;
    ExceptionAddress next;
};

struct ExceptionStack {
    ExceptionAddress top;
};

void CreateExceptionStack(ExceptionStack &stack);
void DestroyExceptionStack(ExceptionStack &stack);
bool IsExceptionStackEmpty(const ExceptionStack &stack);
ExceptionAddress CreateExceptionElement(const ExceptionInfo &info);
void DestroyExceptionElement(ExceptionAddress &element);
void PushException(ExceptionStack &stack, ExceptionAddress element);
ExceptionInfo TopException(const ExceptionStack &stack);
void PopException(ExceptionStack &stack, ExceptionInfo &removed_info);
void ThrowException(std::string_view source, std::string_view message);
void HandleException(ExceptionStack &stack, const ExceptionInfo &error);
void DisplayExceptionStack(const ExceptionStack &stack);
void ClearExceptionStack(ExceptionStack &stack);

#endif
