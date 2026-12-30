// CTCInventoryStats::GetCreatureGroupAsString(unsigned long groups) -- the text of the first creature group in a mask, "other" when none is set
// Leaf: ?GetCreatureGroupAsString@CTCInventoryStats@@QAE?AVCWideString@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CC9AD, 528 bytes, `ret 8` (hidden CWideString result); size-optimised TU with a frame pointer. Caller: 0x005CD6DD.
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, operator+(const CCharString&, const CCharString&) 0x0099F570,
//   NGameText::CDataBank::GetTextBySymbol 0x009C95E0.
// Shape: one return a test, in the order of Fable.exe: the summoner (0x4000000) stands before the ice troll (0x2000000).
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
CWideString CTCInventoryStats::GetCreatureGroupAsString(unsigned long groups)
{
    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
    if (groups & 0x1)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRVILLAGERS"));
    if (groups & 0x2)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRGUARDS"));
    if (groups & 0x4)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRBANDITS"));
    if (groups & 0x8)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRBALVERINES"));
    if (groups & 0x10)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRWHITEBALVERINES"));
    if ((groups & 0x20) || (groups & 0x40))
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRHOBBES"));
    if (groups & 0x80)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRSCREAMERS"));
    if (groups & 0x100)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRWASPS"));
    if (groups & 0x200)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRSCORPIONS"));
    if ((groups & 0x400) || (groups & 0x800))
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRUNDEAD"));
    if (groups & 0x1000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRRIVALHEROES"));
    if (groups & 0x2000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRNYMPHS"));
    if (groups & 0x4000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRMINIONS"));
    if (groups & 0x8000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CREARTHTROLLS"));
    if (groups & 0x10000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRROCKTROLLS"));
    if (groups & 0x20000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRDRAGONS"));
    if (groups & 0x40000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRBEETLES"));
    if (groups & 0x80000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRSCORPIONKINGS"));
    if (groups & 0x100000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRKRAKEN"));
    if (groups & 0x400000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRWASPQUEENS"));
    if (groups & 0x800000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRFAMILYMEMBERS"));
    if (groups & 0x1000000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRBIRDS"));
    if (groups & 0x4000000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRSUMMONER"));
    if (groups & 0x2000000)
        return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CRICETROLL"));
    return bank.GetTextBySymbol(CCharString("TEXT_GUI_STATS_LABEL_") + CCharString("CROTHER"));
}
