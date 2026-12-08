#define _GNU_SOURCE

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/mman.h>
#include <stdalign.h>
#include <stdio.h>

#include "myalloc.h"

#define INIT_TABLE_CAP 4096

typedef struct {
  int index;
  uint8_t *start;
} space;

static int expand_table(allocator *cator) {
  if (cator->table_cap > SIZE_MAX / sizeof(m_entry) / 2)
    return -1;

  size_t old_size = cator->table_cap * sizeof(m_entry);
  size_t new_cap = cator->table_cap * 2;
  size_t new_size = new_cap * sizeof(m_entry);

  void *res = mremap(cator->table, old_size, new_size, MREMAP_MAYMOVE);
  if (res == MAP_FAILED) return -1;

  cator->table = res;
  cator->table_cap = new_cap;
  return 0;
}

static int table_in(allocator *cator, size_t index, m_entry entry){
  return 0;
}

static space find_space(allocator *cator, size_t size){
  space s;
  s.index = 0;
  s.start = (uint8_t*)&s;
  return s;
}

static void table_rm(allocator *cator, size_t index){
  
}

static int find_entry_index(allocator *cator, void *ptr){
  return 0;
}

static size_t align(size_t size){
  size_t alignment = alignof(max_align_t);
  size_t padding = (alignment - (size % alignment)) % 16;
  return size + padding;
}

static void *alloc(size_t size) {
  void *ptr = mmap(NULL, size, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (ptr == MAP_FAILED) return NULL;

  return ptr;
}

static int dealloc(void *ptr, size_t size) { return munmap(ptr, size); }

allocator *new_cator(size_t size) {
  allocator *cator = alloc(sizeof(allocator));
  if (cator == NULL) return NULL;

  cator->mem = alloc(size);
  if (cator->mem == NULL) {
    dealloc(cator, sizeof(allocator));
    return NULL;
  }

  cator->cap = size;
  cator->used = 0;

  cator->table = alloc(sizeof(m_entry) * INIT_TABLE_CAP);
  if (cator->table == NULL) {
    dealloc(cator->mem, size);
    dealloc(cator, sizeof(allocator));
    return NULL;
  }
  cator->table_cap = INIT_TABLE_CAP;
  cator->table_len = 0;

  return cator;
}

int free_cator(allocator *ptr) {
  bool failed = false;
  if (dealloc(ptr->mem, ptr->cap) != 0) failed = true;

  if (dealloc(ptr->table, sizeof(m_entry) * ptr->table_cap) != 0) failed = true;

  if (dealloc(ptr, sizeof(allocator)) != 0) failed = true;

  return failed ? -1 : 0;
}

void *pls(allocator *cator, size_t how_mucho) {
  size_t size = align(how_mucho);
  space s = find_space(cator, size);
  if (s.index < 0) return NULL;

  m_entry e;
  e.start = s.start;
  e.end = s.start + size;

  int res = table_in(cator, s.index, e);
  if (res != 0) return NULL;

  cator->used += size;

  return e.start;
}

int begone(allocator *cator, void *ptr) {
  int index = find_entry_index(cator, ptr);
  if (index < 0) return -1;
  size_t size = cator->table[index].end - cator->table[index].start;

  table_rm(cator, index);
  cator->used -= size;
  return 0;
}
