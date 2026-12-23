// std::remove_copy_if(std::pair<CIntelligentPointer<const CThing>,NStealth::CDangerStatus>* first, std::pair<...>* last, std::pair<...>* result, CDeadDangerThing pred) -- copy the stealth danger entries whose thing is alive and whose status is set to result; returns the new end
// Flags: /Gr
// Leaf: ??$remove_copy_if@PAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@std@@PAU12@VCDeadDangerThing@?A0xcae9c638@@@std@@YIPAU?$pair@V?$CIntelligentPointer@$$CBVCThing@@@@VCDangerStatus@NStealth@@@0@PAU10@00VCDeadDangerThing@?A0xcae9c638@@@Z
// Retail: Fable.exe @ 0x00748D80, 129 bytes (/O2). Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50,
// SetPItem 0x00A01B90. Caller: CTCStealth::UpdateDangerInfo (0x00747C70, STLport `remove_if` inlined:
// find_if, then this remove_copy_if from the element after the hit).
// Shape: STLport `for (; first != last; ++first) if (!pred(*first)) { *result = *first; ++result; } return
// result;` over 16-byte pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> (pointer vptr +0,
// item +4; Ego_r.pdb CDangerStatus: EDangerStatus DangerStatus +8, long Timer +0xC). The anonymous-
// namespace predicate CDeadDangerThing removes an entry whose thing is gone, is dead (retail CThing flag
// byte +0x91 bit 0, as in the landed CThingDeadCreature/CThingSwitch models) or whose status is zero --
// GetPItem() is called once per test. The pair's implicit operator= is `SetPItem(GetPItem())` then the
// status words through a second induction pointer pair (+8). /Gr: first=ecx, last=edx (spilled to the
// `push ecx` slot), result + the empty predicate on the stack (`ret 8`).
// Name: the retail caller 0x00747C70 binds this address under this spelling (STLport 4.6, the predicate in the anonymous namespace; Ego_r.pdb CDeadDangerThing).
// Shared headers now: the row had its own pointer, pair and class models in a namespace of its own.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSTEALTH
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCStealth.h"

typedef std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> Elem;
namespace {
class CDeadDangerThing { public:
    bool operator()(const Elem& e) const
    {
        return e.first.Get() == 0 || e.first.Get()->IsDead() || e.second.DangerStatus == NStealth::DANGER_STATUS_NULL;
    }
};
}
template Elem* __fastcall std::remove_copy_if<Elem*, Elem*, CDeadDangerThing>(Elem*, Elem*, Elem*, CDeadDangerThing);
