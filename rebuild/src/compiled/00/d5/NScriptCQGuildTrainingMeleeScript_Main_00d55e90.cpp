// CQ_GuildTrainingMeleeScript::Main() -- the guild melee lesson's main: bind the TheRealGuildmaster / MeleeOpponent / MeleeThunder entity scripts, teleport the guildmaster to his teaching stand, create the teen Whisper at her marker (hero faction), take Whisper and the hero under scripted control, play CS_GUILD_MELEE_INTRO in a paused movie sequence, set the quest-card objective, add story log entry 40 and show the melee tutorial until it is clicked past
// Leaf: ?Main@CQ_GuildTrainingMeleeScript@NScript@@UAEXXZ
// (Leaf line added by NF178, 2026-11-20: the symbol the HEAD object defines; the row had none.)
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D55E90, length 1820 bytes.
// Callees: operator new 0x00BFEA1A, operator delete 0x00BFE9BC, CCharString(const char*, long) 0x0099EBF0 /
//   CCharString(const CCharString&) 0x0099EC30 / ~CCharString 0x0099EAE0, ~CBaseClass 0x0099A2E0, ~CScriptThing 0x004AA840,
//   CBaseObject ctor/dtor 0x0099A380 / 0x0099A430, scripted-thing handle IsValid 0x00CD23B9 / Release 0x00CD2770 /
//   operator= 0x008ABD10 / dtor 0x007E74D0, movie PImp dtor 0x006E7AB0, cast map ctor 0x00CDBF70 / dtor 0x00CDBFB0 /
//   operator[] 0x00CD3D2E, RunCutsceneMacro 0x00CBFB7D (__fastcall), AddLogbookStoryEntry 0x00CBE87F (__fastcall),
//   CScriptBase::IsActiveThreadTerminating 0x00CB7940 / AddEntityScriptBinding 0x00CB8230 / PostAddScriptedEntities
//   0x00CB8930; binding allocators 0x00D565C0 / 0x00D566A0 / 0x00D57FA0 (binding vtable 0x012D0304); the game script
//   interface (+0x40) slots 7, 8, 41, 64, 70, 72, 91, 118, 296, 370, 371, 379, 472, 521, 601; CScriptThing::GetPos (slot 6).
// Layout (retail = Ego_r.pdb - 0x14): GenericTutorialCounter +0x48, TutorialState +0x4c, TalkedToWhisper +0x50.
// Shape: bindings as the landed CQ_GuildTrainingWoodsMeleeScript::Main 0x00D66620; cast/movie as the landed
//   CQ_HeroSoulsBriarScript::PlayCutscene 0x00D823A0; handle / thing destructors as the landed CMeleeThunder::Main 0x00D58080
//   (inline only at the first wait loop's return; every later exit, and the closing return that the tutorial-not-shown
//   path shares, sits under in-body inline_depth(0) and calls the out-of-line copies; an inline_depth(0) at the closing
//   brace instead pushes the movie's ctor/base dtor out of line too).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (struct->class; already NScript). Same bytes.
#include "fable_compiler.h"
#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    CCharString(const CCharString& other);              // 0x0099EC30
    ~CCharString();                                     // 0x0099EAE0
};
void* __cdecl operator new(unsigned int size);          // 0x00BFEA1A
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
class CCPPointerInfo { public:                                 // CCountedPointer's shared block
    long RefCount;                                      // +0
    void (__fastcall* DeleteFunc)(void* data);          // +4
    void* Data;                                         // +8
};
template <class T> class CCountedPointer { public:
    T*              Data;
    CCPPointerInfo* Info;
    CCountedPointer() : Data(0), Info(0) {}
    ~CCountedPointer()
    {
        if (Info) {
            --Info->RefCount;
            if (Info->RefCount == 0) {
                Info->DeleteFunc(Info->Data);
                delete Info;
            }
        }
        Data = 0;
        Info = 0;
    }
};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::~CScriptThing() {}
// S2_SUBDEF-4 one-definition respell (MC2_SFWE_1): the body in the shape of the home row 0x004AB060 (now pick-any), so this TU's copy equals it.
inline void CScriptThing::SetFriendsWithEverythingFlag(bool on) { CScriptThing* imp = PImp.Data; if (imp) imp->SetFriendsWithEverythingFlag(on); }
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
class CScriptGameResourceObjectBase : public CBaseObject { public:    // vtable 0x0126008C
    CScriptGameResourceObjectBase() { }
    FABLE_FORCEINLINE ~CScriptGameResourceObjectBase() { }
};
#include "engine/fable_slot_types.h"
class CScriptGameResourceObjectScriptedThingBase : public CScriptGameResourceObjectBase { public:   // vtable 0x0127094C, 0x10 bytes
    CCountedPointer<void> PImp;                         // +0x08 Data, +0x0c Info
    CScriptGameResourceObjectScriptedThingBase() { }
    // implicit destructor (stores no vptr); out-of-line copy 0x007E74D0
    CScriptGameResourceObjectScriptedThingBase& operator=(const CScriptGameResourceObjectScriptedThingBase& other);   // 0x008ABD10
    bool IsValid() const;                                 // 0x00CD23B9
    void Release();                                     // 0x00CD2770
public:
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 29
#include "engine/CScriptGameResourceObjectScriptedThingBaseSlots.h"
};
struct CMovieImpPointer {
    void* Data;
    void* Info;
    FABLE_FORCEINLINE CMovieImpPointer() : Data(0), Info(0) {}
    ~CMovieImpPointer();                                // 0x006E7AB0
};
class CScriptGameResourceObjectMovieBase : public CScriptGameResourceObjectBase { public:   // vtable 0x01260EF4
    CMovieImpPointer PImp;
};
// Cast map: the shared STLport 4.6 map (stlport/fable_map.h, retail branch), Ego_r.pdb spelling map<CCharString, CScriptGameResourceObjectScriptedThingBase>:
//   no-argument ctor 0x00CDBF70, ~map 0x00CDBFB0 and operator[] 0x00CD3D2E (the last two declared only, as 0x00D29880).
#define FABLE_RETAIL_STLP_MAP
// The tree destructor, clear 0x00CD3699 and _M_erase 0x00CD344A are other rows' COMDATs: declaration only here (NF178b).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "stlport/fable_map.h"
void __fastcall RunCutsceneMacro(const CCharString& name, std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>& cast, std::map<CCharString, bool>* flags,
                                 std::map<CCharString, CCharString>* args, bool a5, bool a6);   // 0x00CBFB7D
