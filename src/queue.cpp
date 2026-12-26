#include "queue.h"
#include "exception.h"

void CreateQueue(Queue &queue)
{
    queue.first = nullptr;
    queue.last = nullptr;
}

void DestroyQueue(Queue &queue)
{
    while (!IsQueueEmpty(queue))
    {
        QueueInfotype removed_info = nullptr;
        Dequeue(queue, removed_info);
    }
}

bool IsQueueEmpty(const Queue &queue)
{
    return queue.first == nullptr && queue.last == nullptr;
}

QueueAddress CreateQueueElement(QueueInfotype info)
{
    if (info == nullptr)
    {
        ThrowException("CreateQueueElement", "Data antrean tidak boleh kosong.");
    }

    QueueAddress new_element = new QueueElement;
    new_element->info = info;
    new_element->next = nullptr;

    return new_element;
}

void DestroyQueueElement(QueueAddress &element)
{
    delete element;
    element = nullptr;
}

void Enqueue(Queue &queue, QueueAddress element)
{
    if (element == nullptr)
    {
        ThrowException("Enqueue", "Elemen antrean tidak boleh kosong.");
    }

    element->next = nullptr;

    if (IsQueueEmpty(queue))
    {
        queue.first = element;
        queue.last = element;
    }
    else
    {
        queue.last->next = element;
        queue.last = element;
    }
}

QueueInfotype FrontQueue(const Queue &queue)
{
    if (IsQueueEmpty(queue))
    {
        ThrowException("FrontQueue", "Antrean masih kosong.");
    }

    return queue.first->info;
}

void Dequeue(Queue &queue, QueueInfotype &removed_info)
{
    if (IsQueueEmpty(queue))
    {
        ThrowException("Dequeue", "Tidak ada data yang dapat diambil dari antrean kosong.");
    }

    QueueAddress removed_element = queue.first;
    queue.first = removed_element->next;

    if (queue.first == nullptr)
    {
        queue.last = nullptr;
    }

    removed_info = removed_element->info;
    DestroyQueueElement(removed_element);
}
