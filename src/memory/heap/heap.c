#include "heap.h"
#include "memory/memory.h"
#include "status.h"
#include <stdbool.h>
#include <stdint.h>

static int heap_validate_table(void *ptr, void *end, struct heap_table *table) {
  if (!ptr || !end || !table || !table->entries ||
      (uintptr_t)end < (uintptr_t)ptr)
    return -EINVARG;

  size_t table_size = (uintptr_t)end - (uintptr_t)ptr;
  size_t total_blocks = table_size / NACREOS_HEAP_BLOCK_SIZE;
  return table->total == total_blocks ? 0 : -EINVARG;
}

static bool heap_validate_alignment(void *ptr) {
  return ((unsigned int)ptr % NACREOS_HEAP_BLOCK_SIZE) == 0;
}

int heap_create(struct heap *heap, void *ptr, void *end,
                struct heap_table *table) {
  int res = 0;

  if (!heap_validate_alignment(ptr) || !heap_validate_alignment(end)) {
    res = -EINVARG;
    goto out;
  }

  memset(heap, 0, sizeof(struct heap));
  heap->saddr = ptr;
  heap->table = table;

  res = heap_validate_table(ptr, end, table);
  if (res < 0)
    goto out;

  size_t table_size = sizeof(HEAP_BLOCK_TABLE_ENTRY) * table->total;
  memset(table->entries, HEAP_BLOCK_TABLE_ENTRY_FREE, table_size);

out:
  return res;
}

static int heap_get_entry_type(HEAP_BLOCK_TABLE_ENTRY entry) {
  return entry & 0x0f;
}

int heap_get_start_block(struct heap *heap, uint32_t total_blocks) {
  struct heap_table *table = heap->table;
  uint32_t bc = 0;
  uint32_t bs = 0;

  if (total_blocks == 0 || total_blocks > table->total)
    return -ENOMEM;

  for (size_t i = 0; i < table->total; i++) {
    if (heap_get_entry_type(table->entries[i]) != HEAP_BLOCK_TABLE_ENTRY_FREE) {
      bc = 0;
      bs = 0;
      continue;
    }

    // We know this is free cuz continue above
    if (bc == 0) {
      bs = i;
    }
    bc++;
    if (bc == total_blocks)
      return bs;
  }

  return -ENOMEM;
}

void *heap_block_to_address(struct heap *heap, int block) {
  return heap->saddr + (block * NACREOS_HEAP_BLOCK_SIZE);
}

void heap_mark_blocks_taken(struct heap *heap, int start_block,
                            int total_blocks) {

  int end_block = (start_block + total_blocks) - 1;

  HEAP_BLOCK_TABLE_ENTRY entry =
      HEAP_BLOCK_TABLE_ENTRY_TAKEN | HEAP_BLOCK_IS_FIRST;

  if (total_blocks > 1)
    entry |= HEAP_BLOCK_HAS_NEXT;

  for (int i = start_block; i <= end_block; i++) {
    heap->table->entries[i] = entry;
    entry = HEAP_BLOCK_TABLE_ENTRY_TAKEN;
    if (i != end_block)
      entry |= HEAP_BLOCK_HAS_NEXT;
  }
}

void *heap_malloc_blocks(struct heap *heap, uint32_t total_blocks) {
  void *address = 0;

  int start_block = heap_get_start_block(heap, total_blocks);
  if (start_block < 0)
    goto out;

  address = heap_block_to_address(heap, start_block);
  heap_mark_blocks_taken(heap, start_block, total_blocks);

out:
  return address;
}

void heap_mark_blocks_free(struct heap *heap, int starting_block) {
  struct heap_table *table = heap->table;
  if (starting_block < 0 || starting_block >= (int)table->total)
    return;

  HEAP_BLOCK_TABLE_ENTRY first = table->entries[starting_block];
  if ((first & HEAP_BLOCK_TABLE_ENTRY_TAKEN) == 0 ||
      (first & HEAP_BLOCK_IS_FIRST) == 0)
    return;

  for (int i = starting_block; i < (int)table->total; i++) {
    HEAP_BLOCK_TABLE_ENTRY entry = table->entries[i];
    table->entries[i] = HEAP_BLOCK_TABLE_ENTRY_FREE;
    if (!(entry & HEAP_BLOCK_HAS_NEXT))
      break;
  }
}

int heap_address_to_block(struct heap *heap, void *address) {
  uintptr_t start = (uintptr_t)heap->saddr;
  uintptr_t value = (uintptr_t)address;
  if (value < start || (value - start) % NACREOS_HEAP_BLOCK_SIZE != 0 ||
      (value - start) / NACREOS_HEAP_BLOCK_SIZE >= heap->table->total)
    return -1;
  return (value - start) / NACREOS_HEAP_BLOCK_SIZE;
}

void *heap_malloc(struct heap *heap, size_t size) {
  if (size == 0)
    return 0;

  size_t total_blocks = size / NACREOS_HEAP_BLOCK_SIZE;
  if ((size % NACREOS_HEAP_BLOCK_SIZE) != 0)
    total_blocks++;
  if (total_blocks > UINT32_MAX)
    return 0;
  return heap_malloc_blocks(heap, (uint32_t)total_blocks);
}

void heap_free(struct heap *heap, void *ptr) {
  heap_mark_blocks_free(heap, heap_address_to_block(heap, ptr));
}
