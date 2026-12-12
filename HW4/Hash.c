#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 1000
#define MAX_COMMAND 2000

int HashTable[SIZE];
bool empty[SIZE];
bool deleted[SIZE];

int M, Q;

//function prototype
int hash(int key);
void insert(int key);
void delete(int key);
void search(int key);
void print();


int hash(int key){
    return key % M;

} //end hash function definition

void insert(int key){
    int start = hash(key);
    int available = -1; //there is no initial available insert space

    //linear probing
    for(int i = 0; i < M; i++){

        int index = (start + i) % M;

        if(empty[index] == false && deleted[index] == false && HashTable[index] == key){
            
            printf("Error: %d already exists\n", key);
            return;

        } //end for find existed key

        if(available == -1 && deleted[index] == true){
            available = index;

        } //end if record the first deleted spot

        if(empty[index] == true){
            if(available == -1){
                available = index;

            } //check if there's deleted spot recorded

            break;

        } //end if end linear probing

    } //end for linear probing

    if(available == -1){
        puts("Error: table is full");
        return;

    } //end if the hash table is full

    HashTable[available] = key;
    empty[available] = false;
    deleted[available] = false;

} //end insert definition

void delete(int key){
    int start = hash(key);

    //linear probing
    for(int i = 0; i < M; i++){
        int index = (start + i) % M;

        if(empty[index] == true){
            break;

        } //end if end linear probing

        if(empty[index] == false && deleted[index] == false && HashTable[index] == key){
            deleted[index] = true;
            return;

        } //end if the key existed and hasn't been deleted


    } //end for linear probing

    printf("Error: %d not found\n", key);

} //end delete definition

void search(int key){
    int start = hash(key);
    int check_count = 0;

    //linear probing
    for(int i = 0; i < M; i++){
        int index = (start + i) % M;

        check_count++;

        if(empty[index] == true){
            break;

        } //end if end probing

        if(empty[index] == false && deleted[index] == false && HashTable[index] == key){
            printf("%d %d\n", index, check_count);
            return;
        
        } //end if find the key

    } //end for linear probing

    printf("%d %d\n", -1, check_count);

} //end search definition

void print(){
    for(int i = 0; i < M; i++){

        if(empty[i] == true){
            printf("EMPTY");

        } //end if empty slot

        else if(deleted[i] == true){
            printf("DELETED");

        } //end if deleted slot

        else{
            printf("%d", HashTable[i]);

        } //end print the key

        //no trailing space
        if(i < M - 1){
            printf(" ");

        } //end if print space except the final slot

    } //end for printing

} //end print definition

int main(){
    char command[10];
    int key;

    scanf("%d %d", &M, &Q);

    //initialization
    for(int i = 0; i < M; i++){
        empty[i] = true;
        deleted[i] = false;

    } //end for initialize empty and deleted

    for(int i = 0; i < Q; i++){
        scanf("%s", command);

        if(strcmp(command, "INSERT") == 0){
            scanf("%d", &key);
            insert(key);

        } //end if insertion

        if(strcmp(command, "DELETE") == 0){
            scanf("%d", &key);
            delete(key);

        } //end if deletion

        if(strcmp(command, "SEARCH") == 0){
            scanf("%d", &key);
            search(key);

        } //end if search

        if(strcmp(command, "PRINT") == 0){
            print();
            printf("\n");

        } //end if print

    } //end for all commands

} //end main