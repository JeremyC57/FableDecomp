#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_GUARDCOMMENT
#define FABLE_RETAIL_STLP_VECTOR
// CQ_MinionClifftopChaseScript::GuardComment(CCharString comment) -- one of the hero's followers (picked at random) speaks the TEXT_QST_067_<data string>_<comment> line, when that text entry exists, in a new conversation with the hero
// Leaf: ?GuardComment@CQ_MinionClifftopChaseScript@NScript@@QAEXVCCharString@@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DA8970, 626 bytes, `ret 4` (the by-value comment is destroyed here).
// Callees: CScriptThing::GetDataString 0x004AA900 (inline at the first call, out of line at the second), ~CScriptThing
//   0x004AA840, vector<CScriptThing> dtor 0x008AC970 (out of line on the two terminating exits), CCharString operator+
//   0x0099F690 / 0x0099F600 / 0x0099F570, CCharString copy 0x0099EC30 from CScriptThing::NullString 0x0143E8EC, rand 0x00BFEB16,
//   free 0x00BFEA14; through the quest's interface (+0x40): GetHero (70), GetFollowingEntityList (231),
//   TextEntryExists (358), AddNewConversation (364), AddPersonToConversation (365), AddLineToConversation (366).
// Shape: the RestartMarker vector model (plain-inline destructor, DestroyRange + free); VC7.1's per-site frequency rule (docs/pipeline/INLINE_DEPTH_REVISIT.md) decides the
//   two terminating returns; CScriptThing has an implicit copy constructor (no CBaseClass ctor call) and an inline virtual
//   GetDataString that VC7.1 inlines at the first site only, as retail. Relocation targets checked (probe/rpair.py).
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (struct->class; already NScript). Same bytes.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x0143E8EC is CScriptThing::NullString (?NullString@CScriptThing@@1VCCharString@@A, the
//   engine/CScriptThing.h spelling; Ego_r.pdb + FableWin.pdb `dynamic initializer for 'CScriptThing::NullString'', initializer 0x01224C50 landed by agentFAM09); was g_EmptyString.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
CCharString __fastcall operator+(const char* left, const CCharString& right);          // 0x0099F690
CCharString __fastcall operator+(const CCharString& left, const char* right);          // 0x0099F600
CCharString __fastcall operator+(const CCharString& left, const CCharString& right);   // 0x0099F570
extern "C" int __cdecl rand();                          // 0x00BFEB16
extern "C" void __cdecl free(void* block);              // 0x00BFEA14

#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_CSCRIPTTHING_ORIGINAL_ACCESS
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
inline CScriptThing::~CScriptThing() {}
inline CCharString CScriptThing::GetDataString() const {
    if (PImp.IsNull()) return NullString;
    return PImp->GetDataString();
}

#include "stlport/fable_containers.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_MinionClifftopChaseScript.h"

void NScript::CQ_MinionClifftopChaseScript::GuardComment(CCharString comment)
{
    std::vector<CScriptThing> followers;
    Game.GetFollowingEntityList(Game.GetHero(), followers);
    if (followers.size() != 0) {
        if (IsActiveThreadTerminating())
            return;
        CScriptThing guard = followers[rand() % followers.size()];
        if (Game.TextEntryExists("TEXT_QST_067_" + guard.GetDataString() + "_" + comment)) {
            if (IsActiveThreadTerminating())
                return;
            long conversation = Game.AddNewConversation(guard, false, false);
            Game.AddPersonToConversation(conversation, Game.GetHero());
            Game.AddLineToConversation(conversation, "TEXT_QST_067_" + guard.GetDataString() + "_" + comment, false, guard, Game.GetHero());
        }
    }
}
