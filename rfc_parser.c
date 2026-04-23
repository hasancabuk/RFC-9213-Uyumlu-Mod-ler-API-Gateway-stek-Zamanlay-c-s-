#include "api_gateway.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// "urgency=2, incremental=?1" tarzı RFC 9213 başlıklarını parse eder.
HttpRequest parse_priority_header(int id, const char *header_string) {
    HttpRequest req;
    req.request_id = id;
    req.urgency = 3; // RFC 9213 varsayılan urgency değeri
    req.incremental = false; // RFC varsayılanı
    
    if (header_string == NULL) return req;

    // Urgency değerini bul (Örn: urgency=2 veya u=2)
    const char *u_ptr = strstr(header_string, "urgency=");
    if (!u_ptr) u_ptr = strstr(header_string, "u=");
    
    if (u_ptr) {
        while (*u_ptr && !isdigit(*u_ptr)) u_ptr++;
        if (*u_ptr) req.urgency = *u_ptr - '0';
    }

    // Incremental değerini bul (Örn: incremental=?1 veya i=?1)
    if (strstr(header_string, "incremental=?1") || strstr(header_string, "i=?1")) {
        req.incremental = true;
    }

    return req;
}