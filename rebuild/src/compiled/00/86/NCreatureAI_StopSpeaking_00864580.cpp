// NCreatureAI::StopSpeaking(CThingCreatureBase&) -- clears the speech emote of a creature: an empty text of the lowest priority in its emote icon
// Leaf: ?StopSpeaking@NCreatureAI@@YIXAAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00864580, 92 bytes, __fastcall (the creature in ecx).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CVectorMap::LowerBound 0x0040F020 (GetTC expanded), CWideString(const wchar_t*) 0x0099B6B0 on L"" 0x0122D70C, CTCEmoteIcon::SetEmoteText 0x0071AC70, ~CWideString 0x0099B510.
// Shape: the empty text is a named local, built before the pushes of the arguments; the two zeros are pushed as immediates.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCEMOTEICON_LIFETIME
#define FABLE_RETAIL_NCREATUREAI_SPEAKING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCEmoteIcon.h"
#include "engine/NCreatureAI.h"

void __fastcall NCreatureAI::StopSpeaking(CThingCreatureBase& creature)
{
    CTCEmoteIcon* emote;
    if (creature.GetTC(TCI_EMOTEICON, &emote))
    {
        CWideString text(L"");
        emote->SetEmoteText(CTCEmoteIcon::EMOTE_PRIORITY_DEBUG_LOW, text, 0.0f, 0.0f);
    }
}
