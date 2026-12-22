#include <stdio.h>
#include <stdlib.h>

#define MAX 20

// ---------------- LINKED LIST (Graph Node) ----------------
typedef struct Node {
    int id;
    struct Node* next;
} Node;

typedef struct Graph {
    Node* head[MAX];
    int numVertices;
} Graph;


// ---------------- QUEUE (For BFS) ----------------
typedef struct {
    int items[MAX];
    int front, rear;
} Queue;


// ---------------- STACK (For Path Reverse) ----------------
typedef struct {
    int data[MAX];
    int top;
} Stack;


// ---------------- QUEUE FUNCTIONS ----------------
void initQueue(Queue* q)
{
    q->front = -1;
    q->rear = -1;
}

void enqueue(Queue* q, int value)
{
    if (q->front == -1)
        q->front = 0;

    q->items[++q->rear] = value;
}

int dequeue(Queue* q)
{
    int item = q->items[q->front];

    if (q->front >= q->rear)
        q->front = q->rear = -1;
    else
        q->front++;

    return item;
}


// ---------------- STACK FUNCTIONS ----------------
void initStack(Stack* s)
{
    s->top = -1;
}

void push(Stack* s, int value)
{
    s->data[++s->top] = value;
}

int pop(Stack* s)
{
    return s->data[s->top--];
}


// ---------------- GRAPH FUNCTIONS ----------------
Graph* createGraph(int vertices)
{
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->numVertices = vertices;

    for (int i = 0; i < vertices; i++)
        graph->head[i] = NULL;

    return graph;
}


void addLink(Graph* graph, int src, int dest)
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->id = dest;
    newNode->next = graph->head[src];
    graph->head[src] = newNode;

    // Undirected graph
    newNode = (Node*)malloc(sizeof(Node));
    newNode->id = src;
    newNode->next = graph->head[dest];
    graph->head[dest] = newNode;
}


// ---------------- DISPLAY GRAPH ----------------
void displayGraph(Graph* graph)
{
    printf("\n--- Satellite Network Graph ---\n");

    for (int i = 0; i < graph->numVertices; i++)
    {
        printf("Sat %d -> ", i);

        Node* temp = graph->head[i];

        while (temp)
        {
            printf("Sat %d ", temp->id);
            temp = temp->next;
        }

        printf("\n");
    }
}


// ---------------- BFS ROUTING ----------------
void bfsRouting(Graph* graph, int start, int end)
{
    int visited[MAX] = {0};
    int parent[MAX];

    for (int i = 0; i < MAX; i++)
        parent[i] = -1;

    Queue q;
    initQueue(&q);

    visited[start] = 1;
    enqueue(&q, start);

    while (q.front != -1)
    {
        int current = dequeue(&q);

        if (current == end)
            break;

        Node* temp = graph->head[current];

        while (temp)
        {
            if (!visited[temp->id])
            {
                visited[temp->id] = 1;
                parent[temp->id] = current;
                enqueue(&q, temp->id);
            }

            temp = temp->next;
        }
    }

    if (!visited[end])
    {
        printf("\nNo communication path exists!\n");
        return;
    }

    Stack s;
    initStack(&s);

    int curr = end;

    while (curr != -1)
    {
        push(&s, curr);
        curr = parent[curr];
    }

    printf("\nOptimal Path: ");

    while (s.top != -1)
    {
        printf("Sat %d", pop(&s));

        if (s.top != -1)
            printf(" -> ");
    }

    printf("\n");
}


// ---------------- MAIN PROGRAM ----------------
int main()
{
    int v, e;
    int src, dest;

    printf("----- Satellite Network Configuration -----\n");

    printf("Enter number of satellites: ");
    scanf("%d", &v);

    Graph* graph = createGraph(v);

    printf("Enter number of communication links: ");
    scanf("%d", &e);

    for (int i = 0; i < e; i++)
    {
        printf("Link %d (source destination): ", i + 1);
        scanf("%d %d", &src, &dest);

        addLink(graph, src, dest);
    }

    // Show graph
    displayGraph(graph);


    int start, end;

    printf("\nEnter source satellite: ");
    scanf("%d", &start);

    printf("Enter destination satellite: ");
    scanf("%d", &end);

    printf("\nRouting data packet...\n");

    bfsRouting(graph, start, end);


    // Telemetry Data Simulation
    int packets;

    printf("\n--- Telemetry Data Input ---\n");
    printf("How many packets to send? ");
    scanf("%d", &packets);

    for (int i = 0; i < packets; i++)
    {
        float temperature;

        printf("Packet %d Temperature (Celsius): ", 100 + i);
        scanf("%f", &temperature);

        if (temperature > 90)
        {
            printf(">> ALERT: Packet %d Critical Temperature %.2f C\n",
                   100 + i, temperature);
        }
        else
        {
            printf(">> Packet %d received safely.\n", 100 + i);
        }
    }

    return 0;
}