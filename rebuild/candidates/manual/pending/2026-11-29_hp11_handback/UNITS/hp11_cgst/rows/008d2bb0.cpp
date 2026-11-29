// CGameScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& name) const -- whether this live thing was hit by any special ability (entity event 27) during the current script frame interval from a live performer whose script name matches (any for an empty name)
// Levers: `EventNode* n = 0;` defined before `last`/`current` (loop written `for (n = ...)`), so the join after the conditionally destroyed CScriptThing temporary reloads esi (node) before edi (events): VC7.1 reload order follows variable definition order (as 0x008D19A0)
// Leaf: ?MsgIsHitByAnySpecialAbilityFrom@CGameScriptThing@@UBE_NABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line). Also: the engine/CCountedPointer.h include moved up to the header include (the header needs it first); the local's flattened PImp_Data / PImp_Info reads are the header's by-value PImp (CCountedPointer<CScriptThing>) .Data / .Info (+0x04 / +0x08).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in QuestManager (0x013B89FC) is the private static CCountedPointer<CQuestManager>
//   CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D2BB0, 480 bytes (sibling of the matched MsgIsTriggeredBy 0x008D0C50), `ret 4` (`?MsgIsHitByAnySpecialAbilityFrom@CGameScriptThing@@UBE_NABVCCharString@@@Z`).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, the component LowerBound 0x004365B0 (TC type 0x42, CTCEntityEvents),
//   CThing::GetScriptThing 0x004C7E50 (by value), CBasicString<char>::operator==(const char*) 0x004115A0 ("" 0x0122D70E),
//   the CCharString compare 0x00411570 (__fastcall, same-TU stand-in), ~CScriptThing 0x004AA840; the static empty
//   CCharString 0x0143E8EC for a handle with no implementation.
// Layout: engine/CGameScriptThing.h (PThing +0x0c), engine/CTCEntityEvents.h (Events list +0x0c), engine/CSpawnedFuncBase.h
//   (LastScriptFrame +0x18, CurrentScriptFrame +0x1c); retail CThing UsingComponents[2] +0x28, Components +0x44, Dead bit +0x91
//   (the landed MsgExpressionPerformedTo 0x008D1CA0 model); event WorldFrame +4, originator pointer +8.
// Shape: the MsgExpressionPerformedTo frame/interval walk; the CScriptThing temporary is a named local whose inline
//   devirtualised GetName (slot 1) forwards to the pimpl or the static empty name; the empty-name test is hand-split
//   (strcmp("", "") / block compare) as in the landed MsgIsKilledBy 0x008D04E0; both hits return true directly. The
//   component key is a TEMPORARY (`LowerBound(66)` through the const-long reference): a named `long key` keeps its own
//   frame word, so the events pointer (spilled around the inline repe cmpsb) cannot reuse it and the frame grows by 4.
#include "fable_compiler.h"
#include <string.h>
#include "engine/CTCEntityEvents.h"
#include "engine/CSpawnedFuncBase.h"

#pragma pack(push, 1)
template <class T> class CBasicString { public:                               // CBasicString<char>, 13 bytes
    char*         PData;                                // +0x00
    unsigned long StringLength;                         // +0x04
    unsigned long DataLength : 31;                      // +0x08
    bool          UseFastExtend : 1;                    // +0x0c
    bool operator==(const char* text) const;            // 0x004115A0
};
class CCharStringData { public:                                // 17 bytes
    CBasicString<char> Data;                              // +0x00
    long             NoRefs;                            // +0x0d
};
#pragma pack(pop)
#pragma auto_inline(off)
long __fastcall Compare_00411570(const char* a, const char* b)   // 0x00411570 (the landed body)
{
    for (;;) {
        char ca = *a;
        if (ca == 0 && *b == 0)
            return 0;
        char cb = *b;
        if (ca < cb)
            return -1;
        if (ca > cb)
            return 1;
        ++a;
        ++b;
    }
}
#pragma auto_inline(on)
class CCharString { public:
    CCharStringData* PStringData;
    FABLE_FORCEINLINE bool operator==(const char* text) const
    {
        if (PStringData == 0) {
            if (strcmp(text, "") == 0)
                return true;
            return false;
        }
        return PStringData->Data == text;
    }
    FABLE_FORCEINLINE bool operator==(const CCharString& other) const
    {
        if (PStringData == other.PStringData)
            return true;
        if (PStringData && other.PStringData && PStringData->Data.StringLength == other.PStringData->Data.StringLength)
            return Compare_00411570(PStringData->Data.PData, other.PStringData->Data.PData) ? false : true;
        return false;
    }
};
extern CCharString g_EmptyString;                       // 0x0143E8EC

struct CScriptThingImp {                                // vtable view of the pimpl object
    virtual void v0();
    virtual const CCharString& GetName() const;         // slot 1
};
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"

