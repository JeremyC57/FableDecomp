struct RefCounted {
// Leaf: ?Release_0044f700@@YIXPAUCIVCountedPointer@@PAX@Z
// Name: Release_0044f700 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Release) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::Release|CDefPointer::~CDefPointer|CIVCountedPointer::Release*|CIVCountedPointer::~CIVCountedPointer*; later evidence replaces it.
//   The body equals several template members (CDefPointer::Release, CDefPointer::~CDefPointer, CIVCountedPointer::Release*, CIVCountedPointer::~CIVCountedPointer*; * = matched only through descriptive rows); the member and
//   its T are not determinable. No exe reference reaches this address.
    void** vtbl;
    int refcount;
};

struct CIVCountedPointer {
    RefCounted* p;
};

void __fastcall Release_0044f700(CIVCountedPointer* self, void* alloc) {
    RefCounted* p = self->p;
    if (p) {
        if (--p->refcount == 0) {
            (*(void (__fastcall**)(RefCounted*))((char*)p->vtbl + 4))(p);
        }
        self->p = 0;
    }
}