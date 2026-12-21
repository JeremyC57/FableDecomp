#pragma optimize("s",on)
// Leaf: ?SetDynamicCast_007be798@CIVCP@@QAEXPBU1@@Z
// Name: SetDynamicCast_007be798 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (SetDynamicCast) says what the body does. descriptive_names.tsv basis generated:link-only:template=CDefPointer::SetDynamicCast; later evidence replaces it.
//   The body is an instance of CDefPointer<T>::SetDynamicCast (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 007be88c agree_pdb CDefPointer<class CFireballSpellLevelDef const>.
//   The class token CIVCP is a pre-existing stand-in, kept because renaming it would move other symbols.
// CIVCountedPointer<T>::Assign (GetMeshEffect family, 47B x7, template 0042a6c3).
// __fastcall this=ecx, other=stack (ret 4). #pragma optimize("s") (retail size peephole).
// The `this->p = 0` lives INSIDE the release branch (retail's je skips `and [esi],0`
// when cur==0), and it forces the later `o->p` reload since o may alias this.
struct Obj {
    virtual void v0();
    virtual void v1();      // vtable slot 1 -> `mov eax,[ecx]; call [eax+4]`, this in ecx
    long rc;
};
struct CIVCP {
    Obj* p;
    void SetDynamicCast_007be798(const CIVCP* o);
};
void CIVCP::SetDynamicCast_007be798(const CIVCP* o) {
    Obj* cur = this->p;
    if (cur != o->p) {
        if (cur) {
            if (--cur->rc == 0) cur->v1();
            this->p = 0;
        }
        Obj* np = o->p;
        this->p = np;
        if (np) ++np->rc;
    }
}