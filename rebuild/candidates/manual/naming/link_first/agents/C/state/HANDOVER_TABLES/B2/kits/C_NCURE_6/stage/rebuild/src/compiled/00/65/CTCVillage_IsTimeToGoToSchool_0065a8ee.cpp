#include "fable_compiler.h"
#pragma optimize("s", on)
// CTCVillage::IsTimeToGoToSchool(CThingAICreature* child, const CWorld& world, bool run) -- true when the child's live school building is far enough away (capped) that, at its walk/run animation speed, it must set off now to arrive before its village's school start time
// Leaf: ?IsTimeToGoToSchool@CTCVillage@@QAE_NPAVCThingAICreature@@ABVCWorld@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065A8EE, 385 bytes (`leave ; ret 0Ch`); size TU (unaligned entry, ebp frame, argument
//   slots reused for locals): `optimize("s", on)` as the landed CTCVillage siblings (0x0065AC0E, 0x00658ACB).
// Identity: Ego_r.pdb + FableWin.pdb ?IsTimeToGoToSchool@CTCVillage@@QAE_NPAVCThingAICreature@@ABVCWorld@@_N@Z.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (twice, the child's WorkBuilding), IS_THING_ALIVE<CThingBuilding*>
//   0x0065D624 (`__fastcall`, Ego_r.pdb ??$IS_THING_ALIVE@PAVCThingBuilding@@@@...; engine/ThingAlive.h), CThing::GetPos 0x004C73D0
//   (twice), std::bitset<274>::test 0x00410DE0 and CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (inside the
//   expanded CThing::GetTC of the village member, FableWin.pdb ??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAV..@Z),
//   CTCVillageMember::GetPVillage 0x007EE540, CTCVillage::GetSchoolTimes(float&, float&) const 0x00658ACB,
//   CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CTCBase::GetWorld 0x00686A70 (protected const),
//   NCreatureMode::GetMovementSpeedFromAnimation(const CCharString&, const CThingCreatureBase&, const CMeshDataBank&)
//   0x00861C90 (`__fastcall`). Data: CMainGameComponent::ConstantFPS 0x01375550 (through the static inline
//   GetConstantFPS, FableWin.pdb ?GetConstantFPS@CMainGameComponent@@SIJXZ), "ST_RUN"/"ST_WALK", 5.0f, 70.0f.
// Shape (what each retail detail needed):
//   - The IS_THING_ALIVE temporary, the GetTC key and `start` all share the dead `child` argument slot [ebp+8]: VC7.1 packs
//     address-taken locals by scope, so start/end live in an inner block (function-scope start/end overlap the temporary
//     and push it into its own slot: frame 0x34 v 0x30, child in edi).
//   - The component pick `mov eax,[eax+4] ; mov ecx,eax` is the PDB's out-parameter GetTC<T>(T**) (here an ordinary member for this
//     one component, with the out-of-line bitset test); a pointer-returning GetTC loads straight into ecx.
//   - `push -1 ; je ; push "ST_RUN" ; jmp ; push "ST_WALK" ; call ctor` is two block-scope CCharString locals in an
//     if/else whose identical tails VC7.1 merges (one `?:` argument selects the literal into a register first; an
//     argument temporary is built after the GetWorld call); the string dies before the FPS multiply (speed spilled).
//   - `if (start > ratio) return false; return true;` gives retail's `test ah,41h ; jne` with the shared `xor al,al` block on
//     the fall-through (`return start <= ratio` emits the exact-NaN `jp` form).
//   - C3DVector operator- / GetMagnitude are `__forceinline`: in this size TU plain inline members stay calls (375v385).
// Layout: retail CThing UsingComponents (bitset<274>) +0x20, Components +0x44, Dead bit +0x91 (Ego_r +0x20/+0x48/+0xA1);
//   retail CThingAICreature WorkBuilding (CIntelligentPointer<CThingBuilding>) +0x170 (Ego_r +0x198; header debt, the
//   generated engine/CThingAICreature.h carries the Ego_r offsets); engine/CWorld.h PGameTimeManager +0x1C, PMainMeshBank
//   +0x3C; CGameTimeManager TimeStep +0x10.
#include "rebuild_abi.h"
#include "engine/CWorld.h"
#include <math.h>
#pragma intrinsic(sqrt)

