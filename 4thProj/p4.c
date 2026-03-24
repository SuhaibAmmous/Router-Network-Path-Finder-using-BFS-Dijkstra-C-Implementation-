#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define MAX_ROUTERS 100
#define INFINITY INT_MAX
/*

4th project => Grapghs and heaps
*/

typedef struct {
    char routers[MAX_ROUTERS];
    int adjacencyMatrix[MAX_ROUTERS][MAX_ROUTERS];//2D-array
    int routerCount; // number of unique routers in graph->routers =[] array
} Graph;

// Node structure for Queue "Mjad Library "
struct node;
typedef struct node *Node;
struct node {
    Node next;
    int data;
};
typedef Node Queue;

// Function Prototypes for Graph :
void initializeGraph(Graph *);
void loadRouters(Graph *graph, const char *);
int getRouterIndex(Graph *, char );

//Function prototypes for BFS :
void bfs(Graph *graph, int , int );
void printPath_BFS(Graph *, int [], int , int []) ;



// Function Prototypes for Queue :
Queue createQueue();
int isEmpty(Queue Q);
void printQueue(Queue Q);
void enqueue(Queue Q, int num);
void dequeue(Queue Q);
void deleteQueue(Queue Q);
Node createNode(int data);


// min heap node struct
struct MinHeapNode {
    int routerIndex;
    int cost;
};

// MinHeap structure contain :array of structure (nodes) and real size
struct MinHeap {
    int size;
    struct MinHeapNode nodes[MAX_ROUTERS];//array of structs
};
//Function prototypes for min Heap:
void insertMinHeap(struct MinHeap *, int , int );
void Heapify_AfterInsrt(struct MinHeap *, int ) ;
void Heapify_AfterDequeue(struct MinHeap *, int ) ;
struct MinHeapNode Heapify_Dequeue(struct MinHeap *) ;



//Function prototypes for Dijkstra :
void dijkstra(Graph *, int , int ) ;
void printPath_Dijkstra(Graph *, int [], int , int []) ;
// -----------------------------*******************----------Main Function-------********************-------------------//
int main() {
    Graph graph;
    initializeGraph(&graph);

    int choice;
    char src;
    char dest;

    do {
        printf("\nMenu:\n");
        printf("1. Load routers\n");
        printf("2. Enter source router\n");
        printf("3. Enter destination router and calculate shortest path\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                loadRouters(&graph, "routers.txt");
                printf("Routers  are loaded \n");
                break;
            case 2:
                printf("Enter the source router: ");
                scanf(" %c", &src);
                break;
            case 3:
                printf("Enter the destination router: ");
                scanf(" %c", &dest);

                int srcIndex = getRouterIndex(&graph, src);
                int destIndex = getRouterIndex(&graph, dest);

                if (srcIndex == -1 || destIndex == -1) {
                    printf("Invalid source , destination.\n");
                }
                else {

                    dijkstra(&graph, srcIndex, destIndex);
                    bfs(&graph, srcIndex, destIndex);
                }
                break;

            case 4:
                printf("out of program \n");
                break;
            default:
                printf("Invalid choice!!!\n");
        }
    } while (choice != 4);

    return 0;
}

// -----------------------------Graph Functions -------------------//

void initializeGraph(Graph *graph) {
    graph->routerCount = 0;
    for (int i = 0; i < MAX_ROUTERS; i++) {
        for (int j = 0; j < MAX_ROUTERS; j++) {
            if (i == j) {
        graph->adjacencyMatrix[i][j] = 0;
          }
     else {
    graph->adjacencyMatrix[i][j] = INFINITY;
        }

        }
    }
}

void loadRouters(Graph *graph, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("can not open file 404 !\n");
        return;
    }

    char from, to;
    int latency;
    while (fscanf(file, " %c-%c-%d", &from, &to, &latency) == 3) {

        int srcIndex = strchr(graph->routers, from) - graph->routers;

        int destIndex = strchr(graph->routers, to) - graph->routers;

        if (srcIndex < 0) {
            graph->routers[graph->routerCount++] = from;
            srcIndex = graph->routerCount - 1;
        }
        if (destIndex < 0) {
            graph->routers[graph->routerCount++] = to;
            destIndex = graph->routerCount - 1;
        }

        graph->adjacencyMatrix[srcIndex][destIndex] = latency;
        graph->adjacencyMatrix[destIndex][srcIndex] = latency;
    }
    fclose(file);
}

