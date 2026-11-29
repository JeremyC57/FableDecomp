// CGameScriptThing::MsgIsKilledBy(const CCharString& killer) const -- whether a "killed" message (type 9) aimed at this thing exists and the killer matches: any killer for an empty name, else the live originator whose script name equals the given one
// Leaf: ?MsgIsKilledBy@CGameScriptThing@@UBE_NABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D04E0, length 299 bytes (+ int3 padding), `ret 4`.
// Signature from Ego_r.pdb: ?MsgIsKilledBy@CGameScriptThing@@UBE_NABVCCharString@@@Z (vtable slot 18).
// Callees: CMessageEventManager::FindMostRecentMessage<CFilter_Bind2<IsOfType, IsTargettedAtThing>> @ 0x008D46D0 (the landed
//   MsgWhoKilledMe 0x008D0610 filter), CBasicString<char>::operator==(const char*) @ 0x004115A0 ("" @ 0x0122D70E), the
//   strcmp intrinsic, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3), CThing::GetScriptThing @ 0x004C7E50 (by value),
//   the script thing's slot 1 GetName, the CCharString compare @ 0x00411570 (__fastcall; its landed body compiled above as a
//   same-TU stand-in), ~CScriptThing @ 0x004AA840.
// Layout: engine/CGameScriptThing.h (ThingUID +0x18, World +0x44), engine/CWorld.h (PMessageEventManager_Data +0x60);
//   CMessageEvent POriginator +0x48; retail CThing ThingTypeFlags +0x6c, Dead bit +0x91.
// Shape: the MsgWhoKilledMe filter frame and typed-originator test (zero mask copied to a local: the dead store into the
//   dead `killer` slot plus `xor cl,cl ; jne`); the empty-name test is hand-split in the caller (strcmp("", "") on the
//   unassigned case, the block compare otherwise -- the landed SetButton1OverrideText 0x0048F7C0 form), every hit
//   `goto`-joined to one true exit; the GetScriptThing temporary exists only on the last `&&` arm, so VC keeps its
//   destruction flag in the first frame word and the comparison's result in bl.
#include "fable_compiler.h"
#include <string.h>
#include "engine/CWorld.h"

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
    FABLE_FORCEINLINE bool operator==(const CCharString& other) const
    {
        if (PStringData == other.PStringData)
            return true;
        if (PStringData && other.PStringData && PStringData->Data.StringLength == other.PStringData->Data.StringLength)
            return Compare_00411570(PStringData->Data.PData, other.PStringData->Data.PData) ? false : true;
        return false;
    }
};

#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
class CBaseObject;
struct CThingRetail {
    enum { ThingTypeMask = 0 };
    unsigned char _pad00[0x6c];
    unsigned long ThingTypeFlags;                       // +0x6c
    unsigned char _pad70[0x91 - 0x70];
    unsigned char Dead : 1;                             // +0x91 bit 0
    unsigned char _bits91 : 7;
};
template <class T> inline bool IsThingOfType(const CThingRetail* const& thing)
{
    unsigned long mask = T::ThingTypeMask;
    return (thing->ThingTypeFlags & mask) == mask;
}
// HP12: the local CBaseIntelligentPointer model -> engine/CIntelligentPointer.h (retail branch: vptr +0, PData +4; GetPItem 0x00A01B50);
//   its in-class GetPTypedItem helper is written out at its one use (a free inline helper emits a renamed non-PDB pick-any copy, R499-3b).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CMessageEvent { public:
    unsigned char           _pad00[0x48];
    CBaseIntelligentPointer POriginator;                // +0x48
    CBaseIntelligentPointer PTarget;                    // +0x50
};
class CMessageEventFilter_IsOfType { public:
    long Type;
    CMessageEventFilter_IsOfType(long type) : Type(type) { }
};
class CMessageEventFilter_IsTargettedAtThing { public:
    unsigned __int64 UID;
    CMessageEventFilter_IsTargettedAtThing(unsigned __int64 uid) : UID(uid) { }
};
template <class A, class B> class CFilter_Bind2 { public:
    const A* m_pFirst;
    const B* m_pSecond;
    CFilter_Bind2(const A& a, const B& b) : m_pFirst(&a), m_pSecond(&b) { }
};
template <class A, class B> inline CFilter_Bind2<A, B> operator&&(const A& a, const B& b) { return CFilter_Bind2<A, B>(a, b); }
typedef CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_IsTargettedAtThing> CKilledMeFilter;
class CMessageEventManager { public:
    CMessageEvent* FindMostRecentMessage(const CKilledMeFilter& filter);   // 0x008D46D0
};

// HP12 (RHP10-2, HP11 generator port_cgst12.py): the stand-in CGameScriptThing (flat CGameScriptThing) replaced by engine/CGameScriptThing.h's retail branch with the override list.
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CGameScriptThing.h"

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x004C7E50 ?GetScriptThing@CThing@@QBE?AVCScriptThing@@XZ (was ?GetScriptThing@CThingRetail@@QBE?AVCScriptThing@@XZ)
class CThing { public: CScriptThing GetScriptThing() const; };
bool CGameScriptThing::MsgIsKilledBy(const CCharString& killer) const
{
    CMessageEventManager* messages = World->PMessageEventManager_Data;
    CMessageEvent* message = messages->FindMostRecentMessage(
        CMessageEventFilter_IsOfType(9) && CMessageEventFilter_IsTargettedAtThing(ThingUID));
    if (message) {
        if (killer.PStringData == 0) {
            if (strcmp("", "") == 0)
                goto killed;
        } else if (killer.PStringData->Data == "")
            goto killed;
        CThingRetail* thing = ((message->POriginator.GetPItem() != 0 && IsThingOfType<CThingRetail>((CThingRetail*)message->POriginator.GetPItem())) ? (CThingRetail*)message->POriginator.GetPItem() : 0);
        if (thing && !thing->Dead && killer == reinterpret_cast<const CThing*>(thing)->GetScriptThing().GetName())
            goto killed;
    }
    return false;
killed:
    return true;
}