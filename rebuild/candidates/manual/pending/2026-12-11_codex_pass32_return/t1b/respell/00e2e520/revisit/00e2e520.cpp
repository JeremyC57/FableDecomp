// CV_AmbushScamScript::WatchForHeroAttack(CScriptThing target) -- each time the hero hits the target: while it survives count the hit and flag an attack on the trickster (before the ambush; after it, a warning or, past two hits, the real attack) or on the buddy; a first hit that kills it flags the killing blow
// Inline-split: exits wrapped individually; retail's construct is unproven
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E2E520, length 726 bytes, `ret 0Ch` (the by-value CScriptThing).
// Callees: CScriptBase::IsActiveThreadTerminating 0x00CB7940, CCharString(const char*, long) 0x0099EBF0 / ~CCharString
//   0x0099EAE0, Compare 0x00411570 (the inlined CCharString == const char*) and the empty string global 0x0143E8EC,
//   ~CBaseClass 0x0099A2E0, operator delete 0x00BFE9BC, ~CScriptThing 0x004AA840 (out of line at the in-loop returns); the
//   thing implementation's slots 1 GetDataString (+0x04), 21 MsgIsHitBy (+0x54), 43
//   MsgIsHitByAnyAggressiveSpecialAbilityFrom (+0xac) behind inlined null-safe wrappers; GameCalls slots 7 NewScriptFrame,
//   264 GetHealth. Strings "SCRIPT_NAME_HERO", "AS_Trickster", "AS_Buddy"; 0.0001f 0x0129BA3C.
// Layout: Ego_r.pdb CV_AmbushScamScript minus 0x14 (retail CScriptBase): DoAmbush +0x4f, HeroAttackOnBuddy +0x64,
//   HeroAttackOnTricksterBeforeAmbush +0x65, HeroAttackOnTricksterAfterAmbush +0x66, HeroAttackOnTricksterKillingBlow
//   +0x67, HeroAttachOnTricksterWarning +0x69, HitCount +0x74. CScriptThing as the landed
//   CV_TalentlessBardScript::WatchForAttack 0x00ED9790; the string == as CV_ChapelOfEvilScript::WatchForInsideChapel.
// Shape: generated script code; `for (;;)` with the terminate return first; ~CScriptThing is plain inline and the two
//   terminate checks are `do { if (...) return; } while (0);`, so VC7.1's per-site frequency rule (docs/pipeline/INLINE_DEPTH_REVISIT.md) expands exactly retail's two exit copies. Compare has
//   its landed body in this TU under auto_inline(off) (as CTCCameraPointScriptedSpline::HasMessage 0x0075D2B0), so the
//   thing's data pointer stays in ebp across it. The killed-after-ambush arm calls IsActiveThreadTerminating and returns
//   either way (VC merges the two out-of-line exits).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x0143E8EC is CScriptThing::NullString (?NullString@CScriptThing@@1VCCharString@@A, the
//   engine/CScriptThing.h spelling; Ego_r.pdb + FableWin.pdb `dynamic initializer for 'CScriptThing::NullString'', initializer 0x01224C50 landed by agentFAM09); was g_EmptyCharString.
#include "fable_compiler.h"
#include <string.h>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::~CScriptThing() {}
inline const CCharString& CScriptThing::GetName() const {const CScriptThing* imp = PImp.Data; if (!imp) return NullString; return imp->GetName();}
inline bool CScriptThing::IsAlive() const {return !PImp.IsNull() && PImp->IsAlive();}
inline bool CScriptThing::MsgIsKilledBy(const CCharString& from) const { const CScriptThing* imp = PImp.Data; if (!imp) return false; return imp->MsgIsKilledBy(from); }
inline bool CScriptThing::MsgIsHitBy(const CCharString& from) const { const CScriptThing* imp = PImp.Data; if (!imp) return false; return imp->MsgIsHitBy(from); }
inline bool CScriptThing::MsgIsHitByAnyAggressiveSpecialAbilityFrom(const CCharString& from) const { const CScriptThing* imp = PImp.Data; if (!imp) return false; return imp->MsgIsHitByAnyAggressiveSpecialAbilityFrom(from); }
struct GameCalls {                                       // CGameScriptInterface, retail vtable 0x01260F0C
 virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006();
 virtual void NewScriptFrame(void) const; //slot7 0x006e7410
 virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
 virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
 virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
 virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
 virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
 virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
 virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
 virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
 virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
 virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
 virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
 virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
 virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
 virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115(); virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
 virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
 virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
 virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143();
 virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147(); virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151();
 virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155(); virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159();
 virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163(); virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167();
 virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171(); virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175();
 virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179(); virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183();
 virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189(); virtual void v190(); virtual void v191();
 virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195(); virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199();
 virtual void v200(); virtual void v201(); virtual void v202(); virtual void v203(); virtual void v204(); virtual void v205(); virtual void v206(); virtual void v207();
 virtual void v208(); virtual void v209(); virtual void v210(); virtual void v211(); virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215();
 virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219(); virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223();
 virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227(); virtual void v228(); virtual void v229(); virtual void v230(); virtual void v231();
 virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235(); virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239();
 virtual void v240(); virtual void v241(); virtual void v242(); virtual void v243(); virtual void v244(); virtual void v245(); virtual void v246(); virtual void v247();
 virtual void v248(); virtual void v249(); virtual void v250(); virtual void v251(); virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255();
 virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259(); virtual void v260(); virtual void v261(); virtual void v262(); virtual void v263();
 virtual float GetHealth(CScriptThing const &) const; //slot264 0x00890400
};
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptBase.h"
namespace NScript {
class CV_AmbushScamScript : public CScriptBase {
public:
    GameCalls*    Game;                                     // +0x40
    void*         Owner;                                    // +0x44
    unsigned char _pad48[0x4f - 0x48];
    bool          DoAmbush;                                 // +0x4f
    unsigned char _pad50[0x64 - 0x50];
    bool          HeroAttackOnBuddy;                        // +0x64
    bool          HeroAttackOnTricksterBeforeAmbush;        // +0x65
    bool          HeroAttackOnTricksterAfterAmbush;         // +0x66
    bool          HeroAttackOnTricksterKillingBlow;         // +0x67
    bool          HeroTalkToTrickster;                      // +0x68
    bool          HeroAttachOnTricksterWarning;             // +0x69
    unsigned char _pad6a[0x74 - 0x6a];
    long          HitCount;                                 // +0x74
    void WatchForHeroAttack(CScriptThing target);
};
} // namespace NScript
using NScript::CV_AmbushScamScript;

