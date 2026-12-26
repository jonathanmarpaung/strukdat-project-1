#include "exception.h"

#include <iostream>

void CreateExceptionStack(ExceptionStack &stack)
{
    stack.top = nullptr;
}

void DestroyExceptionStack(ExceptionStack &stack)
{
    ClearExceptionStack(stack);
}

bool IsExceptionStackEmpty(const ExceptionStack &stack)
{
    return stack.top == nullptr;
}

ExceptionAddress CreateExceptionElement(const ExceptionInfo &info)
{
    ExceptionAddress new_element = new ExceptionElement;
    new_element->info = info;
    new_element->next = nullptr;

    return new_element;
}

void DestroyExceptionElement(ExceptionAddress &element)
{
    delete element;
    element = nullptr;
}

void PushException(ExceptionStack &stack, ExceptionAddress element)
{
    if (element == nullptr)
    {
        ThrowException("PushException", "Elemen exception tidak boleh kosong.");
    }

    element->next = stack.top;
    stack.top = element;
}

ExceptionInfo TopException(const ExceptionStack &stack)
{
    if (IsExceptionStackEmpty(stack))
    {
        ThrowException("TopException", "Stack exception masih kosong.");
    }

    return stack.top->info;
}

void PopException(ExceptionStack &stack, ExceptionInfo &removed_info)
{
    if (IsExceptionStackEmpty(stack))
    {
        ThrowException("PopException", "Tidak ada exception yang dapat dihapus.");
    }

    ExceptionAddress removed_element = stack.top;
    stack.top = removed_element->next;
    removed_info = removed_element->info;

    DestroyExceptionElement(removed_element);
}

void ThrowException(std::string_view source, std::string_view message)
{
    throw ExceptionInfo{std::string(source), std::string(message)};
}

void HandleException(ExceptionStack &stack, const ExceptionInfo &error)
{
    PushException(stack, CreateExceptionElement(error));

    std::cout << '\n';
    std::cout << "╭────────────────────── KESALAHAN ──────────────────────╮\n";
    std::cout << "│ Sumber : " << error.source << '\n';
    std::cout << "│ Pesan  : " << error.message << '\n';
    std::cout << "╰──────────────────────────────────────────────────────╯\n";
}

void DisplayExceptionStack(const ExceptionStack &stack)
{
    if (IsExceptionStackEmpty(stack))
    {
        std::cout << "Belum ada catatan kesalahan.\n";
        return;
    }

    int number = 1;
    ExceptionAddress current = stack.top;

    while (current != nullptr)
    {
        std::cout << number++ << ". [" << current->info.source << "] "
                  << current->info.message << '\n';
        current = current->next;
    }
}

void ClearExceptionStack(ExceptionStack &stack)
{
    while (!IsExceptionStackEmpty(stack))
    {
        ExceptionInfo removed_info;
        PopException(stack, removed_info);
    }
}
