#include "stack.h"
#include "exception.h"

void CreateStack(Stack &stack)
{
    stack.top = nullptr;
}

void DestroyStack(Stack &stack)
{
    while (!IsStackEmpty(stack))
    {
        PopStack(stack);
    }
}

bool IsStackEmpty(const Stack &stack)
{
    return stack.top == nullptr;
}

StackAddress CreateStackElement(StackInfotype info)
{
    StackAddress new_element = new StackElement;
    new_element->info = info;
    new_element->next = nullptr;

    return new_element;
}

void DestroyStackElement(StackAddress &stack_element)
{
    delete stack_element;
    stack_element = nullptr;
}

StackInfotype TopStack(const Stack &stack)
{
    if (IsStackEmpty(stack))
    {
        ThrowException("TopStack", "Tidak dapat mengambil data dari stack kosong.");
    }

    return stack.top->info;
}

void PushStack(Stack &stack, StackAddress stack_element)
{
    if (stack_element == nullptr)
    {
        ThrowException("PushStack", "Elemen stack tidak boleh kosong.");
    }

    stack_element->next = stack.top;
    stack.top = stack_element;
}

void PopStack(Stack &stack)
{
    if (IsStackEmpty(stack))
    {
        ThrowException("PopStack", "Tidak dapat menghapus data dari stack kosong.");
    }

    StackAddress removed_element = stack.top;
    stack.top = stack.top->next;
    DestroyStackElement(removed_element);
}
