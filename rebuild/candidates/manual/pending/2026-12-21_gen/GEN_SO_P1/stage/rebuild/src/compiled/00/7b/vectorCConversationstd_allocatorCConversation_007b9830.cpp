// Leaf: ?DestroyElements_007b9830@Vec@@QAEXXZ
// Name: DestroyElements_007b9830 is a generated link-only name (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (DestroyElements) says what the body does. descriptive_names.tsv basis generated:link-only:self-only:template=_Vector_base::_M_clear|_Vector_base::~_Vector_base; later evidence replaces it.
//   Self-only collision rename (owner 2026-12-21 "Allow, link-fix only"): the old self ?Destroy@Vec@@QAEXXZ was a shared catalog label, also
//   defined at 0x00440A70, 0x00AF7210. Callers resolve through the alias table: they keep their spelling (?DestructSecondMember_007b9830@@YIXPAX@Z), which only this address
//   defines after the rename; that spelling is the callers' own unproven guess, kept as the other candidate.
//   The body equals several template members (_Vector_base::_M_clear, _Vector_base::~_Vector_base; * = matched only through descriptive rows); the member and
//   its T are not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 007b9870 agree_std vector<class CIntelligentPointer<class CThingObject>, class std::al.
//   The class token Vec is a pre-existing stand-in, kept because renaming it would move other symbols.
// ~vector<T>: destroy every element through its vtable slot 0 (flag arg 0, stride 8),
// then release the block. __fastcall this=ecx, no args.
struct Elem {
    virtual void Destroy(int flags);
    int extra;                       // stride 8
};
struct Vec {
    Elem* first;
    Elem* last;
    void DestroyElements_007b9830();
};
extern "C" void __cdecl free(void* block);   // 0x00BFEA14 (MSVCR71)
void Vec::DestroyElements_007b9830() {
    Elem* p = this->first;
    Elem* end = this->last;
    while (p != end) {
        p->Destroy(0);
        ++p;
    }
    if (this->first) free(this->first);
}