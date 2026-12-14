// CTCFollowed::GetFollowers(CRetailVector<CThing*>*) -- culls the dead entries of the follower list, then appends every follower thing to the caller's vector
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D5850, 90 bytes (`ret 4`).
// Callees: CTCFollowed::CullNullFollowers @ 0x006D5260, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, the retail vector's
// reallocating insert @ 0x00436AC0 (labelled "Vector_InsertN").
// Label: the chunk label "CParticleSystem::ClearAllDecals" is propagated; the body is CTCFollowed's (CullNullFollowers on
// `this`, Followers = list<CIntelligentPointer<CThing>> at +0x0c, PDB +12). Leaf named by role.
// Shape: STLport list walk (node data at +8), `out->push_back(follower.Get())` with the retail push_back inlined:
// the rvalue item is homed in the dead argument slot (`mov [esp+10h],eax`) and handed by reference to the
// grow path together with the empty SScalarTag temporary.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU body of the vector growth template (_M_insert_overflow, instantiated in retail's TU): reads the value through its const
//   reference into the new storage and never touches the empty tag (the landed push_back idiom).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00605ce0/respell/006d5850 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetFollowers@CTCFollowed@@QAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CTCFollowed.h"

void CTCFollowed::GetFollowers(std::vector<CThing*>& followers)
{
    CullNullFollowers();
    for (std::list<CIntelligentPointer<CThing> >::iterator it = Followers.begin(); it != Followers.end(); ++it)
        followers.push_back((*it).Get());
}
