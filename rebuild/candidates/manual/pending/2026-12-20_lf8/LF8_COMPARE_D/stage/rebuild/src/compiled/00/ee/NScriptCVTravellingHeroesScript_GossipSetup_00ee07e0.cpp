// CV_TravellingHeroesScript::GossipSetup(CCharString category, CCharString rumour, CCharString village,
// CCharString faction) -- register a gossip category with its rumour and village, and its faction (FACTION_GUILD
// expands to the guild apprentices, the guild servants and the villagers)
// Leaf: ?GossipSetup@CV_TravellingHeroesScript@NScript@@QAEXVCCharString@@000@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE07E0, 328 bytes (padded to 336), `ret 0x10` (four strings by value).
// Callees: CCharString(const char*, long) @ 0x0099EBF0 / ~ @ 0x0099EAE0, the string compare @ 0x00411570 (__fastcall,
//          same-TU stand-in); CGameScriptInterface slots 717 AddRumourCategory (+0xb34), 718 AddNewRumourToCategory
//          (+0xb38), 721 AddGossipVillage (+0xb44), 722 AddGossipFactionToCategory (+0xb48).
// Layout: interface at +0x40 (CQuestScriptBase model).
// Shape: CCharString::operator==(const char*) inline (an empty handle compares the literal with "", inlined as a
//        14-byte repe cmpsb); the callee destroys its four by-value strings at its end.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
#include <string.h>
// LF8 (link-first, Compare_00411570 family D): the local CBasicString / CCharStringData / CCharString model and the made-up same-TU strong stand-in
//   `long __fastcall Compare_00411570(const char*, const char*)` are replaced by the shared fable_string.h; the comparison calls
//   ?Compare@?$CBasicString@D@@KIJPBD0@Z, the PDB name of 0x00411570 (the landed home), whose body stays visible through FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 form) as a pick-any copy identical to the home.
//   The text equality uses the existing forced-inline CBasicString<char>::operator==(const char*) (FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
//   with FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27, the 0x00E4FB8F form): the plain inline body is called out of line here, where
//   retail expands it (`call Compare ; neg ; sbb ; inc`). The object's pick-any copies of Compare and of ??8?$CBasicString@D@@QBE_NPBD@Z
//   (0x004115A0) are comdat_cmp IDENTICAL to their homes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO
#define FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27
#include "fable_string.h"

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"

struct CQuestScriptBase : CScriptBase {                  // retail 0x48 bytes
    CGameScriptInterface* GSI;                           // +0x40
    void*                 Owner;                         // +0x44
};
namespace NScript {
class CV_TravellingHeroesScript : public CQuestScriptBase {
public:
    void GossipSetup(CCharString category, CCharString rumour, CCharString village, CCharString faction);
};
} // namespace NScript
using NScript::CV_TravellingHeroesScript;

void NScript::CV_TravellingHeroesScript::GossipSetup(CCharString category, CCharString rumour, CCharString village, CCharString faction)
{
    GSI->AddRumourCategory(category);
    GSI->AddNewRumourToCategory(category, rumour);
    GSI->AddGossipVillage(category, village);
    if (faction == "FACTION_GUILD") {
        GSI->AddGossipFactionToCategory(category, "FACTION_GUILD_APPRENTICES_GOOD");
        GSI->AddGossipFactionToCategory(category, "FACTION_GUILD_SERVANTS");
        GSI->AddGossipFactionToCategory(category, "FACTION_VILLAGERS");
    } else {
        GSI->AddGossipFactionToCategory(category, faction);
    }
}