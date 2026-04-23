#ifndef API_GATEWAY_H
#define API_GATEWAY_H

#include <stdbool.h>
#include <stdlib.h>

// HTTP İsteğini temsil eden yapı
typedef struct {
    int request_id;
    int urgency;      // RFC 9213: 0 (En acil) - 7 (En düşük)
    bool incremental; // RFC 9213: true (1) veya false (0)
} HttpRequest;

// Min-Heap (Öncelikli Kuyruk) yapısı
typedef struct {
    HttpRequest *requests;
    int capacity;
    int size;
} MinHeap;

// Algoritma Fonksiyonları (Min-Heap)
MinHeap* create_heap(int initial_capacity);
void insert_request(MinHeap *heap, HttpRequest req);
HttpRequest extract_min(MinHeap *heap);
void free_heap(MinHeap *heap);

// Parser Fonksiyonu (RFC 9213)
HttpRequest parse_priority_header(int id, const char *header_string);

#endif