// CDefPointer::Release() -- drop the def handle's counted reference (the pointee deletes itself on the last one) and empty it
// Leaf: ?Release@?$CDefPointer@$$CBVCQuestCardDef@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B6B30, 27 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CDefPointer<const CQuestCardDef>::Release() that the quest_manager TU emits (retail links without /OPT:REF).
// Identity (one PDB, owner rule 2026-11-30; P4B_R13A): T from FableWin.pdb's debug\quest_manager.obj module stream, whose only CDefPointer /
// CIVCountedPointer copies are ?Release@ and ??1 of CDefPointer<const CQuestCardDef> (the retail TU holds exactly two such copies; NF426
// FAMILY_TABLE: single T, count-equal). Ego_r.pdb has no object instantiating it (NF426 held it for that second source).
// Member: the lower of the two retail copies (0x004B6B30) is Release, the higher (0x004B7D40) the destructor: VC7.1 /O1 and /O2 emit an inline's out-of-line Release copy before the ~CDefPointer copy
// that inlines it, /Od the other way round (NF426 toy TUs; /Od reproduces FableWin.pdb's dtor-first module order).
// Was the shared stand-in ?Reset@AutoTinyCountedHandle@@QAEXXZ (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#pragma optimize("t", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"

class CQuestCardDef;

template void CDefPointer<const CQuestCardDef>::Release();
