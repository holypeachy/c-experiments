#pragma once

#include <stddef.h>
#include <stdint.h>

#define KiB ((size_t)1024)
#define MiB (1024 * KiB)
#define GiB (1024 * MiB)


typedef struct{
   uint8_t *start;
   uint8_t *end;
} m_entry;

typedef struct {
   size_t cap;
   uint8_t *mem;
   size_t used;

   m_entry *table;
   size_t table_cap;
   size_t table_len;
} allocator;

allocator *new_cator(size_t init_size);
int free_cator(allocator*);
void *pls(allocator* cator, size_t how_mucho);
int begone(allocator *cator, void*);
