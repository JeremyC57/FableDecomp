// Leaf: ?ReleaseAndFreeBuffer_00bf3160@@YIXPAUCActiveFile@@@Z
// Name: ReleaseAndFreeBuffer_00bf3160 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ReleaseAndFreeBuffer) says what the body does. descriptive_names.tsv basis generated:link-only:self-only; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?OnReadFinished@@YIXPAUCActiveFile@@@Z was a shared catalog label, also
//   defined at 0x00478A02, 0x004DD118, 0x005BB5AE, 0x005F8908, 0x0062E820, 0x0065F1C8 and 11 more. Callers resolve through the alias table: they keep their spelling (??1CResourceOwner_00bf3160@@QAE@XZ), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
// CActiveFile::OnReadFinished @ 00bf3160
struct CActiveFile {
    void* buffer;
};

// callee at 0xbf29e0: takes pointer arg on stack, cleans up itself (no add esp,4 in caller)
void __stdcall ReleaseBuffer(void* p);

void __fastcall ReleaseAndFreeBuffer_00bf3160(CActiveFile* self)
{
    if (self->buffer)
    {
        ReleaseBuffer(self->buffer);
        self->buffer = 0;
    }
}