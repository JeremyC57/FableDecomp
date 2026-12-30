from pre import SD,AI
from b3 import *
import re
t=rd('0090c2d0'); a=t.index('#define'); wr('0090c2d0','''// CAIStateGroup_MinionGuardFollowPlayer::IsStillValidInternal(bool) -- a guard goes on following the living player only while the player is inside a building of the guard's village: a trespassable building must be a shop, any other
//   must not be one and must have living spaces; the village's next follow frame must have come; a house of the player that is no shop does not count
// Leaf: ?IsStillValidInternal@CAIStateGroup_MinionGuardFollowPlayer@@MBE_N_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090C2D0, 614 bytes, `ret 4` (virtual).
// Callees: CWorld::PeekMyPlayer 0x0049D9D0, CPlayer::GetPControlledCreature 0x00487DC0, CVectorMap::LowerBound 0x0040F020 (GetTC expanded: 0x75 on the player, 0x23, 0xBD and 0xD5), CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CTCVillageMember::GetPVillage 0x007EE540 (twice), CThingBuilding::PeekPSimDefinition 0x0082D2D0 (twice), CAIStateGroupBase::GetWorld 0x008FCFC0, CWorld::GetFrame 0x0049D870.
// Classes: the shared headers. The player's component 0x75 is CTCVolumeContainmentTracker (the thing he is inside), 0xBD CTCTrespassable, 0xD5 CTCBuyableHouse.
'''+t[a:])
t=rd('00946b50'); 
wr('00946b50','''// CAIStateGroup_LightHomeCandle::IsRunnable() -- refresh the candle to tend from the living home building, unless the building's sim definition has property bit 5 (a work candle is not asked for it); then runnable while that candle
//   is alive and needs changing
// Leaf: ?IsRunnable@CAIStateGroup_LightHomeCandle@@MAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00946B50, 252 bytes (+ int3 padding), slot 11 of the class table 0x0128BDBC.
// Callees: the own virtual slots 14 (GetBuilding 0x00946650) and 16 (IsWorkCandle 0x0090002C), CThingBuilding::PeekPSimDefinition 0x0082D2D0, GetCandleInBuildingNeedingChanging 0x00946AE0,
//   IsCandleInNeedOfChanging 0x00946730, CBaseIntelligentPointer's constructor / SetPItem / GetPItem / destructor 0x00A01B10 / 0x00A01B90 / 0x00A01B50 / 0x00A01C10.
// Classes: the shared headers; the state group is written here because engine/CAIStateGroup_LightHomeCandle.h does not declare the two private members that are called.
'''+SD+AI+'''#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "fable_compiler.h"
#include "engine/CSimBuildingDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

class CAIStateGroup_LightHomeCandle : public CAIStateGroupBase { public:
    CIntelligentPointer<CThing> PCandle;                                    // +0x14
protected:
    virtual bool IsRunnable();                                              // slot 11
    virtual void Update();                                                  // slot 12
    virtual void InitStateGroup(const CWorld&, CThingAICreature&);          // slot 13
    virtual CThingBuilding* GetBuilding();                                  // slot 14, 0x00946650
    virtual bool ShouldBeLit() const;                                       // slot 15
    virtual bool IsWorkCandle();                                            // slot 16, 0x0090002C
private:
    CThing* GetCandleInBuildingNeedingChanging(CThingBuilding& building) const;   // 0x00946AE0
public:
    bool IsCandleInNeedOfChanging(CThing* candle);                          // 0x00946730
};

inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& thing)
{
    if (thing.Get() != 0) {
        if (!thing->IsDead())
            return true;
    }
    return false;
}

bool CAIStateGroup_LightHomeCandle::IsRunnable()
{
    CThingBuilding* building = GetBuilding();
    if (building && !building->IsDead()) {
        if (!IsWorkCandle()) {
            CDefPointer<const CSimBuildingDef> def = building->PeekPSimDefinition();
            if (def.Get() && (def->Property & 0x20))
                return false;
        }
        PCandle = GetCandleInBuildingNeedingChanging(*building);
    }
    return IS_THING_ALIVE(PCandle) && IsCandleInNeedOfChanging(PCandle.Get());
}''')
