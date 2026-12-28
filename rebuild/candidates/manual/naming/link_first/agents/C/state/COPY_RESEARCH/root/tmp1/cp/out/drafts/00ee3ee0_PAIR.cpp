// NScript::CV_TravellingHeroesScript::CTH_Trigger_Guild_Rose::Main() -- the Travelling Heroes guild-rose trigger: register an alive filter over Me, let the game update once, mark Me through slot 477 and, past gameflow position 200 with the hero within 20 units, hand "CS_TRAVHERO_ROSEQUEST" to the parent script, fail quest "DUMMY_QUEST_2" and release Me through slot 108
// Leaf: ?Main@CTH_Trigger_Guild_Rose@CV_TravellingHeroesScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE3EE0, 224 bytes. __fastcall, `ret`. Vtable 0x012F42EC slot 1 (entity-script contract).
// Callees: CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (the filter's member; its vtable 0x012C32F0 stored
//          first); CEntityScriptBase::SetPredicate 0x00F35B10 (landed also as RegisterFilter; manifest "CWorldMap::
//          AllocateMapThingUID" is propagated); CIsThingAlive::~CIsThingAlive 0x00E241B0 (out of line in this module);
//          CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30 (landed also as IsDone; manifest label propagated);
//          IsDistanceBetweenThingsUnder(const CScriptThing&, const CScriptThing&, float) 0x00CBE2FF (`__fastcall`);
//          CV_TravellingHeroesScript member 0x00EE2DB0 taking one CCharString by value (manifest "CV_ExposeMayorScript::
//          PlayCutscene" is propagated); CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0; game interface
//          slots 7 (+0x1c), 477 (+0x774), 70 (+0x118), 293 (+0x494), 108 (+0x1b0). Literals "CS_TRAVHERO_ROSEQUEST"
//          0x012F4688, "DUMMY_QUEST_2" 0x012C59A0.
// Shape: the filter is a scoped frame object; Me's address stays in edi; the 20.0f pushed before the slot-70 virtual call
//        is the third argument of the following `__fastcall` (slot 70 takes nothing and returns the hero's script thing);
//        the by-value CCharString argument is constructed straight in its argument slot (`push ecx ; mov ecx,esp`), the quest
//        name is a named local in its own block, destroyed right after the slot-293 call (at function scope the lane sinks
//        its destructor below the slot-108 call).
// Layout: Ego_r.pdb CTH_Trigger_Guild_Rose (28 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}, ParentClass
//         +0x14 (CV_TravellingHeroesScript*), PMasterData +0x18 (CQ_SunnyvaleMasterData*: PostSavePosition +4).
// Naming wave 35: identity reg 00edf081 "TH_Trigger_Guild_Rose" in 00eded10; Alloc 00ee04d0; vtable 012f42e8 slot 1; PDB ?Main@CTH_Trigger_Guild_Rose@CV_TravellingHeroesScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CTH_Trigger_Guild_Rose::Main (wave3/labels_alloc.tsv); PDB ?Main@CTH_Trigger_Guild_Rose@CV_TravellingHeroesScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CTH_Trigger_Guild_Rose@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CV_TravellingHeroesScript moved into NScript); same bytes. Also: callee 0x00EE2DB0 respelled PlayCutscene (PDB ?PlayCutscene@...; catalog label; was OnRoseQuestCutscene_00ee2db0).
namespace NScript { class CPredicateBase; }
class CCPPointerInfo;
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
class CCharString {
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    CCharString(const CCharString& other);             // 0x0099EC30
    ~CCharString();                                    // 0x0099EAE0
};
class CGameScriptInterface { public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006();
    virtual void Update();                         // slot 7 (+0x1c)
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059(); virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual const CScriptThing& GetHero_slot70();  // slot 70 (+0x118): returns the hero's script thing
    virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099(); virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void ReleaseThing_slot108(const CScriptThing& thing, long a, bool b);   // slot 108 (+0x1b0)
    virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127(); virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144(); virtual void v145(); virtual void v146(); virtual void v147();
    virtual void v148(); virtual void v149(); virtual void v150(); virtual void v151(); virtual void v152(); virtual void v153(); virtual void v154(); virtual void v155();
    virtual void v156(); virtual void v157(); virtual void v158(); virtual void v159(); virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void v164(); virtual void v165(); virtual void v166(); virtual void v167(); virtual void v168(); virtual void v169(); virtual void v170(); virtual void v171();
    virtual void v172(); virtual void v173(); virtual void v174(); virtual void v175(); virtual void v176(); virtual void v177(); virtual void v178(); virtual void v179();
    virtual void v180(); virtual void v181(); virtual void v182(); virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187();
    virtual void v188(); virtual void v189(); virtual void v190(); virtual void v191(); virtual void v192(); virtual void v193(); virtual void v194(); virtual void v195();
    virtual void v196(); virtual void v197(); virtual void v198(); virtual void v199(); virtual void v200(); virtual void v201(); virtual void v202(); virtual void v203();
    virtual void v204(); virtual void v205(); virtual void v206(); virtual void v207(); virtual void v208(); virtual void v209(); virtual void v210(); virtual void v211();
    virtual void v212(); virtual void v213(); virtual void v214(); virtual void v215(); virtual void v216(); virtual void v217(); virtual void v218(); virtual void v219();
    virtual void v220(); virtual void v221(); virtual void v222(); virtual void v223(); virtual void v224(); virtual void v225(); virtual void v226(); virtual void v227();
    virtual void v228(); virtual void v229(); virtual void v230(); virtual void v231(); virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235();
    virtual void v236(); virtual void v237(); virtual void v238(); virtual void v239(); virtual void v240(); virtual void v241(); virtual void v242(); virtual void v243();
    virtual void v244(); virtual void v245(); virtual void v246(); virtual void v247(); virtual void v248(); virtual void v249(); virtual void v250(); virtual void v251();
    virtual void v252(); virtual void v253(); virtual void v254(); virtual void v255(); virtual void v256(); virtual void v257(); virtual void v258(); virtual void v259();
    virtual void v260(); virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264(); virtual void v265(); virtual void v266(); virtual void v267();
    virtual void v268(); virtual void v269(); virtual void v270(); virtual void v271(); virtual void v272(); virtual void v273(); virtual void v274(); virtual void v275();
    virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279(); virtual void v280(); virtual void v281(); virtual void v282(); virtual void v283();
    virtual void v284(); virtual void v285(); virtual void v286(); virtual void v287(); virtual void v288(); virtual void v289(); virtual void v290(); virtual void v291();
    virtual void v292();
    virtual void SetQuestAsFailed_slot293(const CCharString& questName);   // slot 293 (+0x494)
    virtual void v294(); virtual void v295(); virtual void v296(); virtual void v297(); virtual void v298(); virtual void v299(); virtual void v300(); virtual void v301();
    virtual void v302(); virtual void v303(); virtual void v304(); virtual void v305(); virtual void v306(); virtual void v307(); virtual void v308(); virtual void v309();
    virtual void v310(); virtual void v311(); virtual void v312(); virtual void v313(); virtual void v314(); virtual void v315(); virtual void v316(); virtual void v317();
    virtual void v318(); virtual void v319(); virtual void v320(); virtual void v321(); virtual void v322(); virtual void v323(); virtual void v324(); virtual void v325();
    virtual void v326(); virtual void v327(); virtual void v328(); virtual void v329(); virtual void v330(); virtual void v331(); virtual void v332(); virtual void v333();
    virtual void v334(); virtual void v335(); virtual void v336(); virtual void v337(); virtual void v338(); virtual void v339(); virtual void v340(); virtual void v341();
    virtual void v342(); virtual void v343(); virtual void v344(); virtual void v345(); virtual void v346(); virtual void v347(); virtual void v348(); virtual void v349();
    virtual void v350(); virtual void v351(); virtual void v352(); virtual void v353(); virtual void v354(); virtual void v355(); virtual void v356(); virtual void v357();
    virtual void v358(); virtual void v359(); virtual void v360(); virtual void v361(); virtual void v362(); virtual void v363(); virtual void v364(); virtual void v365();
    virtual void v366(); virtual void v367(); virtual void v368(); virtual void v369(); virtual void v370(); virtual void v371(); virtual void v372(); virtual void v373();
    virtual void v374(); virtual void v375(); virtual void v376(); virtual void v377(); virtual void v378(); virtual void v379(); virtual void v380(); virtual void v381();
    virtual void v382(); virtual void v383(); virtual void v384(); virtual void v385(); virtual void v386(); virtual void v387(); virtual void v388(); virtual void v389();
    virtual void v390(); virtual void v391(); virtual void v392(); virtual void v393(); virtual void v394(); virtual void v395(); virtual void v396(); virtual void v397();
    virtual void v398(); virtual void v399(); virtual void v400(); virtual void v401(); virtual void v402(); virtual void v403(); virtual void v404(); virtual void v405();
    virtual void v406(); virtual void v407(); virtual void v408(); virtual void v409(); virtual void v410(); virtual void v411(); virtual void v412(); virtual void v413();
    virtual void v414(); virtual void v415(); virtual void v416(); virtual void v417(); virtual void v418(); virtual void v419(); virtual void v420(); virtual void v421();
    virtual void v422(); virtual void v423(); virtual void v424(); virtual void v425(); virtual void v426(); virtual void v427(); virtual void v428(); virtual void v429();
    virtual void v430(); virtual void v431(); virtual void v432(); virtual void v433(); virtual void v434(); virtual void v435(); virtual void v436(); virtual void v437();
    virtual void v438(); virtual void v439(); virtual void v440(); virtual void v441(); virtual void v442(); virtual void v443(); virtual void v444(); virtual void v445();
    virtual void v446(); virtual void v447(); virtual void v448(); virtual void v449(); virtual void v450(); virtual void v451(); virtual void v452(); virtual void v453();
    virtual void v454(); virtual void v455(); virtual void v456(); virtual void v457(); virtual void v458(); virtual void v459(); virtual void v460(); virtual void v461();
    virtual void v462(); virtual void v463(); virtual void v464(); virtual void v465(); virtual void v466(); virtual void v467(); virtual void v468(); virtual void v469();
    virtual void v470(); virtual void v471(); virtual void v472(); virtual void v473(); virtual void v474(); virtual void v475(); virtual void v476();
    virtual void MarkThing_slot477(const CScriptThing& thing, bool flag);   // slot 477 (+0x774)
};
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF

