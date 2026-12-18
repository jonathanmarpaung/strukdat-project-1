#include "stack.h"

#include <stdexcept>

void CreateStack(Stack &stack) {
    stack.top = nullptr;
}

void DestroyStack(Stack &stack) {
    while (!IsStackEmpty(stack)) {
        PopStack(stack);
    }
}

bool IsStackEmpty(const Stack &stack) {
    return stack.top == nullptr;
}

StackAddress CreateStackElement(StackInfotype info) {
    StackAddress new_stack = new StackElement;

    new_stack->info = info;
    new_stack->next = nullptr;

    return new_stack;
}

void DestroyStackElement(StackAddress &stack_element) {
    delete stack_element;
    stack_element = nullptr;
}

StackInfotype TopStack(const Stack &stack) {
    if (IsStackEmpty(stack)) {
        throw std::runtime_error("[TopStack]: Cannot get top from an empty stack!");
    }

    return stack.top->info;
}

void PushStack(Stack &stack, StackAddress stack_element) {
    if (stack_element == nullptr) {
        throw std::invalid_argument("[PushStack]: Stack element cannot be nullptr!");
    }

    stack_element->next = stack.top;
    stack.top = stack_element;
}

void PopStack(Stack &stack) {
    if (IsStackEmpty(stack)) {
        throw std::runtime_error("[PopStack]: Cannot pop from an empty stack!");
    }

    StackAddress top_stack = stack.top;
    stack.top = stack.top->next;

    DestroyStackElement(top_stack);
}
