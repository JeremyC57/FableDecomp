struct CCountedObj {
// Leaf: ?Release_0040d8b0@@YIXPAUCIVCountedPointer@@PAX@Z
// Name: Release_0040d8b0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Release) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::Release|CDefPointer::~CDefPointer|CIVCountedPointer::Release*|CIVCountedPointer::~CIVCountedPointer*; later evidence replaces it.
//   The body equals several template members (CDefPointer::Release, CDefPointer::~CDefPointer, CIVCountedPointer::Release*, CIVCountedPointer::~CIVCountedPointer*; * = matched only through descriptive rows); the member and
//   its T are not determinable. No exe reference reaches this address.
    void (__fastcall** vtbl)(CCountedObj*);
    long refcount;
};

struct CIVCountedPointer {
    CCountedObj* p;
};

void __fastcall Release_0040d8b0(CIVCountedPointer* self, void* unused)
{
    CCountedObj* c = self->p;
    if (c != 0) {
        if (--c->refcount == 0) {
            c->vtbl[1](c);
        }
        self->p = 0;
    }
}