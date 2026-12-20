// Naming (NF491 sr491): self ?AddBarHealth@CDrawQuestInfo@NPlayerGui@@QAEJPBVCThingPhysical@@ABVCRGBColour@@ABVCCharString@@M@Z -> ?AddBarHealth@CDrawQuestInfo@NPlayerGui@@QAEJABVCThingPhysical@@ABVCRGBColour@@ABVCCharString@@M@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
// NPlayerGui::CDrawQuestInfo::AddBarHealth(const CThingPhysical* thing, const CRGBColour& colour, const CCharString& symbol, float scale) -- return the ID of the health bar already tracking this thing, else create one with the symbol's sprite, append it through AddElement and return its new ID
// Leaf: ?AddBarHealth@CDrawQuestInfo@NPlayerGui@@QAEJABVCThingPhysical@@ABVCRGBColour@@ABVCCharString@@M@Z
// Link-first port (kit LF6_BARHEALTH_1, 2026-12-19): the local CCharString / CRGBColour / CThingPhysical / CIntelligentPointer /
// CQuestInfoElement / CQuestInfoElementBar / CDrawQuestInfo models and the in-namespace CCountedPointer include are replaced by the
// shared engine/CThingPhysical.h and engine/NPlayerGui_CDrawQuestInfo.h (guarded opt-in FABLE_RETAIL_CDRAWQUESTINFO_ADDBARHEALTH: the
// AddBarHealth and thing-bar constructor declarations), so the counted-pointer instances are the PDB nested-class spellings AddBar
// 0x0064F7FC already emits. IS_THING_ALIVE stays the out-of-line template call (declaration below; the body is row 0x00655D04).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets). Spellings unified: 00654b36: ??$?0UCQuestInfoElementBar@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABU?$CCountedPointer@UCQuestInfoElementBar@NPlayerGui@@@1@@Z -> ??$?0UCQuestInfoElementBar@NPlayerGui@@@?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@NPlayerGui@@QAE@ABV?$CCountedPointer@UCQuestInfoElementBar@NPlayerGui@@@1@@Z; 0064a3ed: ?AddElement@CDrawQuestInfo@NPlayerGui@@QAEXU?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@2@@Z -> ?AddElement@CDrawQuestInfo@NPlayerGui@@QAEXV?$CCountedPointer@UCQuestInfoElement@NPlayerGui@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064F885, length 184 bytes (+ padding), `ret 10h`.
// Callees: the element's virtual slot 3 (+0xc, the element type; 1 = bar), IS_THING_ALIVE<CIntelligentPointer<const
// CThingPhysical>>(const&) @ 0x00655D04 (`__fastcall`), CBaseIntelligentPointer::GetPItem @ 0x00A01B50,
// CDrawQuestInfo::GetScriptSpriteBySymbol(const CCharString&) @ 0x0064A37B, operator new @ 0x00BFEA1A (0x58 bytes),
// CQuestInfoElementBar::CQuestInfoElementBar(const CThingPhysical*, const CRGBColour&, long, float) @ 0x0064A450,
// CCountedPointer<CQuestInfoElementBar>::CCountedPointer(T*) @ 0x0065707E, the converting copy
// CCountedPointer<CQuestInfoElement>(const CCountedPointer<CQuestInfoElementBar>&) @ 0x00654B36,
// CDrawQuestInfo::AddElement(CCountedPointer<CQuestInfoElement>) @ 0x0064A3ED, ~CCountedPointer<CQuestInfoElementBar>
// @ 0x00654B0A (the landed AddBar 0x0064F7FC model).
// Layout: CDrawQuestInfo elements are an STLport list at +0x58 (header node pointer; node next +0, data +8 = the counted
// element pointer). CQuestInfoElementBar (retail 0x58 bytes, packed): ThingValid +0x38, PThing (8-byte
// CIntelligentPointer) +0x39; CThing UID (64-bit) at +0x18.
// Shape: a frame-pointer size TU; the list walk re-reads the header for the end test, the match is a nested `if` chain
// with a 64-bit UID equality, returning the element ID straight from the loop; the creation is AddBar's.
#define FABLE_RETAIL_QUEST_INFO_ADD_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDRAWQUESTINFO_CTOR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDELEMENT
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDBARHEALTH
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLPUSHBACK
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/EGameAction.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_CDRAWQUESTINFO_ELEMENTS
#define FABLE_RETAIL_CDRAWQUESTINFO_COUNTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/CThingPhysical.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"

// Size TU from here on (the leaf); the STLport list-iterator copies above keep the /O2 speed bodies retail shares (0x0041C780..0x0041C7C0).
#pragma optimize("y", off)
#pragma optimize("s", on)

template<class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);   // 0x00655D04 (IS_THING_ALIVE<CIntelligentPointer<const CThingPhysical> >)

namespace NPlayerGui {
long CDrawQuestInfo::AddBarHealth(const CThingPhysical& thing, const CRGBColour& colour, const CCharString& symbol, float scale)
{
    typedef std::list<CCountedPointer<CQuestInfoElement> > ElementList;
    for (ElementList::iterator it = Elements.begin(); it != Elements.end(); ++it) {
        CQuestInfoElement* element = (*it).Get();
        if (element->GetType() == QUEST_INFO_ELEMENT_BAR) {
            CQuestInfoElementBar* bar = static_cast<CQuestInfoElementBar*>(element);
            if (IS_THING_ALIVE(bar->PThing) && bar->PThing.Get()->GetUniqueID() == thing.GetUniqueID())
                return element->ID;
        }
    }
    long graphic = GetScriptSpriteBySymbol(symbol);
    CCountedPointer<CQuestInfoElementBar> element(new CQuestInfoElementBar(thing, colour, graphic, scale));
    AddElement(element);
    return element->ID;
}
}
