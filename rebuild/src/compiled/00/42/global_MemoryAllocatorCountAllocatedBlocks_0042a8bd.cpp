#pragma optimize("s",on)
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?GetNoAllocatedAreas@@YAPAXPAX@Z.
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#include "stlport/fable_map.h"

void __cdecl free(void* memory);

int __cdecl MemoryAllocator_CountAllocatedBlocks(void** begin, void** sentinel)
{
    void* current = *begin;
    void* end = *sentinel;
    int count = 0;
    while (current != end) {
        current = std::_Rb_global<bool>::_M_increment((std::_Rb_tree_node_base*)current);
        ++count;
    }
    return count;
}

struct MemoryPoolState
{
    unsigned char* current;
    unsigned char* active_block;
    unsigned char* active_block_end;
    unsigned char** rotation_cursor;
};

void __fastcall MemoryPool_AdvancePointer(MemoryPoolState* pool)
{
    if (pool->current != pool->active_block_end - 4) {
        pool->current += 4;
        return;
    }
    if (pool->active_block != 0) free(pool->active_block);
    unsigned char** cursor = pool->rotation_cursor;
    pool->rotation_cursor = cursor + 1;
    unsigned char* block = cursor[1];
    pool->active_block = block;
    pool->active_block_end = block + 0x80;
    pool->current = block;
}