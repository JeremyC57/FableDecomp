#pragma optimize("s",on)
// Leaf: ?Release_0057ed0b@@YIXPAUCIVCountedPointer@@@Z
// Name: Release_0057ed0b is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Release) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::Release*|CDefPointer::~CDefPointer; later evidence replaces it.
//   The body equals several template members (CDefPointer::Release*, CDefPointer::~CDefPointer; * = matched only through descriptive rows); the member and
//   its T are not determinable. No exe reference reaches this address.
// Byte-exact reconstruction of _Dest_val<allocator<CIVCountedPointer<CTriangleList>>, CIVCountedPointer<CTriangleList>*>
// retail 0x0057ed0b
//
// The counted object: vtable ptr at +0, refcount (int) at +4.
// A virtual through slot 1 (vtable+4) is the destroy/release call.

struct CTriangleList {
    virtual void slot0();      // slot0 (vtable+0)
    virtual void destroy();    // slot1 (vtable+4)  -- called on last release
    int refcount;              // +4
};

struct CIVCountedPointer {
    CTriangleList* ptr;        // +0
};

// __fastcall: self (the counted pointer holder) arrives in ecx.
// (second allocator/edx arg unused by codegen)
void __fastcall Release_0057ed0b(CIVCountedPointer* self)
{
    CTriangleList* p = self->ptr;
    if (p != 0) {
        if (--p->refcount == 0) {
            p->destroy();
        }
        self->ptr = 0;
    }
}