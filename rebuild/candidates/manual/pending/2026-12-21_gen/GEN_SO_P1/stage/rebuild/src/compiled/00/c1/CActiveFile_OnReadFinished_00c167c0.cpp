// Leaf: ?ReleaseAndFreeBuffer_00c167c0@@YIXPAUCActiveFile@@@Z
// Name: ReleaseAndFreeBuffer_00c167c0 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ReleaseAndFreeBuffer) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z was a shared catalog label, also
//   defined at 0x004405D0, 0x00440CB0, 0x00440D40, 0x00450DAB, 0x00451763, 0x004517A4 and 37 more. Callers resolve through the alias table: they keep their spelling (??1CBaseIntelligentPointer_00c48300@@QAE@XZ; ??1CBaseIntelligentPointer_00c483a0@@QAE@XZ; ??1CBaseIntelligentPointer_00c48430@@QAE@XZ; ??1CBaseIntelligentPointer_00c484b0@@QAE@XZ; ??1CBaseIntelligentPointer_00c48560@@QAE@XZ; ??1CIntelligentPointer_00c16900@@QAE@XZ; ??1CMember_00c2d3b0@@QAE@XZ; ?Cons), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
// CActiveFile::OnReadFinished @ 0x00c167c0
#include <new>

struct CActiveFile {
    void* m_buffer;   // +0x00
};

void __fastcall ReleaseAndFreeBuffer_00c167c0(CActiveFile* self)
{
    if (self->m_buffer != 0) {
        operator delete(self->m_buffer);
        self->m_buffer = 0;
    }
}