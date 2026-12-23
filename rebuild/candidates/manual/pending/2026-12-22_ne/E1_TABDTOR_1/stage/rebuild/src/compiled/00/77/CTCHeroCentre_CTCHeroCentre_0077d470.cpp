// CTCHeroCentre::CTCHeroCentre(CThing&) -- CTCBase(thing), the hero-centre vtable, a null def pointer, GUI mode / quest-card frame zeroed, two empty vectors (QuestCards, QuestCardPositions) and the tutorial-wait flag cleared
// Leaf: ??0CTCHeroCentre@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCHeroCentre@@QAE@AAVCThing@@@Z).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077D470, length 57 bytes (+ int3 padding). Vtable 0x0126AF94 = CTCHeroCentre.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800.
// Shape: one `xor eax,eax` after the base call, the vtable store, then ten dword stores +0xc..+0x2c and the byte +0x30 in
// declaration order. The def pointer must be a CDefPointer MEMBER OBJECT with an inline null constructor (like the two
// vectors): written as a plain `CDefPointeeBase*` with a `PDef_Object(0)` initialiser it is scheduled differently and the
// body grades DIFFER(57v57) (the first agent's attempts: plain pointer, plain pointer + body stores, vectors as plain records).
// Class: the shared header's polymorphic class (FABLE_RETAIL_CTCHEROCENTRE_UNIT), so the unit's class table and its implicit destructor call what retail calls.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROCENTRE_CLASS
#define FABLE_RETAIL_CTCHEROCENTRE_UNIT
#include "engine/CTCHeroCentre.h"

CTCHeroCentre::CTCHeroCentre(CThing& thing)
    : CTCBase(thing), CurrentGUIMode(GUI_MODE_NONE), FrameQuestCardListFrom(0), WaitingForTutorialToFinish(false)
{
}
