#ifndef STACK_H
#define STACK_H

typedef void *StackInfotype;
typedef struct StackElement *StackAddress;

struct StackElement {
    StackInfotype info;
    StackAddress next;
};

struct Stack {
    StackAddress top;
};

// Membuat stack dalam keadaan kosong.
void CreateStack(Stack &stack);

// Menghapus seluruh elemen stack.
void DestroyStack(Stack &stack);

// Memeriksa apakah stack kosong.
bool IsStackEmpty(const Stack &stack);

// Membuat elemen stack baru.
StackAddress CreateStackElement(StackInfotype info);

// Menghapus elemen stack yang sudah dilepaskan.
void DestroyStackElement(StackAddress &stack_element);

// Mengambil data paling atas tanpa menghapusnya.
StackInfotype TopStack(const Stack &stack);

// Menambahkan elemen ke bagian atas stack.
void PushStack(Stack &stack, StackAddress stack_element);

// Menghapus elemen paling atas dari stack.
void PopStack(Stack &stack);

#endif
