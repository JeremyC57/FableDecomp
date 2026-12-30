// Contract default (HP8 header health, 2026-11-29): the branch FABLE_RETAIL_BOAST_AREA_PASS27 + FABLE_RETAIL_DEF_CLASS_BASE needs FABLE_RETAIL_CTCBASE; its
// 4 landed includers supply them first (no includer's preprocessed text changes), so the header compiles alone
// (gen_port probe rows 0x008139B0).
#if defined(FABLE_RETAIL_BOAST_AREA_PASS27) && defined(FABLE_RETAIL_DEF_CLASS_BASE)
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#endif
#ifndef FABLE_ENGINE_CTCBOASTINGPODIUM_H
#define FABLE_ENGINE_CTCBOASTINGPODIUM_H
// Both original complete PDB classes and native slot9/field accesses; STLport map size0x10.
#include "engine/CTCBase.h"
#include "engine/CVectorMap.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
class CBoastingPodiumDef;
class CTCBoastingPodium:public CTCBase {
public:
#ifdef FABLE_RETAIL_CTCBOASTINGPODIUM_CTOR_PASS23
 // Both original PDB PUBLICs: ??0CTCBoastingPodium@@QAE@AAVCThing@@@Z.
 CTCBoastingPodium(CThing&);
#endif
#ifdef FABLE_RETAIL_BOAST_AREA_PASS27
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_BOASTING_PODIUM;}
 void OnHeroEnterBoastArea(long,bool,class CThingCreatureBase&);
 void OnHeroLeaveBoastArea(long,bool,class CThingCreatureBase&);
#endif
#ifdef FABLE_RETAIL_CTCBOASTINGPODIUM_ONCREATE
 // Opt-in (PLAN3 N2 S2_SPLIT26S, row 0x00813B70): Ego_r / FableWin ?OnCreate@CTCBoastingPodium@@UAEXXZ, the CTCBase slot-4 override
 // (??_7CTCBoastingPodium@@6B@ 0x0124346C slot 4). Declaration only; no layout change.
 virtual void OnCreate();
#endif
 virtual void FrameUpdate();
#ifdef FABLE_RETAIL_CTCBOASTINGPODIUM_ONHEROBOAST_ONE
 void OnHeroBoast(long,class CThingCreatureBase&);   // opt-in (row 0x00813C50): both PDBs, 0x00813C50. Declaration only.
#endif
private:
 long GetNumberOfActiveBoastingPositions()const;
 CVectorMap<long,CIntelligentPointer<CThing>,CKeyPairCompareLess<long,CIntelligentPointer<CThing> > > BoastingPositions;
 long LastPositionsWithBoastCount;
 unsigned long FrameBoastListFrom;
 bool BoastingActive;
 CDefPointer<const CBoastingPodiumDef> PDef;
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CTCBoastingPodium)==0x2c);
#endif
