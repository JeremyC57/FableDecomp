// PKCHandleBasedMemoryPool::MoveArea(CHeader* from, CHeader* to) -- defragment step: have the owner move the resource's bytes into the free area, cut that area down to the moved size, hand it the resource, handle and lock flag, repoint the handle table, account the padding change and free the old area
// Leaf: ?MoveArea@PKCHandleBasedMemoryPool@@AAEXPAVCHeader@1@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C28580, 129 bytes (`ret 8`). The libpk build of the engine's
//   PKCHandleBasedMemoryPool::MoveArea (engine copy 0x00A028F0; Ego_r.pdb name set `MoveArea(CHeader*, CHeader*)` and the
//   virtual `MoveResource(void*, long, void*, void*, unsigned long)`); the manifest's "Thiscall_BlockDefragmentCopy" is
//   propagated.
// Callees: the pool's virtual slot 0 MoveResource(resource, handle, from data, to data, size), RemoveFreeArea
//   @ 0x00C27F50, ResizeArea @ 0x00C28290, InsertFreeArea @ 0x00C27EF0.
// Layout: this library's pool keeps the handle table as a VC7.1 Dinkumware vector<CHeader*> at +0x43C (_Myfirst
//   +0x440, as Lock 0x00C283C0 reads it), after free lists that start at +0x3C -- one word above
//   engine/CHandleBasedMemoryPool.h (libpk/PKCHandleBasedMemoryPool.h).
// Shape: the table store goes through Dinkumware's `operator[]` = `*(begin() + _Pos)` with the _Ptrit
//   `operator+` built on a `_Tmp += _Off` copy: that keeps the slot address in its own register
//   (`lea eax,[edx+ecx*4] ; mov [eax],ebx`); a plain `_Myfirst[_Pos]` folds into `mov [edx+ecx*4],ebx`. The handle
//   is re-read after the header copy (the stores through `to` may alias `from`).
#define FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
#define FABLE_RETAIL_LIBPK_POOL_AREAS
#include "libpk/PKCHandleBasedMemoryPool.h"

void PKCHandleBasedMemoryPool::MoveArea(CHeader* from, CHeader* to)
{
    long size = from->Size;
    MoveResource(from->Resource, from->Handle, (char*)from + sizeof(CHeader), (char*)to + sizeof(CHeader), size);
    RemoveFreeArea(to);
    ResizeArea(to, size);
    to->Resource = from->Resource;
    to->Status = from->Status;
    to->Handle = from->Handle;
    to->Locked = from->Locked;
    Handles[from->Handle] = to;
    AllocatedSize += to->Padding - from->Padding;
    from->Status = 'N';
    InsertFreeArea(from);
}
