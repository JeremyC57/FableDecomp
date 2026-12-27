#ifndef FABLE_ENGINE_GFRELOCATEDATA_H
#define FABLE_ENGINE_GFRELOCATEDATA_H
// GFRelocateData and GFDataIsInsideBlock: what a movable resource does with its data pointers when its memory block moves. FableWin.pdb has both in
// lib_handle_based_memory_pool.hpp, lines 247-252 and 256-266. The one copy of Fable.exe with a row is GFDataIsInsideBlock<C4DVector*>, 0x00BFB750.
#include "rebuild_abi.h"
template <class T> void FABLE_FASTCALL GFRelocateData(T& pointer, void* old_block, void* new_block)
{
    if (pointer != 0)
        pointer = (T)((char*)pointer - (char*)old_block + (char*)new_block);
}
template <class T> bool FABLE_FASTCALL GFDataIsInsideBlock(T& pointer, void* block, long size)
{
    if (pointer == 0)
        return false;
    return (void*)pointer >= block && (void*)pointer < (void*)((char*)block + size);
}
#endif // FABLE_ENGINE_GFRELOCATEDATA_H
