// CTCShotDefinitionNymphFun::OnCollision(ECollideType type, const C3DVector& pos, const C3DVector& normal, CThing* other) -- on the first hit by a live shooter with the trap-spawner component (TC 0xF5), spawn its trap object at the hit point (on a live terrain-snapping thing: at that thing, raised one unit and dropped onto the ground below), make the shooter and its summons immune to the trap, trigger it, and mark the shot spent; then the base collision
// Leaf: ?OnCollision@CTCShotDefinitionNymphFun@NThingShot@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0) re-padded by-value maps +8.
// Naming wave 18: the interface-presence stand-in CTCBitset is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Retail: Fable.exe @ 0x007BDB66, 406 bytes (frame-pointer, `leave ; ret 0x10`; unaligned entry = /Os TU).
// Shape: /Os frame-pointer TU (`optimize("y",off)` + `("s",on)`); C3DVector has a user copy ctor and the implicit operator= (the pos copy goes through registers, the GetPos assignment through movsd); the empty name and the shooter's team are named locals in their own block so the team is read before the Create pushes; the trap component is left uninitialised when TC 0x7D is absent.
// Callees: GetPItem 0x00A01B50, IS_THING_ALIVE 0x0040DCE0 (__fastcall), std::bitset::test 0x00410DE0, LowerBound 0x0040F020, CThing::GetPos 0x004C73D0,
//   CTCBase::GetWorldMap 0x00686D30, CWorldMap::GetHeightZBelowPos 0x0063E480, CCharString ctor/dtor, CThingObject::Create 0x00703210 (__fastcall),
//   CTCTrapBase::SetThingAsImmune 0x0078839A / ManualTrigger 0x00788388, MakeSummonedCreaturesImmuneToTrap 0x0080F240 (__fastcall), base OnCollision 0x007BF510
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
class CTCBase;
#include "engine/C3DVector.h"
class CRightHandedSet;
class CCharString { public:
    void* m_data;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    virtual void v00();
    unsigned char _pad04[0x1c];
    std::bitset<274> TCBits;                                   // +0x20
    CInterfaceMap m_interfaces;                         // +0x44
    unsigned char _pad54[0x18];
    unsigned char Flags6c;                              // +0x6c (bit 3: snaps to terrain)
    unsigned char _pad6d[0x90 - 0x6d];
    signed char Team;                                   // +0x90
    const C3DVector& GetPos() const;               // 0x004C73D0
    FABLE_FORCEINLINE CTCBase* GetTC(long type)
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(key);
        return (it == map->end() || type < it->first ? map->end() : it)->second;
    }
};
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0040DCE0 (CThing*)
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
class CWorldMap { public: float GetHeightZBelowPos(const C3DVector& pos) const; };   // 0x0063E480
struct CTrapSpawnDef { unsigned char _pad[0x3c]; long TrapObjectType; };   // +0x3c
struct CTCTrapSpawner { unsigned char _pad[0x0c]; CTrapSpawnDef* Def; };   // TC 0xF5
class CThingObject : public CThing { public:
    static CThingObject* __fastcall Create(long type, const C3DVector& pos, long team, const CRightHandedSet* rh, unsigned long flags,
                                           const CCharString& name);   // 0x00703210
};
class CTCTrapBase { public:
    void SetThingAsImmune(CThing& thing);               // 0x0078839A
    void ManualTrigger();                               // 0x00788388
};
class CTCBase
{
public:
    virtual void v00();
protected:
    CWorldMap& GetWorldMap();   // 0x00686D30
};

enum ECollideType { };                                  // Ego_r.pdb enum (the value is only passed through here)
namespace NThingShot {
struct CTCShotDefinitionBase : public CTCBase {
    CThing* ParentThing;                                // +0x04
    unsigned char _pad08[0x28 - 0x08];
    CIntelligentPointer<CThing> PShooter;                   // +0x28
    virtual void OnCollision(ECollideType type, const C3DVector& pos, const C3DVector& normal, CThing* other);   // 0x007BF510 Ego_r.pdb / FableWin.pdb (UAE)
};
struct CTCShotDefinitionNymphFun : CTCShotDefinitionBase {
    unsigned char _pad30[0xa4 - 0x30];
    bool Spent;                                         // +0xa4
protected:
    public: virtual void OnCollision(ECollideType type, const C3DVector& pos, const C3DVector& normal, CThing* other); protected:   // MAE as its Ego_r siblings (FireballSpell, ForcePushBall)
};
}

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x0080F240 ?MakeSummonedCreaturesImmuneToTrap@CTCNymph@@SIXPAVCTCTrapBase@@@Z (was ?MakeSummonedCreaturesImmuneToTrap@@YIXPAVCTCTrapBase@@@Z)
class CTCNymph { public: static void __fastcall MakeSummonedCreaturesImmuneToTrap(CTCTrapBase*); };
void NThingShot::CTCShotDefinitionNymphFun::OnCollision(ECollideType type, const C3DVector& pos, const C3DVector& normal, CThing* other)
{
    if (!Spent) {
        if (IS_THING_ALIVE(PShooter.GetPItem())) {
            CThing* shooter = PShooter.GetPItem();
            if (shooter->TCBits.test(0xf5)) {
                long trapType = ((CTCTrapSpawner*)shooter->GetTC(0xf5))->Def->TrapObjectType;
                if (trapType > 0) {
                    C3DVector at = pos;
                    if (IS_THING_ALIVE(other) && (other->Flags6c & 8)) {
                        at = other->GetPos();
                        at.Z += 1.0f;
                        at.Z = GetWorldMap().GetHeightZBelowPos(at);
                    }
                    CThingObject* trapThing;
                    {
                        CCharString name("");
                        long team = PShooter.GetPItem()->Team;
                        trapThing = CThingObject::Create(trapType, at, team, 0, 0, name);
                    }
                    CTCTrapBase* trap;
                    if (trapThing->TCBits.test(0x7d))
                        trap = (CTCTrapBase*)trapThing->GetTC(0x7d);
                    trap->SetThingAsImmune(*PShooter.GetPItem());
                    trap->ManualTrigger();
                    CTCNymph::MakeSummonedCreaturesImmuneToTrap(trap);
                    Spent = true;
                }
            }
        }
    }
    CTCShotDefinitionBase::OnCollision(type, pos, normal, other);
}