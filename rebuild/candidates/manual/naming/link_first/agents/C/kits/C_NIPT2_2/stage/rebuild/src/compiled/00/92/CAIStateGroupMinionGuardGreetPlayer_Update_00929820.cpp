// CAIStateGroup_MinionGuardGreetPlayer::Update() -- greet the living player: push the village's next-greet frame 120 frames ahead, pick a speech (an opinion-graded TEXT_AI_GUARD_GREET_* tag when the hero-stats field is clear, else the creature opinion's greet group), speak it, then set the next-greet frame 1200 (spoken) or 120 frames ahead; always Terminate()
// Leaf: ?Update@CAIStateGroup_MinionGuardGreetPlayer@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00929820, length 623 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: CWorld::PeekMyPlayer @ 0x0049D9D0, CPlayer::GetPControlledCreature @ 0x00487DC0, CVectorMap::LowerBound @ 0x0040F020
// (creature 0x23 / 0x4F lookups) and its const instantiation @ 0x004365B0 (the player's interface 4), CWorld::GetFrame
// @ 0x0049D870, CTCVillageMember::GetPVillage @ 0x007EE540, _ftol @ 0x00BFEA70, CCharString() @ 0x0099E4B0 /
// operator=(const char*) @ 0x0099EFE0 / ~CCharString @ 0x0099EAE0, PeekWorld @ 0x008FCFA0, GetThingOpinionOfPlayer
// @ 0x00701750, CCharString::GetCRC @ 0x00404310, CBankFile::FindIndexBySymbolCRC @ 0x009CC410,
// CTCCreatureOpinionOfHero::GetGreetDialogueGroupIndex @ 0x00683C10, CBaseIntelligentPointer ctor @ 0x00A01B10 /
// SetPItem @ 0x00A01B90, AIAction_SpeakAISpeechToTarget @ 0x009812C0, Terminate @ 0x008FCF40.
// Data: CMainGameComponent::Get() @ 0x013B86A0; "TEXT_AI_GUARD_GREET_NEUTRAL/FRIENDLY/WARY" @ 0x012919E4/0x012919C4/0x012919A4;
// 0.3f @ 0x0129199C, -0.3f @ 0x012919C0.
// Layout: all classes come from the shared headers; interface 4 = CTCHeroStats, its word +0x114 is TrainingStatus (Ego_r.pdb).
// Shape: the three lookups are the word-local HasTC bound to `const bool&` (the byte spill at +0x13); the 0x23 and 0x4F
// results are used unchecked (a miss reads the key slot); the next-greet frame goes through a float local and a village
// local; the opinion manager comes through an inline accessor (the `mov ecx,eax` after the argument pushes).
#define FABLE_RETAIL_GREETING_PASS23
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_GREET
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCOPINIONSOURCE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDGREETPLAYER_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EOpinion.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/EHeroTrainingStatus.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CTCHeroStats.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCOpinionSource.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MinionGuardGreetPlayer.h"

void CAIStateGroup_MinionGuardGreetPlayer::Update()
{
    CThingPlayerCreature* player = CMainGameComponent::Get()->PeekWorld().PeekMyPlayer()->GetPControlledCreature();
    if (player && !player->IsDead()) {
        CTCVillageMember* member;
        GetCreature().GetTC(CTCVillageMember::StatGetInterfaceType(), &member);
        float next = (float)(CWorld::GetFrame() + 120);
        CTCVillage* village = member->GetPVillage();
        village->FrameForNextGuardGreeting = (long)next;
        unsigned long speech;
        const CTCHeroStats* stats;
        if (player->PeekTC(TCI_HERO_STATS, &stats) && stats->GetTrainingStatus() == 0) {
            CCharString text;
            float opinion = PeekWorld().PeekOpinionReactionManager().GetThingOpinionOfPlayer(GetCreature(), OPINION_MORALITY);
            text = "TEXT_AI_GUARD_GREET_NEUTRAL";
            if (opinion > 0.3f)
                text = "TEXT_AI_GUARD_GREET_FRIENDLY";
            if (opinion < -0.3f)
                text = "TEXT_AI_GUARD_GREET_WARY";
            speech = CMainGameComponent::Get()->GetTextBank().FindIndexBySymbolCRC(text.GetCRC());
        } else {
            CTCCreatureOpinionOfHero* opinion_of_hero;
            GetCreature().GetTC(&opinion_of_hero);
            speech = opinion_of_hero->GetGreetDialogueGroupIndex(OPINION_ATTITUDE_TYPE_LAST);
        }
        float when;
        if (speech && AIAction_SpeakAISpeechToTarget(ACTION_REPEAT_UNTIL_FINISHED, &GetCreature(), player, speech, false, 0x93) == AI_ACTION_FINISHED)
            when = (float)(CWorld::GetFrame() + 1200);
        else
            when = (float)(CWorld::GetFrame() + 120);
        member->GetPVillage()->FrameForNextGuardGreeting = (long)when;
    }
    Terminate();
}
