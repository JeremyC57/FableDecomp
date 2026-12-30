// CTCInventoryStats::GetFatnessAsString(float fatness) -- the text of the hero's fatness, one of five bands of a fifth each; a NaN has no band and gives L"Unbelievably Fat"
// Leaf: ?GetFatnessAsString@CTCInventoryStats@@QAE?AVCWideString@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CC862, 331 bytes, `ret 8` (hidden CWideString result); size-optimised TU with a frame pointer.
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, operator+(const CCharString&, const CCharString&) 0x0099F570,
//   NGameText::CDataBank::GetTextBySymbol 0x009C95E0, CWideString(const wchar_t*) 0x0099B6B0.
// Shape: one return a band; the first keeps its own body, the others share theirs behind the push of the literal.
#pragma optimize("s", on)
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYSTATS
#define FABLE_RETAIL_CTCINVENTORYSTATS_PERSONALITY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryStats.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
CWideString CTCInventoryStats::GetFatnessAsString(float fatness)
{
    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
    if (fatness < 0.2)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("FATNESS1"));
    if (fatness >= 0.2 && fatness < 0.4)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("FATNESS2"));
    if (fatness >= 0.4 && fatness < 0.6)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("FATNESS3"));
    if (fatness >= 0.6 && fatness < 0.8)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("FATNESS4"));
    if (fatness >= 0.8)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("FATNESS5"));
    return CWideString(L"Unbelievably Fat");
}
