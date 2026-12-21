// Leaf: ?ReleaseAndFreeBuffer_0099ff20@@YIXPAUCActiveFile@@@Z
// Name: ReleaseAndFreeBuffer_0099ff20 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ReleaseAndFreeBuffer) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
//   Weak hint (unproven, not a witness; owner 2026-12-21 "Yes to both": it no longer blocks a created name): Ego_r.pdb object order (pos match, size equal: False) puts ?GFUHUGEToCharString@@YI?AVCCharString@@_K@Z at this position, lib_char_string.obj[0099fa50..009a01c0 gap7].
// CActiveFile::OnReadFinished @ 0x00c167c0
#include <new>
void __cdecl operator delete[](void* block);   // MSVCR71 import thunk 0x00BFEB1C (the lane <new> lacks it)

struct CActiveFile {
    void* m_buffer;   // +0x00
};

void __fastcall ReleaseAndFreeBuffer_0099ff20(CActiveFile* self)
{
    if (self->m_buffer != 0) {
        operator delete[](self->m_buffer);
        self->m_buffer = 0;
    }
}