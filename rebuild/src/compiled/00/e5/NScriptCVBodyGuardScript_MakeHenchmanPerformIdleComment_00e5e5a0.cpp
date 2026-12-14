// NScript::CV_BodyGuardScript::MakeHenchmanPerformIdleComment() -- an idle henchman remark: give up unless every henchman is in state group 2; after 15 s standing still with the bored timer run out, set it to 30 and make a BORED comment; when the idle timer has run out, set it to 60 and (two or more henchmen, three times in four) ask a QUESTION, else pick henchmen round from a random start and make the first good one (hero morality above neutral) or evil one (below neutral) say HERO_IDLE; false while the idle timer still runs
// Grade: RELOCATION_MATCH (1580 bytes) -- B12B run 9, v/b3.cpp (b2 respelled to the landed precedent's for-scope form)
// Loop form: FableWin 0x0399FAF0 shows its for-scope `xor ; je ; jmp` (`if(false){} else for`) on both loops (0x0399FB1A, 0x0399FC9E); the same form here.
// Form: FableWin.pdb's MakeHenchmanPerformIdleComment (0x0399FAF0, /Od): both loops carry the VC6 for-scope macro (FableWin xor/je/jmp
//   before each `for`, 0x0399FB1A / 0x0399FC9E), spelled `if(false){} else for` -- it emits no bytes at /O2 but sets c2's block frequencies,
//   which give retail's per-site ~CScriptThing split (expanded at BORED / GOOD, called at QUESTION / EVIL / loop end; was the run-842 park,
//   22 hunks -> 3); and the idle branch ends with `return true`, the function with `return false` (FableWin `xor al,al` at 0x039A00C8,
//   reached when the idle timer is not 0), which puts retail's shared false epilogue last (3 hunks -> match).
// Leaf: ?MakeHenchmanPerformIdleComment@CV_BodyGuardScript@NScript@@QAE_NXZ
// Pick-any: debt (2026-11-21 rule): ??8?$CBasicString@D@@QBE_NPBD@Z (retail 0x004115A0) differs from retail; the leaf does not reference it
//   and HEAD already binds it, so it is debt. All 7 leaf-referenced copies equal retail.
// Respell (pass 33 rows, NullString unit, 2026-12-14): CScriptThing::NullString is protected in both PDBs (Ego_r / FableWin PUB32
//   ?NullString@CScriptThing@@1VCCharString@@A, Ego_d LF_STMEMBER 0xBCD2); this row takes the header's protected spelling.
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE
#define FABLE_RETAIL_NSCRIPT
#include <stdlib.h>
#include <string.h>
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_BodyGuardScript.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline CTimer& CTimer::operator=(long seconds) { pDSTGame->SetTimer(TimerIndex,seconds); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
inline bool CTimer::operator==(long time) const { return GetTime()==time; }
inline long CCounter::GetFrameDelta() const { long delta=pDSTGame->GetWorldFrame()-RelevantWorldFrame; if (delta<0) delta=0; return delta; }
inline bool CCounter::operator>(float seconds) const { float elapsed=(float)GetFrameDelta(); return elapsed>(float)pDSTGame->GetConstantFPS()*seconds; }
inline CScriptThing::CScriptThing(const CScriptThing& __that):CBaseClass(__that),PImp(__that.PImp) {}
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
inline CCharString CScriptThing::GetDataString() const { if(PImp.IsNull())return NullString;return PImp->GetDataString(); }

bool NScript::CV_BodyGuardScript::MakeHenchmanPerformIdleComment()
{
    if(false){} else for (unsigned long i=0;i<HenchmanList.size();i++) {
        if (HenchmanList[i].GetCurrentStateGroupType()!=(EAIStateGroupType)2) return false;
    }
    if (HeroStoodStillCounter>15.0f && HenchmanLastBoredChatTimer==0) {
        HenchmanLastBoredChatTimer=30;
        MakeHenchmanComment("BORED",1,HM_COMMENT_MULTIPLE_RANDOM);
        return true;
    }
    if (HenchmanLastIdleChatTimer==0) {
        HenchmanLastIdleChatTimer=60;
        if (HenchmanList.size()>1 && rand()%4) {
            MakeHenchmanComment("QUESTION",1,HM_COMMENT_MULTIPLE);
            return true;
        }
        if (HenchmanList.size()) {
            unsigned long start=rand()%HenchmanList.size();
            if(false){} else for (unsigned long j=0;j<HenchmanList.size();j++) {
                CScriptThing henchman=HenchmanList[(start+j)%HenchmanList.size()];
                if (Game->GetHeroMoralityCategory()>3 && (henchman.GetDataString()=="_GOOD1" || henchman.GetDataString()=="_GOOD2")) {
                    MakeHenchmanComment("HERO_IDLE",1,HM_COMMENT_SINGLE,henchman);
                    return true;
                }
                if (Game->GetHeroMoralityCategory()<3 && (henchman.GetDataString()=="_EVIL1" || henchman.GetDataString()=="_EVIL2")) {
                    MakeHenchmanComment("HERO_IDLE",1,HM_COMMENT_SINGLE,henchman);
                    return true;
                }
            }
        }
        return true;
    }
    return false;
}