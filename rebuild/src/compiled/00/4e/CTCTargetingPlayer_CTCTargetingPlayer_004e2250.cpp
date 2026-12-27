// CTCTargetingPlayer::CTCTargetingPlayer(CThing& thing) -- the targeting base, then no target: no request for a next one, empty target points and lists, no Z target,
//   zero targeted positions and four empty pointers
// Leaf: ??0CTCTargetingPlayer@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E2250, 186 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x0124280C (retail RTTI .?AVCTCTargetingPlayer@@).
// Calls: CTCTargetingBase::CTCTargetingBase(CThing&) 0x007F58E0, NPlayerTargeting::CTargetPoint::CTargetPoint() 0x004D7A76, CIntelligentPointer<CThing>::CIntelligentPointer(CThing*)
//   0x004A96F0, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10 (three times).
// Shape: compiled for size; every member is set in the initialiser list, in the order of declaration.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE   // the constructor from a thing 0x004A96F0 stays a call
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CTCTARGETINGPLAYER_VSLOTS
#define FABLE_RETAIL_CTCTARGETINGPLAYER_FRAMEUPDATE
#define FABLE_RETAIL_CTCTARGETINGPLAYER_MELEE
#define FABLE_RETAIL_CTCTARGETINGPLAYER_PROJECTILELOCK
#define FABLE_RETAIL_CTCTARGETINGPLAYER_GETTARGETEDPOS
#define FABLE_RETAIL_CTCTARGETINGPLAYER_ISTARGETEDTHINGINRANGE
#define FABLE_RETAIL_VT_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE           // ~vector 0x004E1AAF stays a call in the destructor
#pragma optimize("s", on)   // before the headers: CTargetPoint() 0x004D7A76 is size code too
#include "engine/CThing.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTargetingDef.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CTargetingDef;
// Fidelity: scaffolding, not retail. The bodies of engine/CDefPointer.h, compiled for size as their homes 0x004D6954 and 0x004D9947 are. Members of a class template
// take the setting that stands at the end of the file, and there the deleting destructor of CIntelligentPointer<CThing> needs the command line's (home 0x004A9710).
template<> FABLE_FORCEINLINE void CDefPointer<const CTargetingDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0) object->Delete();
        Object = 0;
    }
}
template<> FABLE_FORCEINLINE CDefPointer<const CTargetingDef>::~CDefPointer() { Release(); }
#include "engine/CTCTargetingPlayer.h"

CTCTargetingPlayer::CTCTargetingPlayer(CThing& thing)
    : CTCTargetingBase(thing), TargetNextThing(false), ForcedToHaveNoTarget(false), FrameSetAsTargetNextThing(-1), CurrentZTargetIndex(-1),
      TargetedPos(0.0f, 0.0f, 0.0f), OldTargetedPos(0.0f, 0.0f, 0.0f), PLastThreatenedThing(0), LockedOntoEnemy(false)
{
}

#pragma optimize("", on)   // back to the command line, for the members of the class templates
