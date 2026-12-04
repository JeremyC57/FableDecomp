// std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Insert_n -- VC7.1 Dinkumware vector fill-insert, including its own
// try/catch cleanup: the catch funclets 0x00C29A30 and 0x00C29A3C (handler table .rdata 0x0136CE18 / 0x0136CE28) lie inside
// this 542-byte body (0x00C298D0..0x00C29AEE).
// Leaf: ?_Insert_n@?$vector@VCHandleInfo@PKCHandleBasedMemoryPool@@V?$allocator@VCHandleInfo@PKCHandleBasedMemoryPool@@@std@@@std@@IAEXViterator@12@IABVCHandleInfo@PKCHandleBasedMemoryPool@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C298D0, 542 bytes (libpk middleware: genuine VC7.1 RTM <vector>, /EHsc /Gr).
// Callees: the landed vector helpers _Xlen 0x00C28DC0, fill 0x00C28FA0, copy_backward 0x00C29250, _Uninit_copy 0x00C29340,
//   _Uninit_fill_n 0x00C294B0 and _Ufill 0x00C29840. The libpk pool class is PKCHandleBasedMemoryPool (owner 2026-12-03;
//   libpk has no PDB or RTTI); CHandleInfo is the both-PDB 4-byte union.
// Source: Codex pass 23 / park50 exact primary, respelt from the stand-in CHandleBasedMemoryPool_012b4098.
#define FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
#include "libpk/PKCHandleBasedMemoryPool.h"
template void std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Insert_n(
    std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::iterator,
    unsigned int, const PKCHandleBasedMemoryPool::CHandleInfo&);