class CTCBase;
class CTCVillageMember;
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing {
public:
    unsigned char      _pad00[0x20];
    std::bitset<274>   UsingComponents;         // +0x20
    CInterfaceMap      Components;              // +0x44 (first/last; the rest of the 0x10-byte map unused here)
    unsigned char      _pad54[0x3d];
    unsigned char      Dead : 1;                // +0x91 bit 0 (Ego_r.pdb CThing::Dead +0xA1)
    // for CTCVillageMember alone: as a member template it would leave a copy of 0x00660DD8 with other bytes in this object
    FABLE_FORCEINLINE bool GetTC(CTCVillageMember** out)
    {
        long type = TCI_VILLAGE_MEMBER;
        if (UsingComponents.test(type)) {
            ETCInterfaceType key = (ETCInterfaceType)type;
            CInterfaceMap* map = &Components;
            CInterfaceMap::value_type* it = map->LowerBound(key);
            if (it == map->end() || type < it->first)
                it = map->end();
            *out = (CTCVillageMember*)it->second;
            return true;
        }
        return false;
    }
    const C3DVector& GetPos() const;            // 0x004C73D0
    bool IsDead() const { return Dead; }
};
#define FABLE_RETAIL_IS_THING_ALIVE
// Inline-budget: FABLE_RETAIL_IS_THING_ALIVE_NOINLINE (shared header) -- the one IS_THING_ALIVE<CThingBuilding*> call: Fable.exe calls 0x0065D624;
//   without it the row is 387 bytes for 385.
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "engine/ThingAlive.h"                  // IS_THING_ALIVE<CThingBuilding*> 0x0065D624: the header's text (was a row-local one-line body)
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {
public:
    virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const;              // 0x00A01B50
private:
    CBaseObjectPointer* PData;
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
};
class CThingBuilding : public CThing { };
class CThingCreatureBase : public CThing { };
class CThingAICreature : public CThingCreatureBase {
public:
    unsigned char                       _pad94[0x170 - 0x94];
    CIntelligentPointer<CThingBuilding> WorkBuilding;   // +0x170
};
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_DAYSPEED
#include "engine/CGameTimeManager.h"
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#include "engine/CMainGameComponent.h"
namespace NCreatureMode {
float __fastcall GetMovementSpeedFromAnimation(const CCharString& name, const CThingCreatureBase& creature,
                                               const CMeshDataBank& bank);   // 0x00861C90
}
class CTCVillage;
class CTCVillageMember {
public:
    CTCVillage* GetPVillage() const;            // 0x007EE540
};
class CTCBase {
public:
    virtual ~CTCBase();
protected:
    CWorld& GetWorld() const;                   // 0x00686A70
};
class CTCVillage : public CTCBase {
public:
    bool GetSchoolTimes(float& start, float& end) const;   // 0x00658ACB
    bool IsTimeToGoToSchool(CThingAICreature* child, const CWorld& world, bool run);
};

bool CTCVillage::IsTimeToGoToSchool(CThingAICreature* child, const CWorld& world, bool run)
{
    if (!IS_THING_ALIVE(child->WorkBuilding.GetPItem()))
        return false;
    C3DVector position = child->GetPos();
    C3DVector school = child->WorkBuilding.GetPItem()->GetPos();
    float distance = (position - school).GetMagnitude();
    CTCVillageMember* member;
    if (!child->GetTC(&member))
        return false;
    CTCVillage* village = member->GetPVillage();
    if (!village)
        return false;
    {
        float start;
        float end;
        if (!village->GetSchoolTimes(start, end))
            return false;
        start /= world.PGameTimeManager_ptr->GetDaySpeed();
        float speed;
        if (run) {
            CCharString animation("ST_RUN");
            speed = NCreatureMode::GetMovementSpeedFromAnimation(animation, *child, *GetWorld().PMainMeshBank_Data);
        }
        else {
            CCharString animation("ST_WALK");
            speed = NCreatureMode::GetMovementSpeedFromAnimation(animation, *child, *GetWorld().PMainMeshBank_Data);
        }
        float frameSpeed = CMainGameComponent::GetConstantFPS() * speed;
        float travel = distance * 5.0f;
        if (travel > 70.0f)
            travel = 70.0f;
        if (start > travel / frameSpeed)
            return false;
        return true;
    }
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
