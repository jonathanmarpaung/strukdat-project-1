#ifndef QUEUE_H
#define QUEUE_H

typedef void *QueueInfotype;
typedef struct QueueElement *QueueAddress;

struct QueueElement {
    QueueInfotype info;
    QueueAddress next;
};

struct Queue {
    QueueAddress first;
    QueueAddress last;
};

void CreateQueue(Queue &queue);
void DestroyQueue(Queue &queue);
bool IsQueueEmpty(const Queue &queue);
QueueAddress CreateQueueElement(QueueInfotype info);
void DestroyQueueElement(QueueAddress &element);
void Enqueue(Queue &queue, QueueAddress element);
QueueInfotype FrontQueue(const Queue &queue);
void Dequeue(Queue &queue, QueueInfotype &removed_info);

#endif
