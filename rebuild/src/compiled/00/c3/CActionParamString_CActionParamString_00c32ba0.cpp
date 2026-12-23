// PKCTRArray::PKCTRArray(unsigned int capacity) -- an empty array with room for capacity items
// Leaf: ??0PKCTRArray@@QAE@I@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C32BA0, 80 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. it stores the table 0x012B4E80, that of libpk/PKCTRArray.h.
// Naming (kit NE3_CONTAINERS_1, 2026-12-23): it stood as CActionParamString::CActionParamString, a propagated label; PKCTRMorphable (0x00C185B0, 0x00C18870) calls it by the name it has now.
// Shape: the interface's own table store is dead and dropped; its inline destructor gives the frame EH state 0 (funclet 0x01214276). Reserve 0x00C32B80 is called directly.
#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT
#define FABLE_RETAIL_PKCTRARRAY_CTOR
#include "libpk/PKCTRArray.h"

PKCTRArray::PKCTRArray(unsigned int capacity)
    : Entries(0), Capacity(0), Count(0)
{
    Reserve(capacity);
}
