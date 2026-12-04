#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 2000

typedef struct node* nodePtr;

typedef struct node{
    char name[MAX];
    nodePtr parent;
    nodePtr left_child;
    nodePtr next_sibling;

} node;

nodePtr root; 
nodePtr current_directory;

//function prototype
nodePtr createNode(char name[]);
nodePtr findChild(char name[]); //check if 'name' in the child directory
void mkdir(char name[]);
void cd(char name[]);
void ls();
void deleteTree(nodePtr current); //mainly for the procedure of delete nodes
void rm(char name[]);

nodePtr createNode(char name[]){
    nodePtr p = malloc(sizeof(node));

    strcpy(p->name, name); //array couldn't use '='
    p->parent = NULL;
    p->left_child = NULL;
    p->next_sibling = NULL;

    return p;

} //end createNode definition

nodePtr findChild(char name[]){

    nodePtr p = current_directory -> left_child;
    while(p != NULL){

        if(strcmp(p->name, name) == 0){

            return p;

        } //find the same child

        p = p->next_sibling;

    } //end while find all child

    return NULL; //no find

} //end findChild definition

void mkdir(char name[]){
    if(findChild(name) != NULL){
        printf("Error: %s already exists\n", name);
        return;

    } //end if the directory already exists

    nodePtr p = createNode(name);
    p->parent = current_directory;

    nodePtr current  = current_directory -> left_child;
    nodePtr previous = NULL; //the one node before the current node

    while(current != NULL && strcmp(name, current->name) > 0){
        previous = current;
        current = current->next_sibling;

    } //end while continue comparing

    p->next_sibling = current;
    if(previous == NULL){
        current_directory -> left_child = p;
    }
    else{
        previous -> next_sibling = p;
    }

} //end mkdir definition

void cd(char name[]){
    if(strcmp(name, "..") == 0){
        if(current_directory->parent != NULL){
            current_directory = current_directory->parent;
        }

    } //end if cd ..

    else{
        if(findChild(name) == NULL){

            printf("Error: %s not found\n", name);
            return;

        } //end if not found the corresponding child

        current_directory = findChild(name);

    } //end if not return to parent

} //end cd definition

void ls(){

    nodePtr p = current_directory -> left_child;
    if(p == NULL){
        return;
    } //end if no child directory

    for(p; p != NULL; p = p->next_sibling){
        if(p->next_sibling != NULL){
            printf("%s ", p->name);

        } //end if not the final child directory
        else{
            printf("%s\n", p->name);

        } //end if the final child directory and change the line
        
    } //end for print every child directory

} //end ls definition

void deleteTree(nodePtr current){
    if(current == NULL){
        return;

    } //end if the current tree is empty

    nodePtr p = current -> left_child;
    while(p != NULL){
       
        nodePtr next = p -> next_sibling;
        deleteTree(p);
        p = next;

    } //end while delete all child directories(postorder)

    free(current);

} //end deleteTree definition

void rm(char name[]){

    nodePtr p = findChild(name);
    if(p == NULL){

        printf("Error: %s not found\n", name);
        return;

    } //end if not found the child directory

    nodePtr current = current_directory -> left_child;
    nodePtr previous = NULL; //the one node before the current node

    while(current != p){
        previous = current;
        current = current -> next_sibling;

    } //end while until point to the right p

    if(previous == NULL){
        current_directory -> left_child = current -> next_sibling;

    } //end if p is the first child directory

    else{
        previous -> next_sibling = current -> next_sibling;

    } //p is not in the first child directory

    deleteTree(current);

} //end rm definition


int main(){
    int N; //the number of commands
    char name[MAX]; //the number of names need to store
    char command[10]; //the maxima number of characters of a command string

    root = createNode("root");
    current_directory = root;

    scanf("%d", &N);

    for(int i = 0; i < N; i++){

        scanf("%s", command);

        if(strcmp(command, "mkdir") == 0){
            scanf("%s", name);
            mkdir(name);

        } //end if mkdir

        if(strcmp(command, "cd") == 0){
            scanf("%s", name);
            cd(name);

        } //end if cd

        if(strcmp(command, "rm") == 0){
            scanf("%s", name);
            rm(name);

        } //end if rm

        if(strcmp(command, "ls") == 0){
            ls();

        } //end if ls

    } //end for getting commands and done

} //end main