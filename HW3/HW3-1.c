#include <stdio.h>
#include <stdbool.h>
#define MAX 1000

int V, E;
int graph[MAX][MAX];
bool visited[MAX];

//function prototype
void DFS(int start);
void BFS(int start);

void DFS(int start){

    visited[start] = true;
    printf(" %d", start);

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
        printf(" %d", current);
        front++;

        for(int i = 0; i < V; i++){

            if(graph[current][i] == 1 && visited[i] == false){

                visited[i] = true;
                queue[++rear] = i;

            } //end if call recursion

        } //end for find adjacency vertices

    } //end while not empty queue

} //end BFS definition

