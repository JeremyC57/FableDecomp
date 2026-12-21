// CIVCountedPointer<T>::Adopt — release the current ref, then take a raw pointer
// Leaf: ?Reset_00a3c990@CIVCP@@QAEXPAUObj@@@Z
// Name: Reset_00a3c990 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Reset) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::Reset|CIVCountedPointer::Reset; later evidence replaces it.
//   The body equals several template members (CDefPointer::Reset, CIVCountedPointer::Reset; * = matched only through descriptive rows); the member and
//   its T are not determinable. No exe reference reaches this address.
//   Neighbour (not a witness, B batch 3 / Q2): 00a3c900 agree_descriptive CIVCountedPointer<class C3DAnimationStateBase>.
//   The class token CIVCP is a pre-existing stand-in, kept because renaming it would move other symbols.
// WITHOUT adding a reference. __fastcall this=ecx, np=stack (ret 4).
struct Obj {
    virtual void v0();
    virtual void v1();      // slot 1 -> `mov eax,[ecx]; call [eax+4]`, this in ecx
    long rc;
};
struct CIVCP {
    Obj* p;
    void Reset_00a3c990(Obj* np);
};
void CIVCP::Reset_00a3c990(Obj* np) {
    Obj* cur = this->p;
    if (cur) {
        if (--cur->rc == 0) cur->v1();
        this->p = 0;
    }
    this->p = np;
}