#include "engine/CPredicateBase.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                         // vtable 0x012C32F0: a filter holding a script thing
    CScriptThing m_thing;                     // +0x04
    CIsThingAlive(const CScriptThing& thing) : m_thing(thing) { }
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const;
    virtual ~CIsThingAlive() { }                         // 0x00E241B0 (out of line in this module)
};
}
using NScript::CIsThingAlive;
struct CQ_SunnyvaleMasterData {
    unsigned char _pad00[4];
    long PostSavePosition;                    // +0x04 EGameflowPosition
};
namespace NScript {
class CV_TravellingHeroesScript {
public:
    void PlayCutscene(CCharString name);   // 0x00EE2DB0 (one CCharString by value)
public:
    class CTH_Trigger_Guild_Rose;    // the entity class below (naming wave 35)
};
}
using NScript::CV_TravellingHeroesScript;
class CScriptBase;
class CPersistContext;
class CGameScriptInterface;
class CEntityScriptBase
{
public:
    virtual ~CEntityScriptBase();     // 0x00F35B40; the seven slots of the class table 0x012C3224
    virtual void Main() = 0;
    virtual void Init();
    virtual CScriptBase* GetParentScript() const = 0;
    virtual void OnPersist(CPersistContext&);
    virtual void OnPredicateFail();
    virtual void OnInterrupted();

