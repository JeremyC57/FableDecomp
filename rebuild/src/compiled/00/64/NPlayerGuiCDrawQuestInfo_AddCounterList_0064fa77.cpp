// NPlayerGui::CDrawQuestInfo::AddCounterList(const CCharString& sprite, long count, float scale) -- add a CQuestInfoElementCounterList for the script sprite to the quest-info panel and return its element ID
// Leaf: ?AddCounterList@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@JM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064FA77, 104 bytes, thiscall, `ret 0Ch`, ebp frame.
// Identity (proven): Ego_r.pdb ?AddCounterList@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@JM@Z; it news a 0x28-byte CQuestInfoElementCounterList
//   (ctor 0x00656C0A, Ego_r.pdb ??0CQuestInfoElementCounterList@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z) and holds it in CCountedPointer<CQuestInfoElementCounterList>
//   (0x00657138); its caller is CGameScriptInterface::AddQuestInfoCounterList 0x00891B50 (tail jump). The manifest's "CDrawQuestInfo::AddCounter" is propagated across byte-identical bodies.
// Callees: CDrawQuestInfo::GetScriptSpriteBySymbol(const CCharString&) 0x0064A37B, operator new 0x00BFEA1A, the element ctor
//   0x00656C0A, CCountedPointer<CQuestInfoElementCounterList>(CQuestInfoElementCounterList*) 0x00657138, the converting CCountedPointer<CQuestInfoElement>(const
//   CCountedPointer<CQuestInfoElementCounterList>&) 0x00654C05 (built in the by-value argument slot), CDrawQuestInfo::AddElement 0x0064A3ED,
//   ~CCountedPointer<CQuestInfoElementCounterList> 0x00654BD9.
// Shape (family M177, representative 0x0064FA0F): the ID is read through the counted pointer before its destructor.
//   `optimize("s", on)` (VC7.1 gives the row its frame pointer by itself).
// Name fix (NF383, 2026-11-24): the release this row calls at 0x00654BD9 is ReleaseData, not the destructor: retail has no ICF and the
//   44-byte body is jumped to by the 5-byte destructor COMDAT 0x00655376 (`jmp 0x00654BD9`), the CComponent / CAction / CList pattern of
//   engine/CCountedPointer.h (~CCountedPointer() { ReleaseData(); }; FableWin: ~CCountedPointer 17 bytes calls ReleaseData). The opt-in
//   below makes the destructor that inline wrapper, so the call binds ?ReleaseData@ for CCountedPointer<CQuestInfoElementCounterList>.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLPUSHBACK
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDELEMENT
#define FABLE_RETAIL_CDRAWQUESTINFO_ADD_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTERLIST_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace NPlayerGui {
long CDrawQuestInfo::AddCounterList(const CCharString& sprite, long count, float scale)
{
    long spriteIndex = GetScriptSpriteBySymbol(sprite);
    CCountedPointer<CQuestInfoElementCounterList> element(new CQuestInfoElementCounterList(spriteIndex, count, scale));
    AddElement(element);
    return element->ID;
}
}
