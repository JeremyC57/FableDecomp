struct RefCounted { void (**vtbl)(void); int refcount; };
// Leaf: ?Release_0044c1a0@@YIXPAUCountedPtr@@@Z
// Name: Release_0044c1a0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Release) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::Release|CDefPointer::~CDefPointer|CIVCountedPointer::Release*|CIVCountedPointer::~CIVCountedPointer*; later evidence replaces it.
//   The body equals several template members (CDefPointer::Release, CDefPointer::~CDefPointer, CIVCountedPointer::Release*, CIVCountedPointer::~CIVCountedPointer*; * = matched only through descriptive rows); the member and
//   its T are not determinable. No exe reference reaches this address.
struct CountedPtr { RefCounted* p; };

void __fastcall Release_0044c1a0(CountedPtr* self)
{
    RefCounted* obj = self->p;
    if (obj) {
        if (--obj->refcount == 0) {
            void (**vt)(void) = obj->vtbl;
            ((void (__fastcall*)(RefCounted*))vt[1])(obj);
        }
        self->p = 0;
    }
}