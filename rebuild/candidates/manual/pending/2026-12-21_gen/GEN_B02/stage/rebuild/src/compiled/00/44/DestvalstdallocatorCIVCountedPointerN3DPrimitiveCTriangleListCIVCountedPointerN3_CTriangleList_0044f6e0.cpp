struct Counted { void* vtbl; long refs; };
// Leaf: ?Release_0044f6e0@@YIXPAUCIVCountedPointer@@@Z
// Name: Release_0044f6e0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Release) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::Release|CDefPointer::~CDefPointer|CIVCountedPointer::Release*|CIVCountedPointer::~CIVCountedPointer*; later evidence replaces it.
//   The body equals several template members (CDefPointer::Release, CDefPointer::~CDefPointer, CIVCountedPointer::Release*, CIVCountedPointer::~CIVCountedPointer*; * = matched only through descriptive rows); the member and
//   its T are not determinable. No exe reference reaches this address.
struct CIVCountedPointer { Counted* p; };

void __fastcall Release_0044f6e0(CIVCountedPointer* self)
{
    Counted* c = self->p;
    if (c) {
        if (--c->refs == 0) {
            (*(void (__fastcall**)(Counted*))((char*)c->vtbl + 4))(c);
        }
        self->p = 0;
    }
}