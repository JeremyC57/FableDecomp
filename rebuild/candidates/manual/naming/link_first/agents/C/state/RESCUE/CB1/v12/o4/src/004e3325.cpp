// CTCNymph::CTCNymph(CThing&) -- the component of a thing: no effects, no target
// Leaf: ??0CTCNymph@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E3325, 97 bytes, `ret 4`, compiled for size. Class table: 0x01242AD4 (RTTI .?AVCTCNymph@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCBase::CTCBase 0x00686800. The deleting destructor is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#define FABLE_RETAIL_CTCNYMPH_LIFETIME
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
class CNymphDef;
// Fidelity: scaffolding, not retail. The bodies of engine/CDefPointer.h, compiled for size as their homes 0x004D6B90 and 0x004D9B27 are. Members of a class template
// take the setting that stands at the end of the file, and there the deleting destructor of CIntelligentPointer<CThing> needs the command line's (home 0x004A9710).
#pragma optimize("s", on)
template<> FABLE_FORCEINLINE void CDefPointer<const CNymphDef>::Release()
{
    if (Object) {
        CDefPointeeBase* object = Object;
        if (--object->IVRefCount == 0) object->Delete();
        Object = 0;
    }
}
template<> FABLE_FORCEINLINE CDefPointer<const CNymphDef>::~CDefPointer() { Release(); }
template<> inline CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer() { }   // for size too: its deleting destructor (home 0x004D6915) is
#include "engine/CTCNymph.h"

CTCNymph::CTCNymph(CThing& thing)
    : CTCBase(thing)
{
}

#pragma optimize("", on)   // back to the command line, for the members of the class templates
