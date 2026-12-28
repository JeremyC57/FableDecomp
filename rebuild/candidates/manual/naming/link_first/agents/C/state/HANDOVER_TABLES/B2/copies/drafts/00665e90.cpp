// CThingCreatureBase::IsPickPocketable() -- true when the creature def allows pick-pocketing, the hero is alive, the creature is not watching the hero, and the hero is within 2 units
// Leaf: ?IsPickPocketable@CThingCreatureBase@@QBE_NXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound) re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00665E90, 241 bytes (+15 int3), `ret`, bool in al.
// Callees: CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*) @ 0x00485815 (manifest names a propagated
//   CAbilityDef instantiation), CThing::GetPlayerManager @ 0x004C79F0 (`[g_0x013B8A1C]+0x30`), CPlayerManager::GetMainPlayer
//   @ 0x00449960, CPlayer::GetPControlledCreature @ 0x00487DC0, CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0
//   (the inlined GetInterface for CTCPerceiveThing, type 0x34 = bit 20 of the interface bitset word at +0x24),
//   CTCPerceiveThing::GetPerceivedThing @ 0x007446A0, CTCPerceiveThing::IsThingPerceived @ 0x00661600 (landed),
//   CThing::GetPos @ 0x004C73D0, GFWorld3DDistanceSmallerThan(const C3DVector&, const C3DVector&, float) @ 0x006614F0
//   (`__fastcall`), the def's virtual slot 1 (+4) at a zero count.
// Layout: retail CThing PBaseDef +0x70, dead flag +0x91 bit 0, interface bitset +0x20, interface map +0x44; CCreatureDef
//   PickPocketable +0xCA (PDB +0xDA).
// Shape: the sub-def out pointer is the zeroed `push ecx` word (the shared GetSubDef body in sight keeps its address from escaping,
//   so the def lives in ebp and the lookup key reuses the word); a null def skips to the single shared `return false` exit (no release); the success
//   path releases inline and returns `mov al,1`, every failure joins one release + `xor al,al`.
#include "fable_compiler.h"
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815), not a stand-in.
// Inline-budget: the noinline in those shared GetSubDef bodies -- retail calls 0x00485815 out of line; the body in sight tells VC7.1 that the out pointer does not escape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/C3DVector.h"
bool __fastcall GFWorld3DDistanceSmallerThan(const C3DVector& a, const C3DVector& b, float distance);   // 0x006614F0
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing;
class CThingPlayerCreature;
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;            // 0x00487DC0
};
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CThing { public:
    unsigned char  _pad0[0x20];
    unsigned long  m_presentBits[9];        // +0x20 std::bitset of interface types
    CInterfaceMap  m_interfaces;            // +0x44
    unsigned char  _pad54[0x1c];
    CDefClassBase* PBaseDef;                // +0x70
    unsigned char  _pad74[0x91 - 0x74];
    unsigned char  m_statusFlags;           // +0x91 (bit 0: dead)
    const C3DVector& GetPos() const;   // 0x004C73D0
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
protected:
    const CPlayerManager& PeekPlayerManager() const;   // 0x004C79F0
};
class CThingPlayerCreature : public CThing { };
class CTCPerceiveThing { public:
    const CThing* GetPerceivedThing() const;          // 0x007446A0 Ego_r/FableWin ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ (agentNF16)
    bool IsThingPerceived() const;   // 0x00661600
};
class CThingCreatureBase : public CThing { public:
    bool IsPickPocketable() const;
};

bool CThingCreatureBase::IsPickPocketable() const
{
    CDefPointer<const CCreatureDef> out;
    PBaseDef->GetSubDef(&out);
    if (out.Get() && out->PickPocketable) {
        CThing* hero = PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
        CTCPerceiveThing* perceive;
        if (hero && !(hero->m_statusFlags & 1) && GetInterface(&perceive, 0x34)) {
            if (perceive->GetPerceivedThing() != hero || !perceive->IsThingPerceived()) {
                if (GFWorld3DDistanceSmallerThan(GetPos(), hero->GetPos(), 2.0f))
                    return true;
            }
        }
    }
    return false;
}