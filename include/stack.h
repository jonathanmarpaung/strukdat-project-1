#ifndef STACK_H
#define STACK_H

typedef void* StackInfotype;
typedef struct StackElement *StackAddress;

struct StackElement {
    StackInfotype info;
    StackAddress next;
};

struct Stack {
    StackAddress top;
};

/**
 * Initializes an empty stack.
 * I.S : stack is uninitialized or contains an arbitrary pointer.
 * F.S : stack is empty (stack.top == nullptr).
 */
void CreateStack(Stack &stack);

/**
 * Pops and deallocates all elements in the stack.
 * I.S : stack may be empty or contain one or more elements.
 * F.S : All stack elements are deallocated and stack is empty (stack.top == nullptr).
 */
void DestroyStack(Stack &stack);

/**
 * Checks whether the stack contains any elements.
 */
bool IsStackEmpty(const Stack &stack);

/**
 * Allocates and returns a new StackElement initialized with the given info pointer,
 * with next set to nullptr.
 */
StackAddress CreateStackElement(StackInfotype info);

/**
 * Deallocates a StackElement and resets its pointer to nullptr.
 * I.S : stack_element is a valid detached element or nullptr.
 * F.S : Memory allocated for stack_element is freed and stack_element is set to nullptr.
 */
void DestroyStackElement(StackAddress &stack_element);

/**
 * Returns the info pointer stored at the top of the stack without removing it.
 */
StackInfotype TopStack(const Stack &stack);

/**
 * Pushes a new stack element onto the top of the stack.
 * I.S : stack may be empty or contain existing elements; stack_element is a valid allocated element.
 * F.S : stack_element becomes the new top of the stack (stack.top == stack_element).
 */

void PushStack(Stack &stack, StackAddress stack_element);

/**
 * Removes and deallocates the top element from the stack.
 * I.S : stack is non-empty.
 * F.S : The former top element is removed and deallocated; stack.top points to the next element (or nullptr if empty).
 */
void PopStack(Stack &stack);

#endif // STACK_H