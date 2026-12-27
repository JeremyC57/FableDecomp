// CTCKraken::CTCKraken(CThing& parent) -- Kraken boss component: CTCBase(parent), a null def pointer, null intelligent pointers, empty explosion and tentacle lists, cleared strike state, phase and mode 0
// Leaf: ??0CTCKraken@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DEFA7, length 144 bytes. The class is known by the table that it stores, 0x01241B94 (retail RTTI .?AVCTCKraken@@).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10,
// the base constructor of std::list<CIntelligentPointer<CThing> > 0x004B8920 (x2).
// TU: both PDBs mark the destructor as compiler-generated. The compiler writes it (0x004E1437) and the deleting destructor (0x004E141B) into this file, beside the class table.
// Shape: compiled for size; the empty allocator of the lists stands in the top byte of the dead argument slot (`lea eax,[ebp+0Bh]`).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY
#define FABLE_RETAIL_CTCKRAKEN_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CKrakenDef;
// Fidelity: scaffolding, not retail. The bodies of engine/CDefPointer.h, compiled for size as their homes 0x004D6B08 and 0x004D9AAF are. Members of a class template
// take the setting that stands at the end of the file, and there the deleting destructor of CIntelligentPointer<CThing> needs the command line's (home 0x004A9710).
#pragma optimize("s", on)
template<> FABLE_FORCEINLINE void CDefPointer<const CKrakenDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0) object->Delete();
        Object = 0;
    }
}
template<> FABLE_FORCEINLINE CDefPointer<const CKrakenDef>::~CDefPointer() { Release(); }
#pragma optimize("", on)
#include "engine/CTCKraken.h"
typedef std::allocator<CIntelligentPointer<CThing> > CThingPointerAllocator;
extern template std::_List_base<CIntelligentPointer<CThing>, CThingPointerAllocator>::_List_base(const CThingPointerAllocator&);   // 0x004B8920, called out of line
#pragma optimize("s", on)

CTCKraken::CTCKraken(CThing& parent)
    : CTCBase(parent)
    , TentacleStrikeCounter(0)
    , TentacleReadyToStrike(false)
    , HeadTrackTarget(false)
    , HeadHasBeenHit(false)
    , LastStrikeTick(0)
    , KillBeamCounter(0)
    , Phase((EKrakenBossPhase)0)
    , Mode((EKrakenMode)0)
{
}

#pragma optimize("", on)   // back to the command line, for the members of the class templates
