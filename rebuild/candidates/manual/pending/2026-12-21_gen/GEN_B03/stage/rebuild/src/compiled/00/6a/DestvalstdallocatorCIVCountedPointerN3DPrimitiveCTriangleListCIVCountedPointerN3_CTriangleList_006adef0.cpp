// CIVCountedPointer<T>::Release — drop the held ref, then clear the slot.
// Leaf: ?Release_006adef0@CIVCP@@QAEXXZ
// Name: Release_006adef0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Release) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::Release|CDefPointer::~CDefPointer|CIVCountedPointer::Release*|CIVCountedPointer::~CIVCountedPointer*; later evidence replaces it.
//   The body equals several template members (CDefPointer::Release, CDefPointer::~CDefPointer, CIVCountedPointer::Release*, CIVCountedPointer::~CIVCountedPointer*; * = matched only through descriptive rows); the member and
//   its T are not determinable. No exe reference reaches this address.
//   Sandwich (not evidence, fca37aa2b9): neighbours mix CDefPointer<CHeroCombatDef const> (0x006ADE10) and CDefPointer<CPlayerMovementDef const> (0x006ADE40, 0x006AE1C0); both T already have Release and ~CDefPointer elsewhere (0x0048AD60 / 0x0048C5A0, 0x00526210 / 0x00527430), so the sandwich contradicts itself.
//   The class token CIVCP is a pre-existing stand-in, kept because renaming it would move other symbols.
// __fastcall this=ecx, no args. this+0 = ctl block; block [0]=vptr, [4]=refcount.
struct Obj {
    virtual void v0();
    virtual void v1();      // slot 1 -> `mov eax,[ecx]; call [eax+4]`, this in ecx
    long rc;
};
struct CIVCP {
    Obj* p;
    void Release_006adef0();
};
void CIVCP::Release_006adef0() {
    Obj* cur = this->p;
    if (cur) {
        if (--cur->rc == 0) cur->v1();
        this->p = 0;
    }
}