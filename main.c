/* Malek Zeghari */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EDGES 1000
#define MAX_CITIES 500
#define INFINITY 99999

//first we need to connect the cites with each other , so we need to make an Edge
typedef struct Edge {
    char city1[200];
    char city2[200];
    int distance;
}Edge;

//now we need to make a graph for all connections(Edges) and all cities
typedef struct Graph{
Edge edges [MAX_EDGES];
    int numOfCities;
    int numOfEdges;
    char cities[MAX_CITIES][500];
    int Matrix[MAX_CITIES][MAX_CITIES];
}Graph;

//for the heap
typedef struct Heap {
    int vertex;
    int key;
} Heap;

typedef struct minHeap{
Heap heapNode[MAX_CITIES];
    int size;
    int position[MAX_CITIES];
}minHeap;

//heaps Functions For Prim's Algorithm
void makeHeap(minHeap *heap);
void heapifyUp(minHeap *heap, int i);
void heapifyDown(minHeap *heap, int i);
void insertHeap(minHeap *heap,int ver, int i);
void decreaseKey(minHeap *heap,int ver,  int i);
int checkInHeap(minHeap *heap, int i);
Heap extractMinHeap(minHeap *heap);


int findCityindex(char city[]);
void primAlgo (char startCity[]) ;
int CompareEdges(const void *a, const void *b);
void makeSet(int Parent[], int rank[], int n);
int findParent(int Parent[], int componet) ;
void unionSet(int a, int b, int Parent[] , int rank[], int n) ;
void KruskalAlgo() ;

void displayMenu();
void loadCities();
void ApplyPrim();
void ApplyKruskal();
void compareBoth() ;


//Global Variables to store the Cost And the Time of both Algorithms
int primCost = 0;
double primTime = 0;
int KruskalCost = 0;
double KruskalTime = 0;


Graph MyGraph;

int main() {
    int option;
    do
    {
        displayMenu();
        printf("Please enter your choice: ");
        scanf("%d", &option);
        switch (option)
        {
            case 1:
                loadCities();
            break;
            case 2:ApplyPrim();
            break;
            case 3:ApplyKruskal();
            break;
            case 4:compareBoth();
            break;
            case 5:
                printf("\nThank you for using this program :) ...\n");
            break;
            default:
                printf("invalid option. Try again.\n");
        }
    } while (option != 5);
    return 0;
}
//heap functions
void makeHeap(minHeap* heap) {
    heap ->size = 0;
    for (int i = 0; i <MAX_CITIES; i++) {
        heap ->position[i] = -1;
    }
}
void heapifyUp(minHeap* heap, int index) {
    while (index > 0) {
        int Parent = (index - 1) / 2;
        if (heap->heapNode[Parent].key <= heap->heapNode[index].key) {
            break;
        }
        Heap temp = heap->heapNode[index];
        heap->heapNode[index] = heap->heapNode[Parent];
        heap->heapNode[Parent] = temp;

        heap->position[heap->heapNode[index].vertex] =index;
        heap->position[heap->heapNode[Parent].vertex] = Parent;

        index = Parent;
    }
}
void heapifyDown(minHeap* heap, int index) {
    int s = index;
    int left = (index * 2) + 1;
    int right = (index * 2) + 2;

    if (left < heap->size && heap->heapNode[left].key < heap->heapNode[s].key) {
        s = left;
    }
    if (right < heap->size && heap->heapNode[right].key < heap->heapNode[s].key) {
        s = right;
    }
    if (s != index) {
        Heap temp = heap->heapNode[index];
        heap->heapNode[index] = heap->heapNode[s];
        heap->heapNode[s] = temp;

        heap->position[heap->heapNode[index].vertex] =index;
        heap->position[heap->heapNode[s].vertex] = s;

        heapifyDown(heap,s);

    }
}
void insertHeap(minHeap* heap,int ver , int key) {
    heap->heapNode[heap->size].vertex = ver;
    heap->heapNode[heap->size].key = key;
    heap->position[ver] = heap->size;
    heap->size++;
    heapifyUp(heap,heap->size - 1);
}

void decreaseKey(minHeap* heap, int ver, int key) {
    int index = heap->position[ver];
    heap->heapNode[index].key = key;
    heapifyUp(heap,index);
}

int checkInHeap(minHeap* heap, int ver) {
    return heap->position[ver] != -1;
}

Heap extractMinHeap(minHeap* heap) {
    Heap min_heap = heap->heapNode[0];
    heap->position[min_heap.vertex] = -1;

    heap->heapNode[0] = heap->heapNode[heap->size - 1];
    heap->position[heap->heapNode[0].vertex] = 0;
    heap->size--;
    heap->position[min_heap.vertex] = -1;

    if (heap->size > 0) {
        heapifyDown(heap,0);
    }
    return min_heap;
}

