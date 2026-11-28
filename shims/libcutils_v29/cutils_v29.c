/*
 * SPDX-FileCopyrightText: 2026 Langsdorff
 * SPDX-License-Identifier: Apache-2.0
 */

/* symbols dropped from libcutils after api 29, still imported by the stock libbinder-v29 */

#include <pthread.h>
#include <stddef.h>
#include <uchar.h>

typedef struct {
    pthread_mutex_t lock;
    int has_tls;
    pthread_key_t tls;
} thread_store_t;

typedef void (*thread_store_destruct_t)(void* value);

void* thread_store_get(thread_store_t* store) {
    if (!store->has_tls) return NULL;
    return pthread_getspecific(store->tls);
}

void thread_store_set(thread_store_t* store, void* value, thread_store_destruct_t destroy) {
    pthread_mutex_lock(&store->lock);
    if (!store->has_tls) {
        if (pthread_key_create(&store->tls, destroy) != 0) {
            pthread_mutex_unlock(&store->lock);
            return;
        }
        store->has_tls = 1;
    }
    pthread_mutex_unlock(&store->lock);
    pthread_setspecific(store->tls, value);
}

char* strncpy16to8(char* utf8Str, const char16_t* utf16Str, size_t len) {
    char* utf8cur = utf8Str;

    while (len--) {
        unsigned int uic = *utf16Str++;

        if (uic > 0x07ff) {
            *utf8cur++ = (uic >> 12) | 0xe0;
            *utf8cur++ = ((uic >> 6) & 0x3f) | 0x80;
            *utf8cur++ = (uic & 0x3f) | 0x80;
        } else if (uic > 0x007f) {
            *utf8cur++ = (uic >> 6) | 0xc0;
            *utf8cur++ = (uic & 0x3f) | 0x80;
        } else {
            *utf8cur++ = uic;
            if (uic == 0) break;
        }
    }

    *utf8cur = '\0';
    return utf8Str;
}
