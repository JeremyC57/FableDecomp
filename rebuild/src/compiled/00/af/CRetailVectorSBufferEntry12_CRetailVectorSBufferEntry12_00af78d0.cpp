// std::vector<CArray<long> >::~vector() -- STLport 4.6 vector destructor: destroy each 12-byte CArray<long> element (free its block), then free the buffer
// Leaf: ??1?$vector@V?$CArray@J@@V?$allocator@V?$CArray@J@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF78D0, thiscall, plain `ret` (free 0x00BFEA14 per element block, then on the buffer).
// Name (LF3 link-first, 2026-12-19): the landed caller 0x00AF7B60 binds this exact spelling here; FableWin.pdb carries it (one PDB set, used
//   as proven; vector<T, allocator<T> > mangles alike in Dinkumware and STLport). Was the shared stand-in ??1CRetailVector_SBufferEntry12@@QAE@XZ
//   (10 rows, a strong duplicate).
// Model: explicit instantiation of the shared header's destructor (stlport/fable_containers.h, engine/CArray.h), the landed 0x00CB6E20 form.
#include "stlport/fable_containers.h"
#include "engine/CArray.h"

template std::vector<CArray<long> >::~vector();
