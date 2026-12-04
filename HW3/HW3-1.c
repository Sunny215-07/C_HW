#include <stdio.h>
#include <stdbool.h>
#define MAX 1000

int V, E;
int graph[MAX][MAX];
bool visited[MAX];
int totalCost = 0;

//function prototype
void DFS(int start);
void BFS(int start);
void Kruskal();
void Prim(int start);
void sortEdge();

typedef struct{
    int u; //the first endpoint
    int v; //the second endpoint
    int weight;
    int cable_id;

} edge;

edge Edge[MAX]; //store all edges


void DFS(int start){

    visited[start] = true;
    if(start != 0){
        printf(" ");
    }
    printf("%d", start);

    for(int i = 0; i < V; i++){

        if(graph[start][i] == 1 && visited[i] == false){
            DFS(i);

        } //end if recursion

    } //end for find adjacency vertices

} //end DFS definition

void BFS(int start){
    int queue[MAX];
    int front = 0;
    int rear = -1; //check if empty or if full

    visited[start] = true;
    queue[++rear] = start; //add the start vertex to the queue

    while(front <= rear){

        int current = queue[front];
        if(current != 0){
            printf(" ");
        }
        printf("%d", current);
        front++;

        for(int i = 0; i < V; i++){

            if(graph[current][i] == 1 && visited[i] == false){

                visited[i] = true;
                queue[++rear] = i;

            } //end if call recursion

        } //end for find adjacency vertices

    } //end while not empty queue

} //end BFS definition
    
void Kruskal(){
    int edge_count = 0;
    int root[MAX];

    //sort edges from small to large and by weight and cable id
    sortEdge();

    //all vertices are viewed as an independent tree
    for(int i = 0; i < V; i++){
        root[i] = i;

    } //end initialization

    //select sorted edge
    for(int i = 0; edge_count < V-1 && i < E; i++){

        int u = Edge[i].u;
        int v = Edge[i].v;

        //check if create a cycle
        if(root[u] != root[v]){
            
            int old_root = root[v];
            //connect v tree to u tree
            for(int j = 0; j < V; j++){

                if(root[j] == old_root){
                    root[j] = root[u];

                } //end if connecting

            } //end for merge two sets
            
            if(edge_count != 0){
                printf(" ");
            }
            printf("%d", Edge[i].cable_id);

            totalCost += Edge[i].weight;
            edge_count ++;

        } //end if no cycle created

    } //end for select edge

} //end Kruskal definition

void Prim(int start){
    int edge_count = 0;
    bool inCurrentTree[MAX] = {false}; //current tree is empty

    inCurrentTree[start] = true;

    while(edge_count < V-1){
        
        for(int i = 0; i < E; i++){
            
            int u = Edge[i].u;
            int v = Edge[i].v;

            //check if only one point in the current tree
            if(inCurrentTree[u] != inCurrentTree[v]){
                inCurrentTree[u] = true;
                inCurrentTree[v] = true;

                if(edge_count != 0){
                    printf(" ");
                }
                printf("%d", Edge[i].cable_id);
                edge_count++;

                break; //from for loop and recheck from root

            } //end if connecting

        } //end for find minimum edge

    } //end while current tree contains less than n-1 edges

} //end Prim definition

void sortEdge(){
    edge temp;
    
    //bubble sort
    for(int i = 0; i < E-1; i++){
        for(int j = 0; j < (E-i)-1; j++){

            if(Edge[j].weight > Edge[j+1].weight || (Edge[j].weight == Edge[j+1].weight && Edge[j].cable_id > Edge[j+1].cable_id)){

                temp = Edge[j];
                Edge[j] = Edge[j+1];
                Edge[j+1] = temp;

            } // end if swapp

        } //end for inner loop

    } //end for outer loop

} //end sortEdge definition

int main(){

    int u, v, weight;

    scanf("%d %d", &V, &E); 

    for(int i = 0; i < E; i++){
        scanf("%d %d %d", &u, &v,&weight);

        //adjacency matrix
        graph[u][v] = 1;
        graph[v][u] = 1;

        Edge[i].u = u;
        Edge[i].v = v;
        Edge[i].weight = weight;
        Edge[i].cable_id = i;

    } //end for input all edges

    //DFS
    DFS(0);
    puts("");

    //reset visited
    for(int i = 0; i < V; i++){
        visited[i] = false;

    } //end for reset visited

    //BFS
    BFS(0);
    puts("");

    //Kruskal
    Kruskal();
    puts("");

    //Prim
    Prim(0);
    puts("");

    //MST
    printf("%d\n", totalCost);

} //end main