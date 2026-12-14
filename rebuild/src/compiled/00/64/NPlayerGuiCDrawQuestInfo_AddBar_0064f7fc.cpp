// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets). Spellings unified: 00654b36: ??$?0UCQuestInfoElementBar@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABU?$CCountedPointer@UCQuestInfoElementBar@NPlayerGui@@@1@@Z -> ??$?0UCQuestInfoElementBar@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABV?$CCountedPointer@UCQuestInfoElementBar@NPlayerGui@@@1@@Z; 0064a3ed: ?AddElement@CDrawQuestInfo@NPlayerGui@@QAEXU?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@2@@Z -> ?AddElement@CDrawQuestInfo@NPlayerGui@@QAEXV?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@2@@Z
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawQuestInfo::AddBar(float, float, const CRGBColour&, const CRGBColour&, const CCharString&, const CCharString&, float) -- create a bar element with the two symbols' sprites, append it through AddElement and return its new ID
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0064F7FC, length 137 bytes.
//   Callees: CDrawQuestInfo::GetScriptSpriteBySymbol(const CCharString&) @ 0x0064A37B (twice), operator new @ 0x00BFEA1A,
//   CQuestInfoElementBar::CQuestInfoElementBar(float, float, const CRGBColour&, const CRGBColour&, long, long, float) @ 0x00656B1B
//   (vtable 0x0125A444), CCountedPointer<CQuestInfoElementBar>::CCountedPointer(T*) @ 0x0065707E, the converting copy
//   CCountedPointer<CQuestInfoElement>(const CCountedPointer<CQuestInfoElementBar>&) @ 0x00654B36,
//   CDrawQuestInfo::AddElement(CCountedPointer<CQuestInfoElement>) @ 0x0064A3ED, ~CCountedPointer<CQuestInfoElementBar> @ 0x00654B0A.
//   Layout: CQuestInfoElementBar PDB 88 bytes (retail allocation 0x58): Value +0x1c, MaxValue +0x20, MinValue +0x24, Colour +0x28,
//   FadeColour +0x2c, Graphic1 +0x30, Graphic2 +0x34 (retail offsets).
//   Shape: as the timer/counter adders (0x0064F93F / 0x0064F9A7): frame-pointer size TU, both sprite lookups in named locals
//   (edi, ebx) before the allocation, null-checked placement constructor with three float arguments copied through the x87,
//   by-value base pointer converted in the argument area, the ID read through the local before its destructor; `ret 1Ch`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0064f7fc (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AddBar@CDrawQuestInfo@NPlayerGui@@QAEJMMABVCRGBColour@@0ABVCCharString@@1M@Z
// Flags: /O2 /Oy /W3
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDELEMENT
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLPUSHBACK
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/EGameAction.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"

long NPlayerGui::CDrawQuestInfo::AddBar(float maximum, float minimum,
        const CRGBColour& colour, const CRGBColour& fadeColour,
        const CCharString& first, const CCharString& second, float scale)
{
    long graphic1 = GetScriptSpriteBySymbol(first);
    long graphic2 = GetScriptSpriteBySymbol(second);
    CCountedPointer<CQuestInfoElementBar> bar(new CQuestInfoElementBar(
        maximum, minimum, colour, fadeColour, graphic1, graphic2, scale));
    AddElement(bar);
    return bar->ID;
}