int getRouterIndex(Graph *graph, char router) {
    for (int i = 0; i < graph->routerCount; i++) {
        if (graph->routers[i] == router) {
            return i;
        }
    }
    return -1;
}
void bfs(Graph *graph, int srcIndex, int destIndex) {
    Queue Q = createQueue();
    int visited[MAX_ROUTERS]= {0};////False for all nodes :  True /False This prevents to visit again  nodes

    int dist[MAX_ROUTERS];//distance, Stores the distance from the source node to each node in the graph

    int prev[MAX_ROUTERS];


    for (int i = 0; i < graph->routerCount; i++) {
        dist[i] = INFINITY;// infinity
        prev[i] = -1;// False
    }

    enqueue(Q, srcIndex);// put in the queue
    visited[srcIndex] = 1;// T :True mean => visited
    dist[srcIndex] = 0;//always the source index distance =0

    while (!isEmpty(Q)) {
      int  current = Q->next->data;//Dequeue the front node and process it as the current node
        dequeue(Q);

        for (int i = 0; i < graph->routerCount; i++) {
        if (!visited[i] && graph->adjacencyMatrix[current][i] != INFINITY) {// if adjacent and not visited

            visited[i] = 1;//mark the adjacent as visited
            dist[i] = dist[current] + graph->adjacencyMatrix[current][i];//Update the distance to the adjacent

            prev[i] = current;//Record the current node as the previous node for the adjacent
            enqueue(Q, i);// enqueue the adjacent
            }
        }
    }

 printPath_BFS(graph, prev, destIndex, dist) ;

    deleteQueue(Q);
}
void printPath_BFS(Graph *graph, int prev[], int destIndex, int dist[]) {
    printf("BFS way: ");
    int path[MAX_ROUTERS];
    int length = 0;

     int current ;
    for ( current = destIndex; current != -1; current = prev[current]) {
        path[length++] = current;
    }

    // Use another for loop to print the path in correct order
    int i;
    for ( i = length - 1; i >= 0; i--)
        printf("%c ->", graph->routers[path[i]]);




    // Print the total cost to reach the destination
    printf(" with a Total cost of %d\n", dist[destIndex]);
}


/////////////////////////////////////////////////////////////////////
// ----------My Queue library implementation by linked list----
Queue createQueue() {
    Queue Q = (Queue)malloc(sizeof(struct node));
    Q->next = NULL;
    if (Q == NULL) {
        printf("Out of space.\n");
        return NULL;
    }
    return Q;
}

int isEmpty(Queue Q) {
    return (Q->next == NULL);
}