void __fastcall AddLogbookStoryEntry(long index);       // 0x00CBE87F
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
enum ETutorialCategory { TUTORIAL_CATEGORY_NONE };
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
class CScriptDataBase;
class CEntityScriptBase;
class __declspec(novtable) CEntityScriptBindingBase { public:
    virtual const CCharString& GetEntityScriptName() const = 0;
};
template <class T> struct CEntityScriptBinding : CEntityScriptBindingBase {
    typedef CCountedPointer<CEntityScriptBase> (__fastcall *TAllocFunc)(T& parent, CScriptDataBase* data, const CScriptThing& thing);
    CCharString     EntityScriptName;                   // +0x04
    T*              PParentScript;                      // +0x08
    void (T::*Func)();                                  // +0x0c
    TAllocFunc      ClassAllocFunc;                     // +0x10
    bool            ClassAllocValid;                    // +0x14
    unsigned long   Flags;                              // +0x18
    CEntityScriptBinding(const CCharString& name, T* parent, TAllocFunc alloc, unsigned long flags)
        : EntityScriptName(name), PParentScript(parent), ClassAllocFunc(alloc), ClassAllocValid(true), Flags(flags) {}
    virtual const CCharString& GetEntityScriptName() const { return EntityScriptName; }
};
namespace NScript {
}   // namespace NScript (CScriptBase is global in retail)
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"
namespace NScript {
class CQ_GuildTrainingMeleeScript : public CScriptBase {
public:
    struct CTheRealGuildmaster { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_GuildTrainingMeleeScript& parent, CScriptDataBase* data, const CScriptThing& thing); };   // 0x00D565C0
    struct CMeleeOpponent { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_GuildTrainingMeleeScript& parent, CScriptDataBase* data, const CScriptThing& thing); };        // 0x00D566A0
    struct CMeleeThunder { static CCountedPointer<CEntityScriptBase> __fastcall Alloc(CQ_GuildTrainingMeleeScript& parent, CScriptDataBase* data, const CScriptThing& thing); };         // 0x00D57FA0
    CGameScriptInterface* Game;                         // +0x40
    void*                 Data;                         // +0x44
    long                  GenericTutorialCounter;       // +0x48
    long                  TutorialState;                // +0x4c
    bool                  TalkedToWhisper;              // +0x50
    void Main();
};
void CQ_GuildTrainingMeleeScript::Main()
{
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_GuildTrainingMeleeScript>("TheRealGuildmaster", this, &CTheRealGuildmaster::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_GuildTrainingMeleeScript>("MeleeOpponent", this, &CMeleeOpponent::Alloc, 1));
    AddEntityScriptBinding(new CEntityScriptBinding<CQ_GuildTrainingMeleeScript>("MeleeThunder", this, &CMeleeThunder::Alloc, 1));
    PostAddScriptedEntities();
    Game->PostAddScriptedEntities();
    Game->EntityTeleportToThing(Game->GetThingWithScriptName("TheRealGuildmaster"), Game->GetThingWithScriptName("M_MeleeTeacherStand"), false);
    CScriptThing whisper = Game->CreateCreature("CREATURE_RIVAL_HERO_WHISPER_TEEN_APPRENTICE", Game->GetThingWithScriptName("MK_GTWU_WHISPER").GetPos(), "MeleeOpponent", false);
    Game->EntitySetInFaction(whisper, "FACTION_HERO");
    whisper.SetFriendsWithEverythingFlag(true);
    CScriptGameResourceObjectScriptedThingBase whisperHandle;
    if (whisperHandle.IsValid())
        whisperHandle.Release();
    while (!Game->StartScriptingEntity(whisper, whisperHandle, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        {
            return;
        }
    Game->EntitySetAllowBossPhaseChanges(whisper, false);
    CScriptGameResourceObjectScriptedThingBase heroHandle;
    if (heroHandle.IsValid())
        heroHandle.Release();
    while (!Game->StartScriptingEntity(Game->GetHero(), heroHandle, (EScriptAIPriority)4)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            {
                return;
            }
    }
    if (IsActiveThreadTerminating())
        {
            return;
        }
    {
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["HERO"] = heroHandle;
        cast["WHISPER"] = whisperHandle;
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CGameScriptInterface* game = Game;
        game->PauseAllNonScriptedEntities(true);
        Game->FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_GUILD_MELEE_INTRO", cast, 0, 0, false, true);
        Game->FixMovieSequenceCamera(false);
        TalkedToWhisper = true;
        game->PauseAllNonScriptedEntities(false);
    }
    Game->SetQuestCardObjective("Q_GuildTraining", "TEXT_QUEST_GUILD_TRAINING_OBJECTIVE_03", "", "");
    AddLogbookStoryEntry(40);
    if (Game->DisplayTutorial((ETutorialCategory)26)) {
        if (IsActiveThreadTerminating())
            {
                return;
            }
        while (!Game->MsgIsTutorialClickedPast()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                {
                    return;
                }
        }
        if (IsActiveThreadTerminating())
            {
                return;
            }
    }
    {
        return;
    }
}
}