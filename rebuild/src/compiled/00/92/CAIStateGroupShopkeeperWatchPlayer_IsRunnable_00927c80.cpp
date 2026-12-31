// CAIStateGroup_ShopkeeperWatchPlayer::IsRunnable() -- allow an open shop when its live hero is close or other customers are present; retail 0x00927c80, 287 bytes. Null/dead heroes and strict-distance misses take the other-customer path. The generated state-group header is absent, so the nonvirtual adapter uses shared CAIStateGroupBase/CAIBrain/CThingAICreature/CPlayer/CTCBase headers and documented native views. The creature interface map is at +0x44 (key 0x90); bit 0 at hero +0x91 is the dead flag. Callees: LowerBound 0x40f020, GetShopTC 0x798f50, IsOpeningHours 0x773950, GetAreOtherPeopleInShop 0x799a60, GetPlayerManager 0x8fcf90, GetMainPlayer 0x449970, GetHeroThing 0x487dc0, GetPosition 0x4c73d0, FindFreeGazePos 0x918880.
// Leaf: ?IsRunnable@CAIStateGroup_ShopkeeperWatchPlayer@@UAE_NXZ
// Name fix (PLAN3 S2_E2W, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CAIStateGroup_ShopkeeperWatchPlayer);
//   the local model declares it public virtual; the shared header engine/CAIStateGroupBase.h is taken on its retail branch
//   (FABLE_RETAIL_CAISTATEGROUPBASE, the polymorphic PDB base) in place of the flat view with its `void* __vftable` word (same layout).
// Flags: /Oa
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
#include <math.h>
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE   // the polymorphic PDB base (PLAN3 S2_E2W)
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingAICreature.h"
#include "engine/CPlayerManager.h"
#define CPlayer CPlayerPdb
#include "engine/CPlayer.h"
#undef CPlayer
#include "engine/CTCBase.h"
// NF155 (q4046): the position getter 0x004C73D0 is Ego_r.pdb / FableWin.pdb ?GetPos@CThing@@QBEABVC3DVector@@XZ (quarantine CThing
// opt-in below; was the stand-in CThingView::GetPosition returning a pointer).
#define FABLE_RETAIL_QUARANTINE_CTHING_GETPOS
#include "engine/_quarantine/CThing.h"

class CTCShop;
class CTCShopKeeper : public CTCBase { public:
    CTCShop* GetShopTC() const; // 0x00798f50   // naming step 3: ?GetShopTC@CTCShopKeeper@@QBEPAVCTCShop@@XZ (PDB access/const)
    bool GetAreOtherPeopleInShop(bool); // 0x00799a60
};
class CTCShop : public CTCBase { public: bool IsOpeningHours() const; }; // 0x00773950
// Naming (NF437, 2026-11-25): the LowerBound split -- CThing::Components (+0x44) is the real
//   CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<..> > of engine/CVectorMap.h (the typedef the landed AI rows use,
//   0x00929F10), so the call binds the established ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@...@@QAE... spelling at
//   0x0040F020; was the row-local stand-in CCreatureInterfaceMap (?LowerBound@CCreatureInterfaceMap@@QAEPAUCVectorMapEntry@@PAJ@Z).
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/C3DVector.h"
struct CThingLifeStateRetailView {
    unsigned char _nativePrefix[0x91];
    unsigned char AliveFlags;
};
class CThingPlayerCreature : public CThing { };
class CPlayer : public CPlayerPdb { public: CThingPlayerCreature* GetPControlledCreature() const; };   // 0x00487DC0
struct CWorldView;
extern float ShopkeeperWatchRadius; // 0x0138cb60
struct CAIStateGroup_ShopkeeperWatchPlayer : CAIStateGroupBase {
    virtual bool IsRunnable();
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00918880 ?FindFreeGazePos@CAIStateGroup_Gaze@@IAEPAVCThingGameObject@@XZ (was ?FindFreeGazePos@CAIStateGroup_ShopkeeperWatchPlayer@@QAEPAVCThing@@XZ)
class CThingGameObject;
struct CAIStateGroup_ShopkeeperWatchPlayer;
class CAIStateGroup_Gaze { public: protected: CThingGameObject* FindFreeGazePos(); public: friend struct ::CAIStateGroup_ShopkeeperWatchPlayer; };
bool CAIStateGroup_ShopkeeperWatchPlayer::IsRunnable()
{
    CThingAICreature* creature = PBrain->Creature;
    if ((*(unsigned int*)&creature->_pad_0x20[0x10] & 0x10000) != 0) {
        CInterfaceMap* interfaces = (CInterfaceMap*)&creature->_pad_0x20[0x24];   // +0x44 (the base-region pads merge in the retail STLport 4.6 header)
        ETCInterfaceType key = (ETCInterfaceType)0x90;
        CInterfaceMap::value_type* entry = interfaces->LowerBound(key);
        CInterfaceMap::value_type* end = interfaces->end();
        if (entry == end || entry->first > 0x90)
            entry = end;
        CTCShopKeeper* keeper = (CTCShopKeeper*)entry->second;
        if (keeper->GetShopTC() != 0) {
            unsigned char open;
            if (keeper->GetShopTC() && keeper->GetShopTC()->IsOpeningHours())
                open = 1;
            else
                open = 0;

            CPlayer* mainPlayer = &GetPlayerManager().GetMainPlayer();
            CThing* hero = mainPlayer->GetPControlledCreature();
            if (open) {
                if (hero != 0 && (((CThingLifeStateRetailView*)hero)->AliveFlags & 1) == 0) {
                    CTCShop* shop = keeper->GetShopTC();
                    CThing* shopThing = shop->ParentThing;
                    const C3DVector* shopkeeperPosition = &shopThing->GetPos();
                    const C3DVector* heroPosition = &hero->GetPos();
                    float dx = heroPosition->X - shopkeeperPosition->X;
                    float dy = heroPosition->Y - shopkeeperPosition->Y;
                    float dz = heroPosition->Z - shopkeeperPosition->Z;
                    float distance = sqrtf(dz * dz + dy * dy + dx * dx);
                    if (distance < ShopkeeperWatchRadius)
                        return reinterpret_cast<CThing*>(reinterpret_cast<CAIStateGroup_Gaze*>(this)->FindFreeGazePos()) != 0;
                }
                if (keeper->GetAreOtherPeopleInShop(false))
                    return reinterpret_cast<CThing*>(reinterpret_cast<CAIStateGroup_Gaze*>(this)->FindFreeGazePos()) != 0;
            }
        }
    }
    return false;
}