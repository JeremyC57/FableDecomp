#pragma optimize("t", on)
// Leaf: ?Release_00a9cb30@AutoTinyCountedHandle@@QAEXXZ
// Name: Release_00a9cb30 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Release) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::Release|CDefPointer::~CDefPointer|CIVCountedPointer::Release*|CIVCountedPointer::~CIVCountedPointer*; later evidence replaces it.
//   The body equals several template members (CDefPointer::Release, CDefPointer::~CDefPointer, CIVCountedPointer::Release*, CIVCountedPointer::~CIVCountedPointer*; * = matched only through descriptive rows); the member and
//   its T are not determinable. No exe reference reaches this address.
//   Weak hint (unproven, not a witness; owner 2026-12-21 "Yes to both": it no longer blocks a created name): FableWin.pdb object order (pos match, size equal: None) puts ?Release@?$CIVCountedPointer@VCMapFilenames@C3DMeshFileEngineMaterialChunk@@@@QAEXXZ at this position, lib_3d_me.
//   The class token AutoTinyCountedHandle is a pre-existing stand-in, kept because renaming it would move other symbols.
struct AutoTinyCountedObject
{
    void** vtable;
    long references;
};
struct AutoTinyCountedHandle
{
    AutoTinyCountedObject* object;
    void Release_00a9cb30();
};
void AutoTinyCountedHandle::Release_00a9cb30()
{
    AutoTinyCountedObject* current = object;
    if (current != 0)
    {
        if (--current->references == 0)
            ((void (__fastcall*)(AutoTinyCountedObject*))current->vtable[1])(current);
        object = 0;
    }
}