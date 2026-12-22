#include "engine/C3DVector.h"
// Leaf: ?Remove_00c2af80@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z
// Name: Remove_00c2af80 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Remove) says what the body does. descriptive_names.tsv basis generated:link-only:template=PKCTRList::Remove; later evidence replaces it.
//   The body is an instance of PKCTRList<T>::Remove (masked bytes equal to its named rows); T not determinable.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.

struct Sub {
    virtual bool m00();
    virtual bool m04();
    virtual bool m08();
    virtual bool m0c();
    virtual bool m10();
    virtual bool m14();
    virtual bool Check(void* origThis, C3DVector* pos);   // slot 6 -> +0x18
};

class CTCCreatureNavigation { public:
    void* f0;
    Sub*  ParentThing;
};

bool __fastcall Remove_00c2af80(CTCCreatureNavigation* self, int /*edx*/, C3DVector* pos)
{
    return self->ParentThing->Check(self, pos);
}