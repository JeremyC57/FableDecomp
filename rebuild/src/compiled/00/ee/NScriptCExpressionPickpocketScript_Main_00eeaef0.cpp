// NScript::CExpression_PickpocketScript::Main() -- the hero "pickpocket" expression: keep the hero conscious, make the quest persistent; unless the targeted thing is pickpocketable and no movie runs (then deactivate the quest), start a movie, pause the other entities, show the pickpocket mini-game bar and freeze the victim; count the def's pickpocket time (scaled by the hero's stealth level / max and the frame rate) down frame by frame: releasing the d-pad button stops (an unexpired spot is forgiven), being hit fails, a spot that runs out stops; update the bar with 1 - timer/duration, re-take the targeted thing, stop when it dies or the bar is full, and once per timer step give PickpocketSpottedChancePerSecond% chance to be spotted (spotted timer, the victim turns to face the hero); afterwards resume the entities, release the victim and hide the bar, and unless failed send the spotted-pickpocketing event or pick the pocket with percentage% chance; finally deactivate the quest later
// Inline-budget: /d2inlT58 -- the CIsThingConscious / CScriptThing destructor split: retail expands ~CIsThingConscious at the SetPredicate temporary and calls its nested ~CScriptThing (0x004AA840, 0x00EEAF29), expands ~CScriptThing for the loop's GetHeroTargetedThing temporary (0x00EEB2CB..0x00EEB307) and calls it at every exit. c2 inline traces (binl/): at the default T74 and at T61..T78 ~CIsThingConscious is called whole (frame -4); T79+ expands the nested dtor too; T56 and below call the loop temporary's dtor; T57..T60 give retail's decisions for Main (identical Main decision lists; T57, T58 and T60 graded RELOCATION_MATCH). T58 is the smallest N that also gives the pick-any copy ShareData 0x007044D0 retail's shape (T57 does not expand ReleaseData there; T58..T60 do), so T58; T57 matches the leaf alone.
// Leaf: ?Main@CExpression_PickpocketScript@NScript@@UAEXXZ
// Flags: /d2inlT58
// Grade: RELOCATION_MATCH (1906v1906) with /d2inlT58.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEAEF0, 1906 bytes, thiscall, plain `ret` (seven epilogue copies), frame 0x48, no EH frame.
// Identity (proven, two sources): slot 2 (Main) of the script vtable 0x012F56A0 (the landed Alloc 0x00EEB730 / ctor 0x00EEAEC0 store it;
//   slot 1 = the landed RegisterMain 0x00EEB670, which spawns "Main"); Ego_r.pdb + FableWin.pdb ?Main@CExpression_PickpocketScript@NScript@@UAEXXZ
//   and the Ego_d.pdb proc NScript::CExpression_PickpocketScript::Main.
// Source shape: Ego_d.pdb locals (egod_locals.py) -- function scope TargetedThing, _Fail_Val; one block {SpottedTimer, BeenSpotted,
//   Terminated, Percentage, Finished, speech_movie, PauseMyEntitiesPlease, TimerDuration, PickpocketTimer, LastSecond, {Second,
//   {Percentile}}, {Percentile}} -- in the generated quest-script text of the landed sibling Steal Main 0x00EEBDF0 (same .obj family:
//   `return _Fail_Val.Return();`, each terminate check on its statement's line). The bar-full test is written `if(Percentage>=1.0f)
//   {Finished} else {spot roll}` (retail `test ah,1; je` to the merged Finished arm at 0x00EEB3F7); the spotted timer multiplies the def
//   duration by the frame rate (def operand first).
// Callees: CScriptThing copy 0x004ABE90 / ~CScriptThing 0x004AA840 (expanded once, in the loop) / IsAlive 0x004AB130 (expanded in the
//   loop, the row TU's out-of-line COMDAT after it) / implicit operator= (expanded), ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC,
//   CScriptBase::SetPredicate 0x00CB7920 / IsActiveThreadTerminating 0x00CB7940, CIsThingConscious ctor / dtor expanded (vtable
//   0x012C2FE8), CBaseObject() 0x0099A380 (the expanded movie ctor: vtable 0x01260EF4, PImp zeroed), ~CScriptGameResourceObjectMovieBase
//   0x006E7B80, CCharString(const char*, long) 0x0099EBF0 / ~ 0x0099EAE0, rand 0x00BFEB16, _ftol2 0x00BFEA70; Game slots 7 NewScriptFrame,
//   70 GetHero, 71 GetHeroTargetedThing, 168 / 169 GetHeroStatLevel / GetHeroStatMax, 228 IsDPadButtonHeldForExpression, 241
//   SendEntityEvent, 281 DeactivateQuestLater, 290 SetQuestAsPersistent, 342 / 343 DisplayMiniGameInfo / UpdateMiniGameInfoBar, 344
//   IsEntityPickPocketable, 347 EntitySetAsPickPocketed, 370 StartMovieSequence, 379 PauseAllNonScriptedEntities (also from
//   CWideScreenMagicPauseEntities), 395 IsInMovieSequence, 475 EntitySetFacingAngleTowardsThing, 512 EntitySetCutsceneBehaviour, 654
//   GetConstantFPS, 655 GetActiveQuestName; CScriptThing slot 21 MsgIsHitBy (on the hero reference); the implementation's slots 11
//   GetPThing and 75 IsAlive. Literals "" 0x0122D70E, "EXPRESSION_PICKPOCKET" 0x0125A47C; floats 1.0f 0x0122DED8, 100.0f 0x01230A08.
// Data: pGlobalScriptDef 0x0143E90C: PickpocketDurationSeconds +0x1010, PickpocketSpottedDurationSeconds +0x1014,
//   PickpocketSpottedChancePerSecond +0x1018. Enumerators: MINIGAME_PICKPOCKET 3, HERO_STAT_SKILL_STEALTH 5, CUTSCENE_BEHAVIOUR_PAUSED 1 /
//   _DEFAULT 0, NEntityEvents::EVENT_HERO_HAS_BEEN_SPOTTED_PICKPOCKETING 19.
// Layout: engine/CExpression_PickpocketScript.h (new header, the engine/CExpression_StealScript.h form; Game +0x40).
// Header contract bodies: inline CScriptThing::IsAlive (the landed 0x004AB130 text) / GetPThing (the same IsNull / operator-> form; both
//   make the row's pick-any copies byte-equal to retail 0x004AB130 / 0x004AAA60), inline ~CScriptThing (retail
//   expands it in the loop), inline CIsThingConscious ctor / dtor. Header opt-in used: FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT (the
//   expanded CCountedPointer assignment at 0x00EEB28A).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#include <stdlib.h>
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/EHeroTrainableStatType.h"
#include "engine/EMiniGameType.h"
#include "engine/ECutsceneBehaviour.h"
#include "engine/NEntityEvents_EEventType.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingConscious.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CExpression_PickpocketScript.h"
#include "engine/fable_script_def_global.h"
#include "engine/TRetVoid.h"
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline CThing* CScriptThing::GetPThing() const { if (PImp.IsNull()) return 0; return PImp->GetPThing(); }
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
inline CScriptThing::~CScriptThing() { }

