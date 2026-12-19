// NPlayerGui::CDrawQuestInfo::AddCounter(const CCharString& sprite, long count, float scale) -- add a CQuestInfoElementCounter for the script sprite to the quest-info panel and return its element ID
// Leaf: ?AddCounter@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@JM@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064FA0F, 104 bytes, thiscall, `ret 0Ch`, ebp frame.
// Identity (proven): Ego_r.pdb ?AddCounter@CDrawQuestInfo@NPlayerGui@@QAEJABVCCharString@@JM@Z; it news a 0x2C-byte CQuestInfoElementCounter
//   (ctor 0x00656BD8, Ego_r.pdb ??0CQuestInfoElementCounter@CDrawQuestInfo@NPlayerGui@@QAE@JJM@Z) and holds it in CCountedPointer<CQuestInfoElementCounter>
//   (0x006570FA); its caller is CGameScriptInterface::AddQuestInfoCounter 0x00891B40 (tail jump). The manifest's "CDrawQuestInfo::AddCounter" is propagated across byte-identical bodies.
// Callees: CDrawQuestInfo::GetScriptSpriteBySymbol(const CCharString&) 0x0064A37B, operator new 0x00BFEA1A, the element ctor
//   0x00656BD8, CCountedPointer<CQuestInfoElementCounter>(CQuestInfoElementCounter*) 0x006570FA, the converting CCountedPointer<CQuestInfoElement>(const
//   CCountedPointer<CQuestInfoElementCounter>&) 0x00654BC0 (built in the by-value argument slot), CDrawQuestInfo::AddElement 0x0064A3ED,
//   ~CCountedPointer<CQuestInfoElementCounter> 0x00654B94.
// Shape (family M177, representative 0x0064FA0F): the ID is read through the counted pointer before its destructor.
//   `optimize("s", on)` for the TU, `optimize("y", off)` around AddCounter only (retail keeps the ebp frame there; the pick-any
//   ??_GCQuestInfoElementCounter / DeleteData / CCountedPointer copies this TU emits are frameless, as 0x00656E8E / 0x0065700A / 0x006570FA).
#pragma optimize("s", on)
// Retyped (kit LF2_QUESTCOUNTER_1) onto the shared engine/NPlayerGui_CDrawQuestInfo.h (was a local CDrawQuestInfo model whose element
//   classes had a virtual destructor, so the pick-any CCountedPointer<CQuestInfoElementCounter>::DeleteData copy this TU emits called slot 0;
//   retail's, 0x0065700A, calls the counter's ??_G 0x00656E8E directly: the PDB element classes declare no destructor).
// Name fix (NF383, 2026-11-24): the release this row calls at 0x00654B94 is ReleaseData, not the destructor: retail has no ICF and the
//   44-byte body is jumped to by the 5-byte destructor COMDAT 0x00655371 (`jmp 0x00654B94`), the CComponent / CAction / CList pattern of
//   engine/CCountedPointer.h (~CCountedPointer() { ReleaseData(); }; FableWin: ~CCountedPointer 17 bytes calls ReleaseData). The opt-in
//   below makes the destructor that inline wrapper, so the call binds ?ReleaseData@ for CCountedPointer<CQuestInfoElementCounter>.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLPUSHBACK
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDELEMENT
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/NPlayerGui_CDrawQuestInfo.h"
namespace NPlayerGui {
#pragma optimize("y", off)
long CDrawQuestInfo::AddCounter(const CCharString& sprite, long count, float scale)
{
    long spriteIndex = GetScriptSpriteBySymbol(sprite);
    CCountedPointer<CQuestInfoElementCounter> element(new CQuestInfoElementCounter(spriteIndex, count, scale));
    AddElement(element);
    return element->ID;
}
}
#pragma optimize("y", on)