// to check if the city is already in the array or not
//if the city was founded we return the index of it
//of not we add it to the matrix
int findCityindex(char city[]){
    for (int i = 0; i < MyGraph.numOfCities; i++) {
        if (strcmp(MyGraph.cities[i], city) == 0) {
            return i;
        }
    }
    strcpy(MyGraph.cities[MyGraph.numOfCities], city);
    return MyGraph.numOfCities++;
}

void primAlgo (char startCity[]) {
    clock_t begin = clock();
    int startIndex = -1;

    for (int i = 0 ; i < MyGraph.numOfCities; i++) {
        if (strcmp(MyGraph.cities[i], startCity) == 0) {
            startIndex = i;
            break;
        }
    }
    if (startIndex == -1) {
        printf("City %s not found in the graph\n",startCity);
        return;
    }
    minHeap h;
    int key[MAX_CITIES];
    int indexOfParent[MAX_CITIES];
    int MST[MAX_CITIES];

    for (int i = 0; i < MyGraph.numOfCities; i++) {
        MST[i] = 0;
        key[i] = INFINITY;
        indexOfParent[i] = -1;
    }
    makeHeap(&h);

    for (int i = 0; i < MyGraph.numOfCities; i++) {
        if (i == startIndex) {
            insertHeap(&h, i, 0);
        }
        else {
            insertHeap(&h, i, INFINITY);
        }
    }
    key[startIndex] = 0;


    Edge mst[MAX_CITIES];
    int cost = 0;
    int count = 0;

    while (h.size > 0) {
        Heap min = extractMinHeap(&h);
        int x = min.vertex;
        MST[x] = 1;

        if (indexOfParent[x] != -1) {
            strcpy(mst[count].city1, MyGraph.cities[indexOfParent[x]]);
            strcpy(mst[count].city2, MyGraph.cities[x]);
            mst[count].distance = MyGraph.Matrix[x][indexOfParent[x]];
            cost += mst[count].distance;
            count++;
        }
        for (int y = 0; y < MyGraph.numOfCities; y++) {
            int weight = MyGraph.Matrix[x][y];
            if (weight > 0 && !MST[y] && checkInHeap(&h,y) && weight < key[y]) {
                key[y] = weight;
                indexOfParent[y] = x;
                decreaseKey(&h,y,weight);
            }
        }
    }
    primCost = cost;//store the cost of prim's Algo
    clock_t endtime = clock();
    primTime = ((double) (endtime - begin)) / CLOCKS_PER_SEC;//store the Time of prim's Algo


    printf("using Prim's Algorithm MST starting from %s city:\n", startCity);
    for (int i = 0; i < count; i++)
    {
        printf("Distance from  %-20s to  %-20s  %d KM\n", mst[i].city1, mst[i].city2, mst[i].distance);
    }
    printf("Total Cost = %d KM\n", cost);
    printf("Time taken: %f seconds\n", primTime);
}
int CompareEdges(const void *a, const void *b) {
    const Edge *edge1 = a;
    const Edge *edge2 = b;
    return (edge1->distance > edge2->distance) - (edge1->distance < edge2->distance);

}
void makeSet(int Parent[], int rank[], int n) {
    for (int i = 0; i < n; i++) {
        Parent[i] = i;
        rank[i] = 0;
    }
}
int findParent(int Parent[], int componet) {
    if (Parent[componet] == componet) {
        return componet;
    }
    return Parent[componet] = findParent(Parent, Parent[componet]);
}
void unionSet(int a, int b, int Parent[] , int rank[], int n) {
    //finding the parents
    a = findParent(Parent, a);
    b = findParent(Parent, b);
    if (rank[a] < rank[b]) {
        Parent[a] = b;
    }
    else if (rank[a] > rank[b]) {
        Parent[b] = a;
    }
    else {
        Parent[b] = a;
        rank[a]++;
    }
}

