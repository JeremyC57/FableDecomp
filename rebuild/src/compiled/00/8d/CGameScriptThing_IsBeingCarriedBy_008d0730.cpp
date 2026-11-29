// CGameScriptThing::IsBeingCarriedBy(const CCharString& name) const -- true when this live thing is being carried (its carryable component, kind 0x47, has a carrying component) and either no name is given or the carrier's script name equals `name`
// Naming (agentNF31, 2026-11-12): callee 0x00705170 respelled CTCCarryable::GetCarrier() -> GetPCarriedByThing() const returning
//   const CThing* (Ego_r.pdb 0x00725060 + FableWin.pdb 0x02603B60); the result is read through this row's flattened CThingRetail view.
// Leaf: ?IsBeingCarriedBy@CGameScriptThing@@UBE_NABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D0730, 233 bytes, `ret 4`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x3 on PThing), the const component-map LowerBound @
//   0x004365B0, CBasicString<char>::operator==(const char*) @ 0x004115A0 (inside CCharString == ""), CTCCarryable::
//   GetCarrier @ 0x00705170 (label "CGuiControlListBox::GetCurrentSelectedEntryData" is propagated), Compare @
//   0x00411570 (inside the inlined CCharString ==). Literal "" @ 0x0122D70E.
// Layout: engine/CGameScriptThing.h (PThing CIntelligentPointer<CThing> +0x0c); retail CThing: component bitset +0x20
//   (kind 0x47 = bit 7 of +0x28), component map +0x44, ScriptName +0x74 (Ego_r.pdb +0x84, retail 0x10 lower), Dead bit
//   +0x91; CTCCarryable (Ego_r.pdb) PCarryingTC +0x10.
// Shape: the alive / component / carried tests are nested ifs sharing the final `xor al,al` exit; the component is a
//   named local (ebx); the name test is one `return name == "" || name == carrier->ScriptName;` (int-style 1/0 exits).
//   The inline CCharString ==("") writes its null-data case as `if (strcmp(text, "") == 0) return true; return false;`
//   so VC threads the intrinsic strcmp's flags straight into the `||` (a plain `return strcmp(...) == 0;` merges a
//   `sete al`); the two-level CCharString == (identity, null tests, length, Compare) then loads Compare's edx first.
#include "fable_compiler.h"
#include <string.h>

class CBaseObject;
#pragma pack(push, 1)
template <class T> class CBasicString { public:                          // CBasicString<char>, 13 bytes
    char*         PData;                           // +0x00
    unsigned long StringLength;                    // +0x04
    unsigned long DataLength : 31;                 // +0x08
    bool          UseFastExtend : 1;               // +0x0c
    bool operator==(const char* text) const;       // 0x004115A0
};
#pragma pack(pop)
long __fastcall Compare_00411570(const char* a, const char* b);   // 0x00411570
class CCharStringData { public:
    CBasicString<char> Data;                         // +0x00 (text, length)
};
class CCharString {
public:
    CCharStringData* PStringData;                  // +0x00
    FABLE_FORCEINLINE bool operator==(const char* text) const
    {
        if (PStringData == 0) {
            if (strcmp(text, "") == 0)
                return true;
            return false;
        }
        return PStringData->Data == text;
    }
    FABLE_FORCEINLINE bool SameText(const CCharString& other) const
    {
        if (PStringData->Data.StringLength != other.PStringData->Data.StringLength)
            return false;
        return Compare_00411570(PStringData->Data.PData, other.PStringData->Data.PData) == 0;
    }
    FABLE_FORCEINLINE bool operator==(const CCharString& other) const
    {
        if (PStringData == other.PStringData)
            return true;
        if (PStringData && other.PStringData)
            return SameText(other);
        return false;
    }
};

struct CTCBase_Retail;
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> STCEntry_Retail;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:                             // the thing's component map at +0x44: a sorted vector of pairs
    STCEntry_Retail* m_pFirst;
    STCEntry_Retail* m_pLast;
    STCEntry_Retail* m_pEnd;
    const STCEntry_Retail* LowerBound(const ETCInterfaceType& kind) const;   // 0x004365B0 (the const instantiation)
    FABLE_FORCEINLINE CTCBase_Retail* Find(long kind) const
    {
        const STCEntry_Retail* it = LowerBound((ETCInterfaceType)kind);
        if (it == m_pLast || kind < it->first)
            it = m_pLast;
        return ((CTCBase_Retail*)it->second);
    }
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CTCMap_Retail;
struct CThingRetail {
    unsigned char  _pad00[0x20];
    unsigned long  m_tcMask[8];                    // +0x20: which component kinds the thing holds
    unsigned char  _pad40[4];
    CTCMap_Retail  m_tcs;                          // +0x44
    unsigned char  _pad50[0x24];
    CCharString    ScriptName;                     // +0x74
    unsigned char  _pad78[0x91 - 0x78];
    unsigned char  Dead : 1;                       // +0x91 bit 0
    unsigned char  _bits91 : 7;
    FABLE_FORCEINLINE bool HasTC(long kind) const
    {
        if (m_tcMask[kind >> 5] & (1UL << (kind & 31)))
            return true;
        return false;
    }
};
class CTCCarrying;
class CThing;   // the real class; CThingRetail below is this row's flattened view of it
class CTCCarryable { public:                              // component kind 0x47
    unsigned char _base[0x10];                     // CTCBase {vptr, ParentThing, flags} + ForceFragility
    CTCCarrying*  PCarryingTC;                     // +0x10
    const CThing* GetPCarriedByThing() const;      // 0x00705170 Ego_r / FableWin ?GetPCarriedByThing@CTCCarryable@@QBEPBVCThing@@XZ
};
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

// HP12 (RHP10-2, HP11 generator port_cgst12.py): the stand-in CGameScriptThing (flat CGameScriptThing) replaced by engine/CGameScriptThing.h's retail branch with the override list.
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptThing.h"
// HP12: the stand-in's in-class GetThing helper is written out at its three uses (`(CThingRetail*)PThing.GetPItem()`, PThing the
//   retail CIntelligentPointer<CThing> member +0x0c): a free inline helper emits a renamed non-PDB pick-any copy (R499-3b).

bool CGameScriptThing::IsBeingCarriedBy(const CCharString& name) const
{
    if (((CThingRetail*)PThing.GetPItem())) {
        if (!((CThingRetail*)PThing.GetPItem())->Dead) {
            CThingRetail* thing = ((CThingRetail*)PThing.GetPItem());
            if (thing->HasTC(0x47)) {
                CTCCarryable* carryable = (CTCCarryable*)thing->m_tcs.Find(0x47);
                if (carryable->PCarryingTC)
                    return name == "" || name == ((const CThingRetail*)carryable->GetPCarriedByThing())->ScriptName;
            }
        }
    }
    return false;
}