       // retail slot 0 (the stand-in is polymorphic, as retail: the vptr moves here)

public:
    bool IsActiveThreadTerminating() const;   // 0x00F35B30
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
public:
    CGameScriptInterface* Game;
    CScriptThing Me;
};

namespace NScript {
class CV_TravellingHeroesScript::CTH_Trigger_Guild_Rose : public CEntityScriptBase {
public:
                     // +0x08
    CV_TravellingHeroesScript* ParentClass;   // +0x14
    CQ_SunnyvaleMasterData*   PMasterData;    // +0x18
private:
    virtual void Main();                          // PDB ?Main@CTH_Trigger_Guild_Rose@CV_TravellingHeroesScript@NScript@@EAEXXZ
    virtual void Init();
    virtual void OnPredicateFail();
public:
    virtual CScriptBase* GetParentScript() const;
};
}

// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_TravellingHeroesScript::CTH_Trigger_Guild_Rose::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->Update();
    if (IsActiveThreadTerminating())
        return;
    Game->MarkThing_slot477(Me, true);
    if (PMasterData->PostSavePosition > 200) {
        if (IsDistanceBetweenThingsUnder(Me, Game->GetHero_slot70(), 20.0f)) {
            if (!IsActiveThreadTerminating()) {
                ParentClass->PlayCutscene(CCharString("CS_TRAVHERO_ROSEQUEST", -1));
                {
                    CCharString questName("DUMMY_QUEST_2", -1);
                    Game->SetQuestAsFailed_slot293(questName);
                }
                Game->ReleaseThing_slot108(Me, 0, true);
            }
        }
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_TravellingHeroesScript::CTH_Trigger_Guild_Rose& other) { return new NScript::CV_TravellingHeroesScript::CTH_Trigger_Guild_Rose(other); }
}
