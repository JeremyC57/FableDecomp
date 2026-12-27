// CV_BordelloScript::Init() -- reset the bordello quest state: all hero/bordello flags, the client count and slots, the village handle (to an empty script thing) and the beer state
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E399D0, length 195 bytes (208 with padding); vtable slot at 0x012E38BC.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 / CBaseClass::~CBaseClass @ 0x0099A2E0 (the temporary's base), the count block's destroy
// hook (`call [block+4]`, object [block+8] in ecx), operator delete @ 0x00BFE9BC.
// Layout (retail = Ego_r.pdb CV_BordelloScript - 0x14): HeroPartying +0x48 .. HeroFoundDeedsLocation +0x50,
// ClientsAlive +0x54, ClientInUse[3] +0x58, BordelloVillage (CScriptThing, vtable 0x01238C8C) +0x5c,
// WearingWhoreWig +0x68, HadSex +0x69, BeersDrunk +0x6c, BeerSetToDPad +0x70.
// Shape: the stores follow the source order (HadSex first, WearingWhoreWig between ClientsAlive and the slots);
// `BordelloVillage = CScriptThing();` is the landed CV_FisticuffsClubScript (0x00E82010) temporary with the inline
// operator= and destructor of the shared CScriptThing.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); the class is the one of engine/CV_BordelloScript.h.
// Leaf: ?Init@CV_BordelloScript@NScript@@UAEXXZ
// Identity: slot 3 of the class table 0x012E38B0, which the class's own constructor 0x00E398F0 stores; virtual and public in Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CV_BordelloScript.h"
inline CScriptThing::CScriptThing() { }

void NScript::CV_BordelloScript::Init()
{
    HadSex = false;
    HeroPartying = false;
    HeroTricking = false;
    MagicianSleeping = false;
    CutscenePlaying = false;
    PlayerOwned = false;
    BecomeNunnery = false;
    PlayerHasLeftRegion = false;
    HeroFoundDeeds = false;
    HeroFoundDeedsLocation = false;
    ClientsAlive = 0;
    WearingWhoreWig = false;
    ClientInUse[0] = false;
    ClientInUse[1] = false;
    ClientInUse[2] = false;
    BordelloVillage = CScriptThing();
    BeersDrunk = 0;
    BeerSetToDPad = false;
}
