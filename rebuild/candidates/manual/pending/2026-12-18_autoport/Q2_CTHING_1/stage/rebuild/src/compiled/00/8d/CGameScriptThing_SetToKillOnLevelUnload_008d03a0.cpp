// Leaf: ?SetToKillOnLevelUnload@CGameScriptThing@@UAEX_N@Z
// CGameScriptThing::SetToKillOnLevelUnload(bool kill) -- when the intelligent pointer at +0xc holds a live thing (not dead: +0x91 bit 0), forward the flag to it (CThing::SetToKillOnLevelUnload @ 0x004C9C40)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D03A0, length 64 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 three times (on +0xc; the pointer re-fetched for every access), CThing::SetToKillOnLevelUnload @ 0x004C9C40 (on the thing, the flag).
// Shape: the intelligent pointer's address kept in esi, `ret 4`.
// Naming (PLAN7 Q2 class:CThing): the callee is now the shared engine/CThing.h CThing (FABLE_RETAIL_CTHING_MOREACCESS declares
//   ?SetToKillOnLevelUnload@CThing@@QAEX_N@Z, Ego_r + FableWin; the 0x004C9C40 self) through CGameScriptThing::PThing (+0x0c,
//   engine/CGameScriptThing.h); the dead test is CThing::IsDead (+0x91 bit 0). Replaces the local CThing_Retail model.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_VIRTUALS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CGameScriptThing.h"

void CGameScriptThing::SetToKillOnLevelUnload(bool kill)
{
    if (PThing.Get()) {
        if (!PThing.Get()->IsDead())
            PThing.Get()->SetToKillOnLevelUnload(kill);
    }
}
