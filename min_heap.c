#include "api_gateway.h"
#include <stdio.h>

// İki elemanın yerini değiştirir
static void swap(HttpRequest *a, HttpRequest *b) {
    HttpRequest temp = *a;
    *a = *b;
    *b = temp;
}

// Kuyruğu başlatır
MinHeap* create_heap(int initial_capacity) {
    MinHeap *heap = (MinHeap*)malloc(sizeof(MinHeap));
    if (!heap) {
        perror("Memory allocation failed for heap");
        exit(EXIT_FAILURE);
    }
    heap->capacity = initial_capacity;
    heap->size = 0;
    heap->requests = (HttpRequest*)malloc(sizeof(HttpRequest) * initial_capacity);
    if (!heap->requests) {
        perror("Memory allocation failed for requests array");
        free(heap);
        exit(EXIT_FAILURE);
    }
    return heap;
}

// Aşağıdan yukarıya heap özelliğini korur (O(log n))
static void heapify_up(MinHeap *heap, int index) {
    int parent = (index - 1) / 2;
    // Urgency değeri daha küçük olan (0'a yakın olan) daha acildir, yukarı çıkar.
    if (index > 0 && heap->requests[index].urgency < heap->requests[parent].urgency) {
        swap(&heap->requests[index], &heap->requests[parent]);
        heapify_up(heap, parent);
    }
}

// Yeni istek ekler ve dinamik bellek yönetimi yapar (Amortized O(log n))
void insert_request(MinHeap *heap, HttpRequest req) {
    if (heap->size == heap->capacity) {
        heap->capacity *= 2;
        heap->requests = (HttpRequest*)realloc(heap->requests, sizeof(HttpRequest) * heap->capacity);
        if (!heap->requests) {
            perror("Memory reallocation failed");
            exit(EXIT_FAILURE);
        }
        printf("[SYSTEM] Heap capacity expanded to %d\n", heap->capacity);
    }
    heap->requests[heap->size] = req;
    heapify_up(heap, heap->size);
    heap->size++;
}

// Yukarıdan aşağıya heap özelliğini korur (O(log n))
static void heapify_down(MinHeap *heap, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < heap->size && heap->requests[left].urgency < heap->requests[smallest].urgency)
        smallest = left;

    if (right < heap->size && heap->requests[right].urgency < heap->requests[smallest].urgency)
        smallest = right;

    if (smallest != index) {
        swap(&heap->requests[index], &heap->requests[smallest]);
        heapify_down(heap, smallest);
    }
}

// En acil isteği çeker ve kuyruktan çıkarır (O(log n))
HttpRequest extract_min(MinHeap *heap) {
    if (heap->size <= 0) {
        HttpRequest empty = {-1, -1, false};
        return empty;
    }
    if (heap->size == 1) {
        heap->size--;
        return heap->requests[0];
    }

    HttpRequest root = heap->requests[0];
    heap->requests[0] = heap->requests[heap->size - 1];
    heap->size--;
    heapify_down(heap, 0);

    return root;
}

// Belleği tamamen temizler (Memory Leak önlemi)
void free_heap(MinHeap *heap) {
    if (heap) {
        if (heap->requests) free(heap->requests);
        free(heap);
    }
}