// CChunkedFileChunk::InitNewInstance(CChunkedFileChunk* new_chunk) const -- the base hook returns the new chunk unchanged
// Leaf: ?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AA7690, 7 bytes: `mov eax,[esp+4] ; ret 4`; the last slot (9) of every chunk vftable
//   (0x0129E108, 0x0129E16C, ... ten tables, evidence ptrscan).
// NF562 (2026-12-01, NF554 slot-named row): was the non-virtual ?InitNewInstance@CChunkedFileChunk@@QAEJJ@Z on a row-local class; now the
//   protected virtual of engine/CChunkedFileChunk.h (FABLE_RETAIL_CCHUNKEDFILECHUNK). Self = the slot label, Ego_r.pdb / FableWin.pdb
//   (Ego_r 0x00C1BE70, the same 7 bytes). NF542-2 (a leaf with no call): Ego_r's chunk vftables (0x010C2A58 ...) hold it in the same
//   last slot after GetAsSuperChunk x2 and the three pure slots; the retail neighbours CreateNewInstance (ret 0, agree_pdb) and
//   WriteToFile (ret 8) match their labels, InitNewInstance alone takes one argument (ret 4).
// Form (GOTCHAS nf140 / nf402): the landed chunk rows 0x00AA5A60, 0x00AC4FE0 and 0x00ABC8E0 already emit this name as a pick-any COMDAT
//   (their in-class bodies; pk: EQ at 0x00AA7690), so a strong out-of-line copy would be an LNK2005 duplicate. The row's definition is
//   `inline` and an anonymous-namespace helper takes its address, so this object emits the one pick-any COMDAT those rows emit.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#include "engine/CChunkedFileChunk.h"

inline CChunkedFileChunk* CChunkedFileChunk::InitNewInstance(CChunkedFileChunk* new_chunk) const
{
    return new_chunk;
}

namespace {
// Fidelity: scaffolding, not retail: a qualified (non-virtual) call of the inline CChunkedFileChunk::InitNewInstance from inside a
// never-instantiated derived class (GOTCHAS nf88; the member is protected), so this object emits it out of line as a pick-any COMDAT
// (retail 0x00AA7690 is that out-of-line copy; taking a virtual's address gives only a vcall thunk). Internal to this TU; never called.
class CInitNewInstanceReference : public CChunkedFileChunk {
public:
    CChunkedFileChunk* Reference(CChunkedFileChunk* chunk) const;
};
CChunkedFileChunk* CInitNewInstanceReference::Reference(CChunkedFileChunk* chunk) const
{
    return CChunkedFileChunk::InitNewInstance(chunk);
}
}
