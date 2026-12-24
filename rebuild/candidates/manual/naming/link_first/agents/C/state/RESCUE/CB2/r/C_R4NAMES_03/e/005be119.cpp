// public: virtual bool __thiscall NInventory::CTCInventoryBase::GetInventoryShoppingValidity(void)
// Leaf: ?GetInventoryShoppingValidity@CTCInventoryBase@NInventory@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BE119, 363 bytes.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s", on)
#include <math.h>
#pragma intrinsic(atan2, fmod)

class CTCBase;
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/C3DVector.h"
class C2DVector { public: float X, Y; C2DVector(float x, float y) : X(x), Y(y) { } };

class CThingCreatureBase : public CThing {
public:
    bool IsFreeToFinishAction() const;                            // 0x006621C0
    void FinishCurrentAction();                             // 0x00662650
};
class CThingPlayerCreature : public CThing { };

// Same-TU stand-ins: with these bodies visible VC7.1 sees that the pointer addresses and the lookup key do not
// escape, and packs the frame as retail did.
#pragma auto_inline(on)
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_THING_SPEED_OWNER            // 0x0040DCE0
#define FABLE_RETAIL_IS_THING_ALIVE_CREATUREBASE_SPEED_OWNER     // 0x005C05C0
#define FABLE_RETAIL_IS_THING_ALIVE_PLAYERCREATURE_SPEED_OWNER   // 0x0043DBD0
#include "engine/ThingAlive.h"
#pragma optimize("s", on)

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CTCShop { public:                                            // interface 0x53
    unsigned char _pad00[0x10];
    CIntelligentPointer<CThingCreatureBase> PKeeper;        // +0x10
};
struct CTCFacing {                                          // interface 2
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void v65();
    virtual void SetFacingAngle(float angle);               // slot 66 (+0x108)
    unsigned char _pad04[0x0c - 0x04];
    float X;                                                // +0x0C
    float Y;                                                // +0x10
};
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };             // 0x00487DC0
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
        // 0x00449970

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "engine/NInventory_CTCInventoryBase.h"

bool NInventory::CTCInventoryBase::GetInventoryShoppingValidity()
{
    bool valid = IS_THING_ALIVE(pBuildingThing);
    if (valid && IS_THING_ALIVE(pBuildingThing)) {
        CThing* keeper = pBuildingThing;
        CTCShop* shop;
        if (keeper->GetTC(TCI_SHOP, &shop)) {
            CThingCreatureBase* creature = (CThingCreatureBase*)shop->PKeeper.GetPItem();
            if (IS_THING_ALIVE(creature)) {
                if (creature->IsFreeToFinishAction())
                    creature->FinishCurrentAction();
                CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
                if (IS_THING_ALIVE(hero)) {
                    CTCFacing* facing;
                    creature->GetTC(TCI_PHYSICS, &facing);
                    const C3DVector& target = hero->GetPos();
                    const C2DVector& difference = C2DVector(target.X - facing->X, target.Y - facing->Y);
                    float angle = atan2(difference.X, difference.Y) * 0.15915494f;
                    if (angle < 0.0f || angle >= 1.0f) {
                        angle = (float)fmod((double)angle, 1.0);
                        if (angle < 0.0f)
                            angle += 1.0f;
                    }
                    facing->SetFacingAngle(angle);
                }
            }
        }
    }
    return valid;
}
