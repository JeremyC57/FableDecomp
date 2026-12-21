#pragma optimize("s",on)
// Leaf: ?Release_0044eb34@@YIXPAUCIVCountedPointer@@PAX@Z
// Name: Release_0044eb34 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Release) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::Release*|CDefPointer::~CDefPointer; later evidence replaces it.
//   The body equals several template members (CDefPointer::Release*, CDefPointer::~CDefPointer; * = matched only through descriptive rows); the member and
//   its T are not determinable. No exe reference reaches this address.
struct CountedObj { void (__fastcall **vtbl)(CountedObj*); long refcount; };
struct CIVCountedPointer { CountedObj* obj; };

void __fastcall Release_0044eb34(CIVCountedPointer* self, void* alloc)
{
    CountedObj* o = self->obj;
    if (o) {
        if (--o->refcount == 0) {
            o->vtbl[1](o);
        }
        self->obj = 0;
    }
}