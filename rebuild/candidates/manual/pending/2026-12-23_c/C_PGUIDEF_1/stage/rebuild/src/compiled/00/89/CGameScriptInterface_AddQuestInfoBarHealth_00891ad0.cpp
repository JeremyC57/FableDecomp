// CGameScriptInterface::AddQuestInfoBarHealth(const CScriptThing& thing, const CRGBColour& colour, const CCharString& name, float value) const -- when the script thing is valid and holds a live physical thing (+0x91 bit 0 clear, +0x6c bit 1), add a health bar for it to the quest info display (0x013B8790 -> +0x1c8, CDrawQuestInfo::AddBarHealth @ 0x0064F885) and return its id; else 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00891AD0, length 73 bytes.
// Callees: the script thing validated through its virtual slot 75 (+0x12c), the thing fetched through slot 11 (+0x2c), CDrawQuestInfo::AddBarHealth @ 0x0064F885 (a tail jump: the thing overwrites the script thing's argument slot). Shape: `mov [esp+4],eax ; jmp`, `xor eax,eax` on the other path, `ret 10h`.
// Leaf: ?AddQuestInfoBarHealth@CGameScriptInterface@@UBEJABVCScriptThing@@ABVCRGBColour@@ABVCCharString@@M@Z
// C_PGUIDEF_1: on the shared headers; the quest info is reached through CPlayerGui's singleton (PClass 0x013B8790), the row-local thing, string and GUI models are gone. Bytes unchanged.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_GETQUESTINFO
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDBARHEALTH
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"

long CGameScriptInterface::AddQuestInfoBarHealth(const CScriptThing& thing, const CRGBColour& colour, const CCharString& name, float value) const
{
    if (thing.IsAlive()) {
        CThing* tracked = thing.GetPThing();
        if (tracked && !tracked->IsDead() && (tracked->GetTypeFlags() & 2))
            return CPlayerGui::Get().GetQuestInfo().AddBarHealth(*static_cast<CThingPhysical*>(tracked), colour, name, value);
    }
    return 0;
}