void KruskalAlgo() {
    clock_t start = clock();
    //first we need to sort edges by weight using (qsort)
    //qsort : Sort the edges in ascending order by distance for Kruskal's algorithm
    qsort(MyGraph.edges, MyGraph.numOfEdges, sizeof(Edge),CompareEdges);

    int Parent[MAX_CITIES];
    int rank[MAX_CITIES];
    makeSet(Parent, rank, MyGraph.numOfCities);

    Edge MST[MAX_CITIES];
    int cost = 0;
    int count = 0;

    for (int i = 0 ; i < MyGraph.numOfEdges && count < MyGraph.numOfCities -1; i++) {
        //to get the city indices
        int root1 = findCityindex(MyGraph.edges[i].city1);
        int root2 = findCityindex(MyGraph.edges[i].city2);

        //finding parents of the both cities
        int Parent1 = findParent(Parent, root1);
        int Parent2 = findParent(Parent, root2);

        if (Parent1 != Parent2) {
            MST[count++] = MyGraph.edges[i];

            cost += MyGraph.edges[i].distance;
            unionSet(Parent1, Parent2, Parent, rank, MyGraph.numOfCities);
        }
    }
    KruskalCost = cost;//store the cost of Kruskal's Algo
    clock_t endtime = clock();
    KruskalTime = ((double) (endtime - start)) / CLOCKS_PER_SEC;//store the time of Kruskal's Algo
    printf("using Kruskal's Algorithm MST :\n");
    for (int i = 0; i < count; i++)
    {
        printf("Distance from  %-20s to  %-20s  %d KM\n", MST[i].city1, MST[i].city2, MST[i].distance);
    }
    printf("Total Cost = %d KM\n", cost);
    printf("Time taken: %f seconds\n", KruskalTime);


}
void displayMenu()
{ // main menu operations
    printf("\n-_-_-_-_-_-_-_-MAIN MENU_-_-_-_-_-_-_-_\n");
    printf("1. Load Cities from File and print the Order,Size and cities with the distance between them:\n");
    printf("2. Apply Prim's Algorithm:\n");
    printf("3. Apply Kruskal's Algorithm:\n");
    printf("4. Compare the Two algorithms::\n");
    printf("5. Exit\n");
    printf("-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_\n");
}
void loadCities() {
    FILE *f = fopen("cities.txt", "r");
    if (f == NULL)
    {
        printf("Error opening file\n");
        return;
    }

    MyGraph.numOfCities = 0;
    MyGraph.numOfEdges = 0;

    for (int i = 0; i < MAX_CITIES; i++) {
        for (int j = 0; j < MAX_CITIES; j++) {
            MyGraph.Matrix[i][j] = 0;
        }
    }

    char line[500]; // to read each line in the file
    while (fgets(line, sizeof(line), f))
    {
        char city1[200];
        char city2[200];
        int distance;

        char *token = strtok(line, "#");

        if (token != NULL)
        {
            strcpy(city1, token);
        }
        token = strtok(NULL, "#");
        if (token != NULL)
        {
            strcpy(city2, token);
        }
        token = strtok(NULL, "#");
        if (token != NULL)
        {
            distance = atoi(token);
        }

        int index1 = findCityindex(city1);
        int index2 = findCityindex(city2);

        //adding the Edges to the graph
        strcpy(MyGraph.edges[MyGraph.numOfEdges].city1, city1);
        strcpy(MyGraph.edges[MyGraph.numOfEdges].city2, city2);
        MyGraph.edges[MyGraph.numOfEdges].distance = distance;
        MyGraph.numOfEdges++;
        //adding cities and update tha matrix
        // Keep the lightest parallel edge so Prim and Kruskal use equivalent graphs.
        if (MyGraph.Matrix[index1][index2] == 0 || distance < MyGraph.Matrix[index1][index2]) {
            MyGraph.Matrix[index1][index2] = distance;
            MyGraph.Matrix[index2][index1] = distance;
        }

        printf("Distance from %-20s to %-20s is %-2d KM\n",city1, city2, distance);
    }
    fclose(f);
    printf("\nCities loaded Successfully\n");
    printf("Order (Number of cities) =  %d\n", MyGraph.numOfCities);
    printf("Size (Number of edges) = %d\n", MyGraph.numOfEdges);
}
void ApplyPrim() {
    char startCity[MAX_CITIES];
    printf("Enter Starting City for Prim's Algorithm: ");
    scanf("%s", startCity);
    primAlgo(startCity);
}
void ApplyKruskal() {
        KruskalAlgo();
    }

void compareBoth() {
    printf("\n=====Comparison Results of Both Algorithms======\n");
    printf("Algorithm\t || Total Cost \t || Execution Time \n");
    printf("---------------------------------------------------\n");
    printf("Prim's\t\t || %d KM\t || %f SEC \n", primCost, primTime);
    printf("Kruskal's\t || %d KM\t || %f SEC \n", KruskalCost, KruskalTime);
    printf("----------------------------------------------------\n");
    if (primCost < KruskalCost) {
        printf("Prim's algorithm produced cheaper MST.\n");
    } else if (primCost > KruskalCost) {
        printf("Kruskal's algorithm produced cheaper MST.\n");
    } else {
        printf("Both algorithms produced MSTs with the same cost.\n");
    }

    if (primTime < KruskalTime) {
        printf("Prim's algorithm was faster.\n");
    } else if (primTime > KruskalTime) {
        printf("Kruskal's algorithm was faster.\n");
    } else {
        printf("Both algorithms took the same execution time.\n");
    }
}