void printQueue(Queue Q) {
    if (Q == NULL) {
        printf("Queue not found.\n");
        return;
    }
    if (isEmpty(Q)) {
        printf("Queue is empty.\n");
        return;
    }
    Node temp = Q->next;
    while (temp != NULL) {
        printf("%d\t", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void enqueue(Queue Q, int num) {
    Node newNode = createNode(num);
    if (Q == NULL) {
        printf("Queue not found.\n");
        return;
    }
    if (newNode == NULL) {
        printf("Out of space.\n");
        return;
    }
    Node rear = Q;
    while (rear->next != NULL) {
        rear = rear->next;
    }
    rear->next = newNode;
}

void dequeue(Queue Q) {
    if (Q == NULL || isEmpty(Q)) {
        printf("Queue is empty or not found.\n");
        return;
    }
    Node front = Q->next;
    Q->next = front->next;
    free(front);
}

void deleteQueue(Queue Q) {
    if (Q == NULL) {
        printf("Queue not found.\n");
        return;
    }
    Node temp;
    while (Q->next != NULL) {
        temp = Q->next;
        Q->next = temp->next;
        free(temp);
    }
    free(Q);
    //printf("Queue deleted.\n");
}

Node createNode(int data) {
    Node newNode = (Node)malloc(sizeof(struct node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////


//----------------------------- MinHeap Functions------------------//
void insertMinHeap(struct MinHeap *heap, int routerIndex, int cost) {
    // Increment the size first to point to the next available position
    heap->size++;

 heap->nodes[heap->size].routerIndex = routerIndex;

    heap->nodes[heap->size].cost = cost;

    Heapify_AfterInsrt(heap, heap->size);
}


//Used after inserting a new node at the end of the heap

void Heapify_AfterInsrt(struct MinHeap *heap, int index) {
    int parentIndex = index / 2;

    if (index > 1 && heap->nodes[parentIndex].cost > heap->nodes[index].cost) {// index 0 is empty in the heap , statr at 1

        // we  swap parent and current node if the parent has a greater cost
        struct MinHeapNode temp = heap->nodes[parentIndex];
        heap->nodes[parentIndex] = heap->nodes[index];
        heap->nodes[index] = temp;

    // recursive the heapify parent
        Heapify_AfterInsrt(heap, parentIndex);
    }
}
//Used after removing the root minimum router, last node(larger)is in the root i fix it here
void Heapify_AfterDequeue(struct MinHeap *heap, int index) {

    while (index <= heap->size) {
        int left = 2 * index;       // Left child
        int right = 2 * index + 1;  // Right child

        int smallest = index;       // Assume current node is the smallest

        // checking if left child exists and is smaller
        if (left <= heap->size && heap->nodes[left].cost < heap->nodes[smallest].cost) {
            smallest = left;
        }

        // checking if right child exists and is smaller
        if (right <= heap->size && heap->nodes[right].cost < heap->nodes[smallest].cost) {
            smallest = right;
        }

        // If the current node is already in the correct position ====> stop
        if (smallest == index) {
            break;
        }

        // Swap the current node with the smallest child
        struct MinHeapNode temp = heap->nodes[index];
        heap->nodes[index] = heap->nodes[smallest];
        heap->nodes[smallest] = temp;

        // go  to the smallest children  then repeat
        index = smallest;
    }
}


struct MinHeapNode Heapify_Dequeue(struct MinHeap *heap) {
    // we store  the minimal router in the root at index 1 since it is first actual cell
    struct MinHeapNode minNode = heap->nodes[1];

    heap->nodes[1] = heap->nodes[heap->size];

    heap->size--;

    Heapify_AfterDequeue(heap, 1);//first cell with index 1

    return minNode;
}




// ------------------------------------Dijkstra Function------------------------//
void dijkstra(Graph *graph, int srcIndex, int destIndex) {
    int cost[MAX_ROUTERS];
    int known[MAX_ROUTERS] = {0};
    int path[MAX_ROUTERS];


    for (int i = 0; i < graph->routerCount; i++) {
        cost[i] = INFINITY;
        path[i] = -1;
    }


     struct MinHeap minHeap;
     minHeap.size = 0;


    insertMinHeap(&minHeap, srcIndex, 0);
    cost[srcIndex] = 0;
    while (minHeap.size > 0) {
        struct MinHeapNode minNode = Heapify_Dequeue(&minHeap);
        int current = minNode.routerIndex;

        if (known[current])
            continue;

        known[current] = 1;

        for (int i = 0; i < graph->routerCount; i++) {
            int edgeWeight = graph->adjacencyMatrix[current][i];

            if (edgeWeight != INFINITY && !known[i]) {
                int newCost = cost[current] + edgeWeight;
                if (newCost < cost[i]) {
                    cost[i] = newCost;
                    path[i] = current;
                    insertMinHeap(&minHeap, i, newCost);
                }
            }
        }
    }

    // Print the shortest path and its cost
    printPath_Dijkstra(graph, path, destIndex, cost);
}



void printPath_Dijkstra(Graph *graph, int path[], int destIndex, int cost[]) {
    printf("Dijkstra way: ");

    int tempPath[MAX_ROUTERS];  // temp  array to store the path
    int length = 0;

    // back from destination to source and store in tempPath
    int current;
    for (current = destIndex; current != -1; current = path[current]) {
        tempPath[length++] = current;
    }

    // Print the path in correct order
    for (int i = length - 1; i >= 0; i--)
        printf("%c ->", graph->routers[tempPath[i]]);




    // Print the total cost
    printf(" with a Total cost of %d\n", cost[destIndex]);
}
