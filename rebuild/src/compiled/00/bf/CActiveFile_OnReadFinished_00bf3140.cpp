// Leaf: ?ReleaseAndFreeBuffer_00bf3140@@YIXPAUCActiveFile@@@Z
// Name: ReleaseAndFreeBuffer_00bf3140 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ReleaseAndFreeBuffer) says what the body does. descriptive_names.tsv basis generated:link-only; later evidence replaces it.
// CActiveFile::OnReadFinished @ 00bf3140
struct CActiveFile {
    void* pReader; // +0
};

extern void __stdcall CActiveFile_sub_bf29e0(void* p);

void __fastcall ReleaseAndFreeBuffer_00bf3140(CActiveFile* self)
{
    void* p = self->pReader;
    if (p) {
        CActiveFile_sub_bf29e0(p);
        self->pReader = 0;
    }
}