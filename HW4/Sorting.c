#include <stdio.h>
#include <stdbool.h>

#define Max 1000
int n; //the number of inputed integers

int Bubble_count = 0;
int Merge_count = 0;
int Heap_count = 0;

//function prototype
void BubbleSort(int original[], int n);
void r_MergeSort(int original[], int temp[], int L, int R);
void merge(int original[], int merged[], int left_start, int left_end, int right_end);
void HeapSort(int original[], int n);
void adjust(int original[], int root, int n);

void BubbleSort(int original[], int n){
    bool switched = true;
    for(int i = 0; i < n-1 && switched == true; i++){
        switched = false;
        for(int j = 0; j < n-i-1; j++){
            if(original[j] > original[j+1]){
                int temp = original[j];
                original[j] = original[j+1];
                original[j+1] = temp;
                switched = true;

            } //end if switched numbers

            Bubble_count++;

        } //end for j check every round

    } //end for round

} //end BubbleSort definition

void r_MergeSort(int original[], int temp[], int L, int R){
    if(L < R){
        int mid = (L+R) / 2;

        r_MergeSort(original, temp, L, mid);
        r_MergeSort(original, temp, mid+1, R);
        merge(original, temp, L, mid, R);

        for(int i = L; i <= R; i++){
            original[i] = temp [i];

        } //end for update original array

    } //end of merge available

} //end r_MergeSort definition

void merge(int original[], int merged[], int i, int left_end, int right_end){
    int j = left_end + 1;
    int merged_index = i;

    while(i <= left_end && j <= right_end){
        Merge_count++;
        if(original[i] <= original[j]){
            merged[merged_index++] = original[i++];

        } //end if put left values
        else{
            merged[merged_index++] = original[j++];

        } //end if put right values

    } //end while merge a round with available pairs

    if(i > left_end){
        for(int k = j; k <= right_end; k++){
            merged[merged_index++] = original[j++];

        } //put all remaining right numbers

    } //end if no left numbers

    else{
        for(int k = i; k <= left_end; k++){
            merged[merged_index++] = original[i++];

        } //put all remaining left numbers

    } //end if no right numbers

} //end merge definition

void HeapSort(int original[], int n){
    for(int i = n/2; i >= 1; i--){
        adjust(original, i, n);

    } //end for adjust to MAX heap

    for(int i = n-1; i >= 1; i--){
        //swap
        int temp = original[1];
        original[1] = original[i+1];
        original[i+1] = temp;

        adjust(original, 1, i);

    } //end for swap the root and the final and adjust again to the heap

} //end HeapSort definition

void adjust(int original[], int root_index, int n){
    int rootkey = original[root_index];
    int child = root_index * 2;

    while(child <= n){
        if(child < n){
  
            Heap_count++;
            if(original[child] < original[child+1]){
                child++;
            }

        } //end if move child index to the next sibling

        Heap_count++;
        if(rootkey > original[child]){
            break;

        } //end if no need to change

        else{
            original[child / 2] = original[child]; //update the parent/rootkey
            child *= 2;

        } //end if move to next level

    } //end while up to right checking and adjust

    original[child / 2] = rootkey; //put the root

} //end adjust definition


int main(){
    scanf("%d", &n);

    int original[Max];
    int Bubble_arr[Max];
    int Merge_arr[Max+1];
    int Heap_arr[Max+1];

    for(int i = 0; i < n; i++){
        scanf("%d", &original[i]);

        Bubble_arr[i] = original[i];
        Merge_arr[i] = original[i];
        Heap_arr[i+1] = original[i];

    } //end for input original array

    BubbleSort(Bubble_arr, n);

    int temp[Max];
    r_MergeSort(Merge_arr, temp, 0, n-1);

    HeapSort(Heap_arr, n);

    //print sorted array
    for(int i = 0; i < n; i++){
        if(i == n-1){
            printf("%d", Bubble_arr[i]);
        }
        else{
            printf("%d ", Bubble_arr[i]);
        }

    } //end for output the sorted array

    printf("\n");
    printf("%d\n", Bubble_count);
    printf("%d\n", Merge_count);
    printf("%d\n", Heap_count);

} //end main