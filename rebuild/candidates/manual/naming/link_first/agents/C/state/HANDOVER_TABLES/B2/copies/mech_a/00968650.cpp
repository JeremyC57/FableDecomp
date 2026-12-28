// CAIStateGroup_TavernKeeper::GetBar() -- collect the live tavern bars (TCI_TAVERN_BAR things) the pub owns into a local list and latch the first as PBar; false when the pub is dead, owns nothing, or owns no live bar
// Leaf: ?GetBar@CAIStateGroup_TavernKeeper@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00968650, 346 bytes, __fastcall, plain `ret`, no EH frame.
// Shape: FableWin.pdb /Od 0x02C46630 statement for statement (Ego_d locals this, bars, tc_thing_owner, objects, object_it): the
//   `if (IS_THING_ALIVE(PPub) && PPub->GetTC(&tc_thing_owner)) { ... } else return false;` structure (FableWin jumps over the else
//   at 0x02C46786) puts retail's shared return-false tail last; FableWin's two bars.size() ASSERTs are compiled out in release.
// Callees: malloc 0x00BFEA0E (STLport list head and nodes), CBaseIntelligentPointer GetPItem 0x00A01B50 / SetPItem 0x00A01B90 /
//   ctor 0x00A01B10 / dtor 0x00A01C10, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (inline GetTC<CTCThingOwner>),
//   ~_List_base<CThingObject*> 0x00792240 (out of line).
// Header opt-ins: new add-only FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_GETBAR (the member declaration); the rest existing.
// Pick-any: ??0?$CIntelligentPointer@VCThingObject@@@@QAE@PAVCThingObject@@@Z (bound 0x0065E133, landed row) and
//   ??_G?$CIntelligentPointer@VCThingObject@@@@UAEPAXI@Z (0x0065D7BA, landed row) are NEQ and not referenced by the leaf (retail
//   expands the temporary's ctor; the deleting destructor rides the vftable): this /O2 TU emits the plain copies (`mov eax,[esp+8] ;
//   push eax`), the owners are size-optimised (`push dword ptr [esp+8]`). Bound at HEAD: debt, queued (EXTRA_RULES 2026-11-21).
// Grade: RELOCATION_MATCH (b1208 run 20)
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNKEEPER_GETBAR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33   // 0x0065D7BA as in Fable.exe
#include "engine/CThingObject.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_TavernKeeper.h"
#include "engine/CTCThingOwner.h"
#include "engine/ThingAlive.h"

bool CAIStateGroup_TavernKeeper::GetBar()
{
    std::list<CThingObject*> bars;
    CTCThingOwner* tc_thing_owner;
    if (IS_THING_ALIVE(PPub) && PPub->GetTC(&tc_thing_owner)) {
        const std::list<CIntelligentPointer<CThing> >& objects = tc_thing_owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator object_it = objects.begin(); object_it != objects.end(); ++object_it) {
            if (IS_THING_ALIVE(*object_it) && (*object_it)->HasTC((ETCInterfaceType)0xb9))
                bars.push_back(GFDebugPDynamicCast((*object_it).Get(), (CThingObject*)0));
        }
    } else {
        return false;
    }
    if (bars.empty()) return false;
    PBar = CIntelligentPointer<CThingObject>(bars.front());
    return true;
}