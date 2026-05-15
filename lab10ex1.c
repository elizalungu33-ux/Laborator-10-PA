// introducem toate elementele in heap, apoi le extragem pe rand.
// extractia din MinHeap returneaza mereu cel mai mic element, deci elementele vor iesi sortate crescator.

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int *arr;
    int size;
    int capacity;
} MinHeap;

MinHeap *createHeap(int capacity)
{
    MinHeap *heap = (MinHeap *)malloc(sizeof(MinHeap));
    heap->capacity = capacity;
    heap->size = 0;
    heap->arr = (int *)malloc(capacity * sizeof(int));
    return heap;
}

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// heapify compara nodul cu copiii sai si daca unul din copii e mai mic face swap si continua recursiv in jos.
void heapify(MinHeap *heap, int idx)
{
    int left = 2 * idx + 1;  // indexul copilului stang
    int right = 2 * idx + 2; // indexul copilului drept
    int smallest = idx;

    if (left < heap->size && heap->arr[left] < heap->arr[smallest])
    {
        smallest = left;
    }

    if (right < heap->size && heap->arr[right] < heap->arr[smallest])
    {
        smallest = right;
    }

    if (smallest != idx)
    {
        swap(&heap->arr[idx], &heap->arr[smallest]);
        heapify(heap, smallest);
    }
}

void insert(MinHeap *heap, int val)
{
    if (heap->size == heap->capacity)
    {
        printf("Heap-ul este plin!\n");
        return;
    }

    heap->size++;
    int i = heap->size - 1;
    heap->arr[i] = val;

    while (i != 0 && heap->arr[i] < heap->arr[(i - 1) / 2])
    {
        swap(&heap->arr[i], &heap->arr[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

int extractMin(MinHeap *heap)
{
    if (heap->size == 0)
    {
        printf("Heap-ul este gol!\n");
        return -1;
    }

    int root = heap->arr[0];
    heap->arr[0] = heap->arr[heap->size - 1];
    heap->size--;
    heapify(heap, 0);

    return root;
}

void freeHeap(MinHeap *heap)
{
    free(heap->arr);
    free(heap);
}

void heapSort(int arr[], int n)
{
    MinHeap *heap = createHeap(n);

    // pas 1: introducem toate elementele in heap
    for (int i = 0; i < n; i++)
    {
        insert(heap, arr[i]);
    }

    // pas 2: extragem pe rand minimul si il punem inapoi in vector
    for (int i = 0; i < n; i++)
    {
        arr[i] = extractMin(heap);
    }

    freeHeap(heap);
}

void printArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main()
{
    int arr[] = {12, 11, 13, 5, 6, 7, 1, 9, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Vector initial:  ");
    printArray(arr, n);

    heapSort(arr, n);

    printf("Vector sortat:   ");
    printArray(arr, n);

    return 0;
}
