// CTCFineDialogue::CTCFineDialogue(CThing* thing) -- CTCBase(thing), own vtable, give the player the chance to pay, not waiting for confirmation, then join the global update list
// Leaf: ??0CTCFineDialogue@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E2730, length 40 bytes.
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800 (manifest "CEngineSubPrimitive2DClockSprite", propagated),
// CTCBase::AddToGlobalTCs() @ 0x00686ED0 (named by the landed CTCActionUseBuyHouse constructor 0x0072E690).
// Vtable 0x01270274 = CTCFineDialogue (rtti-vtables.tsv): the chunk label "CTCQuickAccessMenu::CTCQuickAccessMenu" is propagated.
// Layout = Ego_r.pdb CTCFineDialogue (0x1c): Fine +0x0c, Money +0x10, GivePlayerChanceToPayFine +0x14,
// WaitingForConfirmation +0x15, Village +0x18 (Fine, Money and Village are left uninitialised).
// Shape: speed TU; `mov ecx,esi` for the body call is hoisted above the vtable store, the two bool initialisers are byte
// immediates after it.
// TU: constructor and destructor stand in the file of the destructor 0x007E2760, as in the TU; that file is included with no code of its own.
#include "../src/compiled/00/7e/CTCFineDialogue_CTCFineDialogue_007e2760.cpp"
