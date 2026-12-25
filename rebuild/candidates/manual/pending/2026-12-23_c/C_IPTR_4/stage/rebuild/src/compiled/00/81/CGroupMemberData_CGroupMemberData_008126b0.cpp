// CGroupMemberData::CGroupMemberData(const CGroupMemberData& other) -- copy constructor of a creature-group member record: the member's pointer, its active flag, joined and deactivated frames
// Leaf: ??0CGroupMemberData@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008126B0, 59 bytes, __fastcall `ret 4`, returns `this`.
// Identity (label correction): the catalog's "pair<CIntelligentPointer<CThing>,long><CIntelligentPointer<CThing>,int>" is
//   propagated. A CIntelligentPointer<const CThingAICreature> (vtable 0x01264BAC, RTTI
//   .?AV?$CIntelligentPointer@$$CBVCThingAICreature@@@@) + byte + two dwords = Ego_r.pdb CGroupMemberData (20 bytes:
//   PMember +0, IsActive +8, JoinedFrame +0xC, DeactivatedFrame +0x10); FableWin.pdb ??0CGroupMemberData@@QAE@ABV0@@Z.
//   It sits in the CTCCreatureGroup TU (the map<unsigned __int64, CGroupMemberData> _Cons_val is 0x00812840). No callers.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90.
// Shape: the memberwise copy (pointer copy constructor inline, then the byte and the two dwords).
class CBaseObject;
class CThing;
class CThingAICreature;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"

class CGroupMemberData {
public:
    CIntelligentPointer<const CThingAICreature> PMember;           // +0x00
    bool                                        IsActive;          // +0x08
    unsigned long                               JoinedFrame;       // +0x0C
    unsigned long                               DeactivatedFrame;  // +0x10
    CGroupMemberData(const CGroupMemberData& other);
};

inline CGroupMemberData::CGroupMemberData(const CGroupMemberData& other)
    : PMember(other.PMember), IsActive(other.IsActive), JoinedFrame(other.JoinedFrame), DeactivatedFrame(other.DeactivatedFrame)
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(class CGroupMemberData const & a0) { return new CGroupMemberData(a0); }   // Fidelity: scaffolding, not retail; unused: a call of the constructor, so that the compiler writes its copy
#pragma inline_depth()
}
