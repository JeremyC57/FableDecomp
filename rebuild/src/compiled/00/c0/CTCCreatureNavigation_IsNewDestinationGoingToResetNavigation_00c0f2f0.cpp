#include "engine/C3DVector.h"
// Leaf: ?Remove_00c0f2f0@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z
// Name: Remove_00c0f2f0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (Remove) says what the body does. descriptive_names.tsv basis generated:link-only:template=PKCTRList::Remove; later evidence replaces it.
//   The body is an instance of PKCTRList<T>::Remove (masked bytes equal to its named rows); T not determinable.
//   Neighbour (not a witness, B batch 3 / Q2): 00c0f270 agree_descriptive PKCTRList<struct CDriver>.
//   GameCODA 2.10 SDK searched (library bytes, strings, classes): no name.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).

class CTCCreatureNavigation;

struct Helper {
    virtual void  s0();
    virtual void  s1();
    virtual void  s2();
    virtual void  s3();
    virtual void  s4();
    virtual void  s5();
    virtual bool  slot6(CTCCreatureNavigation* outerThis, C3DVector* vec);
};

class CTCCreatureNavigation { public:
    void*   pad0;
    Helper* helper;   // +4
};

bool __fastcall Remove_00c0f2f0(CTCCreatureNavigation* self, int /*edx*/, C3DVector* dest)
{
    return self->helper->slot6(self, dest);
}