#include "api_gateway.h"
#include <stdio.h>

int main() {
    printf("--- RFC 9213 API Gateway Priority Scheduler ---\n\n");

    // Başlangıç kapasitesi bilerek düşük tutuldu (realloc'u göstermek için)
    MinHeap *scheduler = create_heap(2); 

    // Örnek RFC 9213 Header'ları
    const char *headers[] = {
        "urgency=5, incremental=?0", // Düşük öncelik
        "urgency=1, incremental=?1", // Yüksek öncelik
        "u=7",                       // En düşük öncelik (Arkaplan görevi)
        "urgency=0, incremental=?0", // Kritik öncelik (Sistem acil durumu)
        "u=3, i=?1"                  // Normal öncelik
    };

    int num_requests = sizeof(headers) / sizeof(headers[0]);

    printf("[1] Istekler Parse Ediliyor ve Kuyruga Ekleniyor...\n");
    for (int i = 0; i < num_requests; i++) {
        HttpRequest req = parse_priority_header(i + 1, headers[i]);
        insert_request(scheduler, req);
        printf("  -> Gelen Istek ID: %d | Aciliyet: %d | Artimli: %s\n", 
               req.request_id, req.urgency, req.incremental ? "Evet" : "Hayir");
    }

    printf("\n[2] Istekler Oncelik Sirasina Gore Isleniyor (Extract-Min)...\n");
    while (scheduler->size > 0) {
        HttpRequest processed_req = extract_min(scheduler);
        printf("  [ISLENIYOR] Istek ID: %d | Aciliyet: %d\n", 
               processed_req.request_id, processed_req.urgency);
    }

    // Bellek Temizliği
    free_heap(scheduler);
    printf("\n[SYSTEM] Bellek basariyla temizlendi. Sistem kapaniyor.\n");

    return 0;
}