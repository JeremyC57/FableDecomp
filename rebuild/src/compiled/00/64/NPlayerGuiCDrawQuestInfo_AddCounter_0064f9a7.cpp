//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawQuestInfo::AddCounter(CCounter*, const CCharString&, float) -- create a counter element with the symbol's sprite, append it through AddElement and return its new ID
//   Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets). Spellings unified: 00654bc0: ??$?0UCQuestInfoElementCounter@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABU?$CCountedPointer@UCQuestInfoElementCounter@NPlayerGui@@@1@@Z -> ??$?0UCQuestInfoElementCounter@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABV?$CCountedPointer@UCQuestInfoElementCounter@NPlayerGui@@@1@@Z; 0064a3ed: ?AddElement@CDrawQuestInfo@NPlayerGui@@QAEXU?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@2@@Z -> ?AddElement@CDrawQuestInfo@NPlayerGui@@QAEXV?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@2@@Z
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0064F9A7, length 104 bytes (twin of the timer adder 0x0064F93F).
//   Callees: CDrawQuestInfo::GetScriptSpriteBySymbol(const CCharString&) @ 0x0064A37B, operator new @ 0x00BFEA1A,
//   CQuestInfoElementCounter::CQuestInfoElementCounter(CCounter*, long, float) @ 0x00656BA2 (vtable 0x0125A4F0),
//   CCountedPointer<CQuestInfoElementCounter>::CCountedPointer(T*) @ 0x006570FA, the converting copy
//   CCountedPointer<CQuestInfoElement>(const CCountedPointer<CQuestInfoElementCounter>&) @ 0x00654BC0,
//   CDrawQuestInfo::AddElement(CCountedPointer<CQuestInfoElement>) @ 0x0064A3ED, ~CCountedPointer<CQuestInfoElementCounter> @ 0x00654B94.
//   Layout: CQuestInfoElementCounter PDB 48 bytes -> retail 0x2c (PCounter +0x1c, Graphic +0x20, Value +0x24, MaxValue +0x28).
//   Shape: as the timer adder: frame-pointer size TU, sprite lookup in a named local before the allocation, null-checked
//   placement constructor into the counted-pointer local, by-value base pointer converted in the argument area, the ID read
//   through the local before its destructor.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0064f9a7 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AddCounter@CDrawQuestInfo@NPlayerGui@@QAEJABVCCounter@@ABVCCharString@@M@Z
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

long NPlayerGui::CDrawQuestInfo::AddCounter(const CCounter& counter, const CCharString& symbol, float scale)
{
    long graphic = GetScriptSpriteBySymbol(symbol);
    CCountedPointer<CQuestInfoElementCounter> entry(new CQuestInfoElementCounter(counter, graphic, scale));
    AddElement(entry);
    return entry->ID;
}
