// CAIStateGroup_FireflyWander::Update() -- by day hide the firefly and switch its light off; by night aim at home (more than 14 from it) or the hero (within 10 of home), fly a random path there and now and then show the firefly and light it
// Leaf: ?Update@CAIStateGroup_FireflyWander@@UAEXXZ
// Respell (agent BEH9, NAME_FIXES_QUEUE PRIORITY beh8): was ?Update@CAIStateGroup_FireflyWander@@QAEXXZ; the PDB spelling (Ego_r + FableWin) at retail vftable 0x01289578 slot 12 = 0x00911F80.
//   Declaration only (virtual / access / types as the PDB); the local model already has its vptr, so no member moves.
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00911F80, 594 bytes. ?Update@CAIStateGroup_FireflyWander@@UAEXXZ (Ego_r.pdb).
// Callees: CAIStateGroupBase::GetPWorld 0x008FCFA0 / GetPPlayerManager 0x008FCF90 / GetPWorldSeed 0x008FCFD0 /
//   Terminate 0x008FCF40, the environment's day test 0x006BB2C0, CPlayerManager::GetMainPlayer 0x00449970,
//   CPlayer::GetHeroCreature 0x00487DC0, CThing::GetPos 0x004C73D0, GFROR13 0x00497890, LowerBound 0x0040F020,
//   CTCLight::SetActive 0x006412B0, GetRandomFlightPos 0x00912700, ExecuteFlyingPath 0x009130D0, the creature's
//   virtual slots 27 (+0x6c, shown test) and 28 (+0x70, show/hide). Constants 196.0f @ 0x0128F99C, 100.0f @ 0x01230A08.
// Layout: StartPos +0x24 (Ego_r.pdb); creature home position +0xe8 (descriptive: read as the 2D anchor), world
//   environment +0x1c (descriptive); retail CThing interface bitset +0x20, map +0x44, flags +0x91.
// Shape: the two 2D offsets are C3DVector differences (the hero one is spilled, giving retail's 0x28 frame); the night
//   branch comes first; the show toggle calls GetCreature() twice; the day branch uses the out-parameter GetInterface
//   (component left in eax).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CGAMETIMEMANAGER_ISDAY
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTCLIGHT_ACTIVE_PASS27
#define FABLE_RETAIL_CLIGHTDEF
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHING_ISPLACED
#define FABLE_RETAIL_CTHING_DRAWABLE
#define FABLE_RETAIL_CTHINGCREATUREBASE_PEEKINITIALPOS
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/CGameTimeManager.h"
#include "engine/CTCLight.h"
#include "engine/CAIStateGroup_FireflyWander.h"

long __fastcall GFROR13(unsigned long value);   // 0x00497890
inline unsigned long Random(unsigned long* seed, unsigned long range)
{
    *seed = *seed * 0x24a1 + 0x24df;
    *seed = GFROR13(*seed);
    return *seed % range;
}

void CAIStateGroup_FireflyWander::Update()
{
    if (!PeekWorld().PeekGameTimeManager().IsDay()) {
        C3DVector target = StartPos;
        CThing* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
        if (hero && !hero->IsDead()) {
            CThingAICreature& me = GetCreature();
            C3DVector toHero = me.PeekInitialPos() - hero->GetPos();
            CThingAICreature& self = GetCreature();
            C3DVector toHome = self.PeekInitialPos() - self.GetPos();
            if (toHome.X * toHome.X + toHome.Y * toHome.Y > 196.0f)
                target = StartPos;
            else if (toHero.X * toHero.X + toHero.Y * toHero.Y < 100.0f)
                target = hero->GetPos();
        }
        C3DVector destination;
        if (!GetRandomFlightPos(target, 6.0f, destination, true)) {
            Terminate();
            return;
        }
        if (!GetCreature().DrawIsDrawable() && Random(GetPWorldSeed(), 100) <= 45) {
            GetCreature().SetAsDrawable(!GetCreature().DrawIsDrawable());
            CThingAICreature& lit = GetCreature();
            if (lit.HasTC(TCI_LIGHT))
                ((CTCLight&)lit.GetTC(TCI_LIGHT)).SetActive(lit.DrawIsDrawable());
        }
        AIAction_RandomFlyToPos(destination);
    } else if (GetCreature().DrawIsDrawable()) {
        GetCreature().SetAsDrawable(false);
        CTCLight* light;
        if (GetCreature().GetTC(TCI_LIGHT, &light))
            light->SetActive(false);
    }
}