class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> ComponentEntry;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    ComponentEntry *Start, *Finish, *Capacity;
    const ComponentEntry* LowerBound(const ETCInterfaceType& key) const;   // 0x004365B0
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > ComponentMap;
struct CThingNative {
    void* VTable; unsigned char Base[0x1c]; unsigned int UsingComponents[9]; ComponentMap Components;
    unsigned char Metadata[0x41]; unsigned char LifeFlags;
    FABLE_FORCEINLINE CTCEntityEvents* GetEvents()
    {

        ComponentMap* map = &Components;
        const ComponentEntry* it = map->LowerBound((ETCInterfaceType)66);
        const ComponentEntry* end = map->Finish;
        return static_cast<CTCEntityEvents*>(((void*)(it == end || it->first > 66 ? end : it)->second));
    }
};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct PointerView : CBaseIntelligentPointer {
    CThingNative* Get() const { return reinterpret_cast<CThingNative*>(GetPItem()); }
};
struct ScriptBaseNative { unsigned char Containers[0x2c]; CSpawnedFuncBase* PActiveThread; };
struct ActiveQuest { unsigned char State[8]; ScriptBaseNative* Script; };
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CQuestManager
    static CCountedPointer<T> PClass;                                // 0x013B89FC ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@SIAAVCQuestManager@@XZ (inline)
};
class CQuestManager { public: unsigned char State[0x88]; ActiveQuest* PQuestCurrentlyRunning; };
FABLE_FORCEINLINE long LastFrame(ActiveQuest* q) { return q && q->Script ? q->Script->PActiveThread->LastScriptFrame : 0; }
FABLE_FORCEINLINE long CurrentFrame(ActiveQuest* q) { return q && q->Script ? q->Script->PActiveThread->CurrentScriptFrame : 0; }

struct EventBase {
    virtual ~EventBase();
    virtual long GetType() const = 0;                   // slot 1
    long WorldFrame;                                    // +0x04
};
struct OriginatorEvent : EventBase {
    PointerView POriginator;                            // +0x08
};
FABLE_FORCEINLINE bool IsThingAlive(const CThingNative* thing) { return thing && !(thing->LifeFlags & 1); }
struct CSpecialAbilityEvent : EventBase {               // type 27
    unsigned char _pad08[0x14 - 0x08];
    bool          Aggressive;                           // +0x14
};
struct EventNode { EventNode* Next; EventNode* Previous; EventBase* Data; void* Info; };
struct EventList { EventNode* Head; };

// HP11 (RHP10-2): the stand-in CGameScriptThing (flat CGameScriptThing) replaced by engine/CGameScriptThing.h's retail branch with the override list.
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#include "engine/C3DVector.h"
#include "engine/CGameScriptThing.h"

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x004C7E50 ?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ (was ?GetScriptThing@CThingNative@@QBE?AVCScriptThing@@XZ)
class CThing { public: CScriptThing GetScriptThing() const; };
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00810FC0 ?GetPHitBy@CEventHitBase@NEntityEvents@@QBEPAVCThing@@XZ (was ?GetPPerformer@CSpecialAbilityEvent@@QBEPAUCThingNative@@XZ)
namespace NEntityEvents { class CEventHitBase { public: CThing* GetPHitBy() const; }; }
bool CGameScriptThing::MsgIsHitByAnySpecialAbilityFrom(const CCharString& name) const
{
    const PointerView* p = reinterpret_cast<const PointerView*>(&PThing);
    if (p->Get() && !(p->Get()->LifeFlags & 1)) {
        EventNode* n = 0;
        long last = LastFrame(CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().PQuestCurrentlyRunning);
        long current = CurrentFrame(CTBaseSingletonNoDefaultAlloc<CQuestManager>::Get().PQuestCurrentlyRunning);
        CThingNative* thing = p->Get();
        if (thing->UsingComponents[2] & 4) {
            CTCEntityEvents* events = thing->GetEvents();
            for (n = reinterpret_cast<EventList*>(events->Events)->Head->Next; n != reinterpret_cast<EventList*>(events->Events)->Head; n = n->Next) {
                EventBase* e = n->Data;
                if (e->GetType() == 27 && e->WorldFrame > last && e->WorldFrame <= current) {
                    CSpecialAbilityEvent* ability = static_cast<CSpecialAbilityEvent*>(e);
                    bool hit = name == "" || (IsThingAlive(reinterpret_cast<CThingNative*>(reinterpret_cast<const NEntityEvents::CEventHitBase*>(ability)->GetPHitBy())) && reinterpret_cast<const CThing*>(reinterpret_cast<CThingNative*>(reinterpret_cast<const NEntityEvents::CEventHitBase*>(ability)->GetPHitBy()))->GetScriptThing().GetName() == name);
                    if (hit)
                        return true;
                }
            }
        }
    }
    return false;
}