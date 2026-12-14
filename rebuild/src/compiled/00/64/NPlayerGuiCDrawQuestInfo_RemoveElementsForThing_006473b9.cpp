// Naming (NF489 sr489): self ?RemoveElementsForThing@CDrawQuestInfo@NPlayerGui@@QAEXPBVCThing@@@Z -> ?RemoveElementsForThing@CDrawQuestInfo@NPlayerGui@@QAEXABVCThing@@@Z (ptr2ref p0; SELF_EDIT_CLASSES signature_unique: the one PDB overload)
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawQuestInfo::RemoveElementsForThing(const CThing*) -- remove the first bar element (type 1) that tracks the given thing
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x006473B9, length 74 bytes.
//   Callees: CQuestInfoElement::GetType (slot 3, virtual), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (on the bar's PThing at +0x39), CDrawQuestInfo::RemoveElement(long) @ 0x00647357 (the element's ID).
//   Layout: PDB CDrawQuestInfo (116 bytes): GuiMode +0x2c, FadeInTimer +0x30, MiniModeTimer +0x34, MiniMode +0x38, FramesUntilMiniMode +0x3c,
//   MiniGameElementIndex +0x40, OracleSymbols +0x44, OraclePrimitiveHandles +0x50, Name +0x60, Text +0x64, Elements +0x68 -- retail 4 lower up to
//   the oracle list and 0x10 lower for Elements (+0x58): the CDrawBase vector, the list and the vector are 12/4/12 bytes in the shipped build.
//   The element list holds CCountedPointer<CQuestInfoElement> values (object at node +8, block at +0xc); the elements are polymorphic with
//   GetType() in slot 3. Derived layouts (PDB, retail 4 lower after the base's handle vector): Bar Colour/FadeColour +0x28/+0x2c, ThingValid +0x38,
//   PThing +0x39; Counter Value/MaxValue +0x24/+0x28; CounterList Value/MaxValue +0x20/+0x24; Tick Ticked +0x24; MiniGameBar Type +0x1c, Colour +0x24, Updatable +0x2c.
//   Shape: the node is compared with the head register on entry and re-read from the member after the calls; the three tests are nested in source order (type, ThingValid, the item compare); the found path pushes the ID straight from the element and falls into the epilogue.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006473b9 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?RemoveElementsForThing@CDrawQuestInfo@NPlayerGui@@QAEXABVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_QUEST_REMOVE_THING_PASS33
#include "engine/CThingPhysical.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"

#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace NPlayerGui {
void CDrawQuestInfo::RemoveElementsForThing(const CThing& thing)
{
    typedef std::list<CCountedPointer<CQuestInfoElement> > ElementList;
    for (ElementList::iterator it=Elements.begin(); it!=Elements.end(); ++it) {
        CQuestInfoElement* element = (*it).Get();
        if (element->GetType() == QUEST_INFO_ELEMENT_BAR) {
            CQuestInfoElementBar* bar = static_cast<CQuestInfoElementBar*>(element);
            if (bar->ThingValid && bar->PThing.Get() == &thing) {
                RemoveElement(element->ID);
                return;
            }
        }
    }
}
}
