// C3DMeshStats::HasDummyObject(unsigned long key) -- is any dummy object stored under `key`?
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2EA60, oracle length 63 bytes.
// Callees: CPreAllocVectorMap<unsigned long,C3DDummyObject>::LowerBound(const ulong&) @ 0x00A31790 (manifest).
// Result type: `bool` const (Ego_r.pdb ?HasDummyObject@C3DMeshStats@@QBE_NK@Z). The bare `setne al` epilogue comes from the
// `if (found) return true; return false;` form; `return a != b;` as a bool materialises `xor edx,edx ; setne dl ; mov al,dl`.
// Same shape as HasHelperPoint @ 0x00A2EA20, on the DummyObjects map at +0x48 whose entries are 56 bytes
// (`imul ecx,ecx,38h` is that stride).
//
// Retail bytes:  push esi ; push edi ; lea esi,[ecx+48h] ; lea eax,[esp+0Ch] ; push eax ; mov ecx,esi ; call LowerBound ; mov ecx,[esi+8] ;
//                mov edx,[esi+4] ; imul ecx,ecx,38h ; add ecx,edx ; cmp eax,ecx ; je E ; mov edx,[esp+0Ch] ; cmp edx,[eax] ; jae K ; E: mov eax,ecx ;
//                K: mov ecx,[esi+8] ; mov edi,[esi+4] ; imul ecx,ecx,38h ; add ecx,edi ; cmp eax,ecx ; pop edi ; setne al ; pop esi ; ret 4
// Retail layout: CPreAllocVectorMap {Compare +0, Elements +4, Size +8, Dirty +0xC}. The map's Find() is
// inlined (lower bound, then end() = Elements + Size when the key sorts before the element) and the result
// is compared with a recomputed end().
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a2ea60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?HasDummyObject@C3DMeshStats@@QBE_NK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DMESHSTATS_GENERATORS
#define FABLE_RETAIL_C3DMESHSTATS_INITIALISEFROMFILEDATA
#define FABLE_RETAIL_C3DMESHOBJECT_DUMMY_PAIR_PASS24
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#include "engine/C3DMeshStats.h"
bool C3DMeshStats::HasDummyObject(unsigned long key) const {
    typedef std::pair<unsigned long,C3DDummyObject> Entry;
    const Entry* it=DummyObjects.Find(key);
    if(it!=DummyObjects.end())return true; return false;
}
