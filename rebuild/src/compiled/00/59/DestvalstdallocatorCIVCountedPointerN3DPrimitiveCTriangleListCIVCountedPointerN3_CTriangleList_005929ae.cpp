#pragma optimize("s",on)
// Leaf: ?Release_005929ae@CIVCP@@QAEXXZ
// Name: Release_005929ae is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Release) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::Release*|CDefPointer::~CDefPointer; later evidence replaces it.
//   The body equals several template members (CDefPointer::Release*, CDefPointer::~CDefPointer; * = matched only through descriptive rows); the member and
//   its T are not determinable. No exe reference reaches this address.
//   Neighbour (not a witness, B batch 3 / Q2): 00592962 agree_std CDefPointer<class CContextSensitiveItemDef const>.
//   The class token CIVCP is a pre-existing stand-in, kept because renaming it would move other symbols.
// CIVCountedPointer<T>::Release — drop the held ref, then clear the slot.
// __fastcall this=ecx, no args. this+0 = ctl block; block [0]=vptr, [4]=refcount.
struct Obj {
    virtual void v0();
    virtual void v1();      // slot 1 -> `mov eax,[ecx]; call [eax+4]`, this in ecx
    long rc;
};
struct CIVCP {
    Obj* p;
    void Release_005929ae();
};
void CIVCP::Release_005929ae() {
    Obj* cur = this->p;
    if (cur) {
        if (--cur->rc == 0) cur->v1();
        this->p = 0;
    }
}