void NScript::CExpression_PickpocketScript::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingConscious(Game->GetHero()));Game->NewScriptFrame();if(IsActiveThreadTerminating())return _Fail_Val.Return();
    Game->SetQuestAsPersistent(Game->GetActiveQuestName(),false);
    CScriptThing TargetedThing=Game->GetHeroTargetedThing();
    if(!Game->IsEntityPickPocketable(TargetedThing)){if(IsActiveThreadTerminating())return _Fail_Val.Return();
        Game->DeactivateQuestLater(Game->GetActiveQuestName(),0);
        return _Fail_Val.Return();
    }
    if(Game->IsInMovieSequence()){if(IsActiveThreadTerminating())return _Fail_Val.Return();
        Game->DeactivateQuestLater(Game->GetActiveQuestName(),0);
        return _Fail_Val.Return();
    }
    {
        CScriptGameResourceObjectMovieBase speech_movie;
        Game->StartMovieSequence("",speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        Game->DisplayMiniGameInfo(true,MINIGAME_PICKPOCKET);
        Game->EntitySetCutsceneBehaviour(TargetedThing,CUTSCENE_BEHAVIOUR_PAUSED);
        Game->PauseAllNonScriptedEntities(true);
        long SpottedTimer=0;
        bool Finished=false;
        bool Terminated=false;
        bool BeenSpotted=false;
        float Percentage=0.0f;
        float TimerDuration=pGlobalScriptDef->PickpocketDurationSeconds;
        TimerDuration/=(((float)Game->GetHeroStatLevel(HERO_STAT_SKILL_STEALTH)+1.0f)/((float)Game->GetHeroStatMax(HERO_STAT_SKILL_STEALTH)+1.0f));
        TimerDuration=(float)Game->GetConstantFPS()*TimerDuration;
        long PickpocketTimer=(long)TimerDuration;
        long LastSecond=PickpocketTimer;
        while(!Finished){Game->NewScriptFrame();if(IsActiveThreadTerminating())return _Fail_Val.Return();
            if(!Game->IsDPadButtonHeldForExpression("EXPRESSION_PICKPOCKET")){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                if(BeenSpotted){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                    if(SpottedTimer>0){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                        BeenSpotted=false;
                    }
                }
                Finished=true;
            }
            if(Game->GetHero().MsgIsHitBy("")){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                Finished=true;
                Terminated=true;
            }
            if(BeenSpotted){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                if(SpottedTimer==0){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                    Finished=true;
                }
            }
            Percentage=1.0f-PickpocketTimer/TimerDuration;
            if(Percentage>1.0f){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                Percentage=1.0f;
            }
            Game->UpdateMiniGameInfoBar(Percentage);
            TargetedThing=Game->GetHeroTargetedThing();
            if(TargetedThing.IsAlive()){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                if(Percentage>=1.0f){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                    Finished=true;
                }else{if(IsActiveThreadTerminating())return _Fail_Val.Return();
                    long Second=PickpocketTimer;
                    if(Second<LastSecond){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                        long Percentile=rand()%100;
                        if(Percentile<pGlobalScriptDef->PickpocketSpottedChancePerSecond){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                            BeenSpotted=true;
                            SpottedTimer=(long)(pGlobalScriptDef->PickpocketSpottedDurationSeconds*Game->GetConstantFPS());
                            Game->EntitySetFacingAngleTowardsThing(TargetedThing,Game->GetHero(),true);
                        }
                        LastSecond=Second;
                    }
                }
            }else{if(IsActiveThreadTerminating())return _Fail_Val.Return();
                Finished=true;
            }
            if(PickpocketTimer>0){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                PickpocketTimer--;
            }
            if(SpottedTimer>0){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                SpottedTimer--;
            }
        }
        if(IsActiveThreadTerminating())return _Fail_Val.Return();
        Game->PauseAllNonScriptedEntities(false);
        Game->EntitySetCutsceneBehaviour(TargetedThing,CUTSCENE_BEHAVIOUR_DEFAULT);
        Game->DisplayMiniGameInfo(false,MINIGAME_PICKPOCKET);
        if(!Terminated){if(IsActiveThreadTerminating())return _Fail_Val.Return();
            if(TargetedThing.IsAlive()){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                Game->EntitySetCutsceneBehaviour(TargetedThing,CUTSCENE_BEHAVIOUR_DEFAULT);
                if(BeenSpotted){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                    Game->SendEntityEvent(NEntityEvents::EVENT_HERO_HAS_BEEN_SPOTTED_PICKPOCKETING,Game->GetHero(),TargetedThing,TargetedThing.GetPThing());
                }else{if(IsActiveThreadTerminating())return _Fail_Val.Return();
                    long Percentile=rand()%100;
                    if(Percentile<Percentage*100.0f){if(IsActiveThreadTerminating())return _Fail_Val.Return();
                        Game->EntitySetAsPickPocketed(TargetedThing);
                    }
                }
            }
        }
    }
    Game->DeactivateQuestLater(Game->GetActiveQuestName(),0);
}
// Pick-any (coordinator 2026-12-08, EXTRA_RULES 2026-11-20 / 2026-11-21): three emitted copies are NEQ, none referenced by the leaf and all
//   bound at HEAD (debt): ~CIsThingConscious 0x00EF7AB0 (25 v 84 B), CCountedPointer<CScriptThing>::operator= 0x00704580 (27 v 72 B) and
//   CScriptThing::operator= 0x008AB980 (29 v 74 B); retail's copies come from other objects' inline decisions (no threshold reproduces them
//   with the leaf). /d2inlT58 over T57: T58..T60 also make the ShareData copy 0x007044D0 EQ.