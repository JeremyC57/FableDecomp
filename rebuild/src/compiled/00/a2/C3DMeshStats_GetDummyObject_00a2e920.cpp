// C3DMeshStats::GetDummyObject(unsigned long key, unsigned long index) const -- the index-th dummy object stored under `key`, or null
// Naming (NF536, 2026-11-30): Ego_r.pdb / FableWin.pdb ?GetDummyObject@C3DMeshStats@@QBEPBVC3DDummyObject@@KK@Z (const, a const result), the spelling
//   the landed 0x00B393D0 binds here; engine/C3DMeshStats.h declares `const C3DDummyObject* GetDummyObject(unsigned long name_crc,unsigned long index)const;`
//   (NF533-1: the header's declaration mangles to the new self; the row-local model is respelled). The map lookup is the const LowerBound
//   (?LowerBound@CDummyObjectMap@@QBEPAUSDummyObjectEntry@@ABK@Z, the line reloc_bindings already records under this row; Ego_r.pdb's
//   CPreAllocVectorMap::LowerBound is const). Was self ?GetDummyObject@C3DMeshStats@@QAEPAVC3DDummyObject@@KK@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2E920, oracle length 59 bytes.
// Callees: CPreAllocVectorMap<unsigned long,C3DDummyObject>::LowerBound(const ulong&) @ 0x00A31790 (manifest).
// Same shape as GetHelperPoint @ 0x00A2E8C0, on the DummyObjects map at +0x48 whose entries are 56 bytes
// (pair<ulong, C3DDummyObject{CMatrix3x4 Transform; long BoneIndex}>): `imul ecx,ecx,38h` is that stride.
//
// Retail bytes:  push esi ; lea esi,[ecx+48h] ; lea eax,[esp+8] ; push eax ; mov ecx,esi ; call LowerBound ; mov ecx,[esi+8] ; mov edx,[esi+4] ;
//                imul ecx,ecx,38h ; add ecx,edx ; cmp eax,ecx ; pop esi ; je N ; mov edx,[eax] ; cmp edx,[esp+4] ; jne N ;
//                mov ecx,[esp+8] ; imul ecx,ecx,38h ; lea eax,[ecx+eax+4] ; ret 8 ; N: xor eax,eax ; ret 8
// Retail layout: CPreAllocVectorMap {Compare +0, Elements +4, Size +8, Dirty +0xC} (PDB struct_layouts_egor.tsv).
// The lower bound is checked against end() = Elements + Size and against the exact key (several dummy
// objects can share a key, hence the index into the run), then the value of entry [bound + index] is returned.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a2e920 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetDummyObject@C3DMeshStats@@QBEPBVC3DDummyObject@@KK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DMESHSTATS_GENERATORS
#define FABLE_RETAIL_C3DMESHSTATS_INITIALISEFROMFILEDATA
#define FABLE_RETAIL_C3DMESHOBJECT_DUMMY_PAIR_PASS24
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#include "engine/C3DMeshStats.h"
const C3DDummyObject* C3DMeshStats::GetDummyObject(unsigned long key,unsigned long index)const {
    const std::pair<unsigned long,C3DDummyObject>* entry=DummyObjects.LowerBound(key);
    if(entry!=DummyObjects.end() && entry->first==key)return &entry[index].second;
    return 0;
}