void NScript::CV_AmbushScamScript::WatchForHeroAttack(CScriptThing target)
{
    for (;;) {
        do { if (IsActiveThreadTerminating()) return; } while (0);
        if (target.MsgIsHitBy("SCRIPT_NAME_HERO") || target.MsgIsHitByAnyAggressiveSpecialAbilityFrom("SCRIPT_NAME_HERO")) {
            do { if (IsActiveThreadTerminating()) return; } while (0);
            if (Game->GetHealth(target) > 0.0001f) {
                if (IsActiveThreadTerminating())
                    return;
                ++HitCount;
                if (target.GetName() == "AS_Trickster") {
                    if (IsActiveThreadTerminating())
                        return;
                    if (DoAmbush) {
                        if (IsActiveThreadTerminating())
                            return;
                        if (HitCount > 2) {
                            if (IsActiveThreadTerminating())
                                return;
                            HeroAttackOnTricksterAfterAmbush = true;
                            IsActiveThreadTerminating();
                            return;
                        }
                        if (IsActiveThreadTerminating())
                            return;
                        HeroAttachOnTricksterWarning = true;
                    } else {
                        if (IsActiveThreadTerminating())
                            return;
                        HeroAttackOnTricksterBeforeAmbush = true;
                    }
                } else if (target.GetName() == "AS_Buddy") {
                    if (IsActiveThreadTerminating())
                        return;
                    HeroAttackOnBuddy = true;
                }
            } else if (HitCount == 0) {
                if (IsActiveThreadTerminating())
                    return;
                HeroAttackOnTricksterKillingBlow = true;
            }
        }
        Game->NewScriptFrame();
    }
}