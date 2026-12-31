// CQ_RansomVictimScript::MakeNPCComment(name, npc, comment) -- if the NPC is alive and the comment timer has run out, start a conversation between the NPC and the hero with the NPC's pre- or post-rescue line for this comment; for the father's-guard comment also let the other NPC (the victim when the guard is speaking, else the guard) answer with its response line when it is alive, different from the speaker and the line exists; restart the comment timer and report that a comment was made
// Leaf: ?MakeNPCComment@CQ_RansomVictimScript@NScript@@QAE_NABVCCharString@@ABVCScriptThing@@W4ENPCComment@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_pGameScriptInterface (0x0143E8F8) is pDSTGame, a CGameScriptInterfaceBase* (ESTABLISHED_SPELLINGS; the
//   virtual slots are the base interface's) -- name-only (the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DE3F90, 1263 bytes (int3 padded to 1264); `ret 0Ch`.
// Callees: ~CScriptThing 0x004AA840, CScriptThing copy 0x004ABE90 (and inline), CScriptThing::IsAlive 0x004AB130 (slot 75),
//   CScriptThing::GetDataString 0x004AA900, IsActiveThreadTerminating 0x00CB7940, CCharString 0x0099EBF0 / ~ 0x0099EAE0,
//   operator+ 0x0099F690 (const char*, CCharString) / 0x0099F600 (CCharString, const char*) / 0x0099F570 (CCharString,
//   CCharString) (all __fastcall); impl slot 78 (+0x138) equality; pDSTGame 0x0143E8F8 timer slots 89, 90;
//   pGlobalScriptDef 0x0143E90C (+0x50 comment interval); Game slots 70, 72, 358, 364, 365, 366.
// Layout (retail = Ego_r.pdb - 0x14): RescuedVictim +0x4b, NPCCommentTimer +0x68.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
#include "fable_compiler.h"
#define THING_INLINE_COPY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING                       // agentNF60: was a local CWideString stand-in (ctor 0x0099B6B0, dtor 0x0099B510)
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)
extern "C" void __cdecl free(void* p);                  // 0x00BFEA14
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_EQUAL
#include "engine/CScriptThing.h"
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
inline CScriptThing::~CScriptThing() { }
FABLE_FORCEINLINE bool CScriptThing::operator!=(const CScriptThing& other) const { return !PImp->IsEqualTo(*other.PImp); }
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"
CCharString __fastcall operator+(const char* left, const CCharString& right);          // 0x0099F690
CCharString __fastcall operator+(const CCharString& left, const char* right);          // 0x0099F600
CCharString __fastcall operator+(const CCharString& left, const CCharString& right);   // 0x0099F570
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#include "engine/CGameScriptInterface.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8 ?pDSTGame@@3PAVCGameScriptInterfaceBase@@A (ESTABLISHED_SPELLINGS: the SetDSTGame writer)
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CTimer.h"
// agentNF60: the local CScriptDef model named these members descriptively; engine/CScriptDef.h (Ego_r / FableWin names at the
//   retail offsets) names them: NPCCommentInterval -> NPC_COMMENT_FREQUENCY (+0x50).
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CQ_RANSOMVICTIMSCRIPT_NPCCOMMENT
#include "engine/CQ_RansomVictimScript.h"

bool NScript::CQ_RansomVictimScript::MakeNPCComment(const CCharString& name, const CScriptThing& npc, ENPCComment comment)
{
    CScriptThing speaker = npc;
    const CScriptThing& thing = speaker;
    if (!thing.IsAlive()) {
        if (IsActiveThreadTerminating())
            return false;
        return false;
    }
    if (NPCCommentTimer.GetTime() > 0) {
        if (IsActiveThreadTerminating())
            return false;
        return false;
    }
    long conversation = Game->AddNewConversation(speaker, false, false);
    Game->AddPersonToConversation(conversation, Game->GetHero());
    if (RescuedVictim) {
        if (IsActiveThreadTerminating())
            return false;
        Game->AddLineToConversation(conversation, "TEXT_QST_B06_POST_RESC_" + speaker.GetDataString() + "_" + name, false, speaker, Game->GetHero());
    } else {
        if (IsActiveThreadTerminating())
            return false;
        Game->AddLineToConversation(conversation, "TEXT_QST_B06_PRE_RESC_" + speaker.GetDataString() + "_" + name, false, speaker, Game->GetHero());
    }
    if (comment == NPC_COMMENT_GUARD) {
        if (IsActiveThreadTerminating())
            return false;
        CScriptThing guard = Game->GetThingWithScriptName("VictimsFatherGuard");
        CScriptThing other = (guard.IsAlive() && speaker == guard) ? Game->GetThingWithScriptName("Victim") : Game->GetThingWithScriptName("VictimsFatherGuard");
        if (other.IsAlive() && other != speaker && Game->TextEntryExists("TEXT_QST_B06_PRE_RESC_" + other.GetDataString() + "_" + name + "_RESPONSE")) {
            if (IsActiveThreadTerminating())
                return false;
            Game->AddPersonToConversation(conversation, other);
            Game->AddLineToConversation(conversation, "TEXT_QST_B06_PRE_RESC_" + other.GetDataString() + "_" + name + "_RESPONSE", false, other, Game->GetHero());
        }
    }
    NPCCommentTimer = pGlobalScriptDef->NPC_COMMENT_FREQUENCY;
    return true;
}