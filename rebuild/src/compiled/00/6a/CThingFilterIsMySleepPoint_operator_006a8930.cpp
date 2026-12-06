// CThingFilter_IsMySleepPoint::operator()(const CThing& thing) const -- a thing is the sleeper's sleep point when it is a single-person
// occupiable of occupy type OCCUPY_TYPE_SLEEP_POINT that is either unowned or owned by the sleeper
// Leaf: ??RCThingFilter_IsMySleepPoint@@QBE_NABVCThing@@@Z
// NF118 (PRIORITY q5143): Ego_r.pdb 0x005A48A0 + FableWin.pdb 0x01F95940 ??RCThingFilter_IsMySleepPoint@@QBE_NABVCThing@@@Z (the
//   thing by const reference), the spelling the landed callers 0x0092C8A0 / 0x00969FB0 bind.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A8930, length 162 bytes, `ret 4`, bool in al.
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const @ 0x004365B0 (TC 0xAC = CTCSinglePersonOccupiable, TC 0x33 =
//   CTCOwnedEntity), ?IsOfType@CTCSinglePersonOccupiable@@QBE_NW4EOccupyType@@@Z @ 0x0087C420 (Ego_r + FableWin), the
//   CIntelligentPointer<CThing>::Get inline (CBaseIntelligentPointer::GetPItem @ 0x00A01B50).
// Layout: CThingFilter_IsMySleepPoint (Ego_r.pdb, 4 bytes): Sleeper +0 (`CThing *`; no engine header models the class, declared here
//   as the landed no-header precedent); CTCOwnedEntity POwner +0x0D (engine/CTCOwnedEntity.h).
// Port (agent BEH28, 2026-12-06): the local CThing / CInterfaceMap / CTCSinglePersonOccupiable / CTCOwnedEntity models replaced by the
//   shared headers (CThing.h GETTC_EXPANDED PeekTC<T> and HasTC; CTCSinglePersonOccupiable.h _ISOCCUPIED + _ISOFTYPE; CTCOwnedEntity.h
//   GetPOwner). The callee 0x0087C420 is now bound as its PDB spelling (was the made-up non-const QAE form, NAME_FIXES BEH27 2).
// Shape: nested tests with one `return false` at the end, the unowned case `return true`, and the owner (a named local) compared and returned directly
//   (`xor edx,edx ; sete dl ; mov al,dl`; returning the comparison of the call result directly folds to `sub ; neg ; sbb`).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOCCUPIED
#define FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOFTYPE
#include "engine/CThing.h"
#include "engine/CTCSinglePersonOccupiable.h"
#include "engine/CTCOwnedEntity.h"

class CThingFilter_IsMySleepPoint {
public:
    bool operator()(const CThing& thing) const;                 // ??RCThingFilter_IsMySleepPoint@@QBE_NABVCThing@@@Z
private:
    CThing* Sleeper;                                            // +0x00
};

bool CThingFilter_IsMySleepPoint::operator()(const CThing& thing) const
{
    const CTCSinglePersonOccupiable* occupiable;
    if (thing.PeekTC(&occupiable) && occupiable->IsOfType(OCCUPY_TYPE_SLEEP_POINT)) {
        const CTCOwnedEntity* owned;
        if (thing.PeekTC(&owned)) {
            CThing* owner = owned->GetPOwner();
            return owner == Sleeper;
        }
        return true;
    }
    return false;
}
