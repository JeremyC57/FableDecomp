// NPlayerGui::CDrawQuestInfo::AddTick(const CCharString& sprite, bool ticked, float scale) -- add a CQuestInfoElementTick for the script sprite to the quest-info panel and return its element ID
// Leaf: ?AddTick@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@_NM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064FADF, 104 bytes, thiscall, `ret 0Ch`, ebp frame.
// Identity (proven): Ego_r.pdb ?AddTick@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@_NM@Z; it news a 0x28-byte CQuestInfoElementTick
//   (ctor 0x00656C3C, Ego_r.pdb ??0CQuestInfoElementTick@CDrawQuestInfo@NPlayerGui@@QAE@J_NM@Z) and holds it in CCountedPointer<CQuestInfoElementTick>
//   (0x00657176); its caller is CGameScriptInterface::AddQuestInfoTick 0x00891B60 (tail jump). The manifest's "CDrawQuestInfo::AddCounter" is propagated across byte-identical bodies.
// Callees: CDrawQuestInfo::GetScriptSpriteBySymbol(const CCharString&) 0x0064A37B, operator new 0x00BFEA1A, the element ctor
//   0x00656C3C, CCountedPointer<CQuestInfoElementTick>(CQuestInfoElementTick*) 0x00657176, the converting CCountedPointer<CQuestInfoElement>(const
//   CCountedPointer<CQuestInfoElementTick>&) 0x00654C4A (built in the by-value argument slot), CDrawQuestInfo::AddElement 0x0064A3ED,
//   ~CCountedPointer<CQuestInfoElementTick> 0x00654C1E.
// Shape (family M177, representative 0x0064FA0F): the ID is read through the counted pointer before its destructor.
//   `optimize("s", on)` (VC7.1 gives the row its frame pointer by itself).
// Name fix (NF383, 2026-11-24): the release this row calls at 0x00654C1E is ReleaseData, not the destructor: retail has no ICF and the
//   44-byte body is jumped to by the 5-byte destructor COMDAT 0x0065537B (`jmp 0x00654C1E`), the CComponent / CAction / CList pattern of
//   engine/CCountedPointer.h (~CCountedPointer() { ReleaseData(); }; FableWin: ~CCountedPointer 17 bytes calls ReleaseData). The opt-in
//   below makes the destructor that inline wrapper, so the call binds ?ReleaseData@ for CCountedPointer<CQuestInfoElementTick>.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLPUSHBACK
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDELEMENT
#define FABLE_RETAIL_CDRAWQUESTINFO_ADD_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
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
long CDrawQuestInfo::AddTick(const CCharString& sprite, bool ticked, float scale)
{
    long spriteIndex = GetScriptSpriteBySymbol(sprite);
    CCountedPointer<CQuestInfoElementTick> element(new CQuestInfoElementTick(spriteIndex, ticked, scale));
    AddElement(element);
    return element->ID;
}
}
