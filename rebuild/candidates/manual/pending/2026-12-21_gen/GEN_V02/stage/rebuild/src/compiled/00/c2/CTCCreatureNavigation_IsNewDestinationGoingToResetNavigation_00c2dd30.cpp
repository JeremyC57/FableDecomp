#include "engine/C3DVector.h"
// Leaf: ?Remove_00c2dd30@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z
// Name: Remove_00c2dd30 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Remove) says what the body does. descriptive_names.tsv basis generated:link-only:template=PKCTRList::Remove; later evidence replaces it.
//   The body is an instance of PKCTRList<T>::Remove (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00c2dd70 agree_descriptive PKCTRList<struct CSegment>.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
class CTCCreatureNavigation;

struct Inner {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool v6(CTCCreatureNavigation* a, C3DVector* b);   // offset 0x18
};

class CTCCreatureNavigation { public:
    void* field_0;
    Inner* ParentThing;
};

bool __fastcall Remove_00c2dd30(CTCCreatureNavigation* self, int /*edx*/, C3DVector* dest)
{
    return self->ParentThing->v6(self, dest);
}