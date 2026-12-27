// CAIStateGroup_MazeBase::CAIStateGroup_MazeBase() -- base CAIStateGroupBase(), own vtable, then the PTargetThing member (+0x14)
// Leaf: ??0CAIStateGroup_MazeBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00900720, 36 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128C1AC (RTTI .?AVCAIStateGroup_MazeBase@@, base CAIStateGroupBase : CBaseClass); member vtable 0x01238C6C = RTTI .?AV?$CIntelligentPointer@VCThing@@@@; Ego_r.pdb / FableWin.pdb
//   ??0CAIStateGroup_MazeBase@@QAE@XZ.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (??0CBaseIntelligentPointer@@QAE@XZ, Ego_r.pdb / FableWin.pdb).
// Class (account C, 2026-12-26): on engine/CAIStateGroup_MazeBase.h; both PDBs mark the constructor compiler-generated, its body stands in the class.
#pragma optimize("s",on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
class CThing;                                                            // PTargetThing's pointee (CIntelligentPointer<CThing>)
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_CTOR_INLINE
#include "engine/CAIStateGroup_MazeBase.h"

#pragma optimize("",on)
inline CAIStateGroup_MazeBase::CAIStateGroup_MazeBase() { }
#pragma optimize("s",on)

namespace {
// Fidelity: scaffolding, not retail; unused: a class over the abstract base, so that the compiler writes the constructor of the base out of line
class __declspec(novtable) CAIStateGroup_MazeBaseScaffold : public CAIStateGroup_MazeBase { public: CAIStateGroup_MazeBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroup_MazeBaseScaffold::CAIStateGroup_MazeBaseScaffold() { }
#pragma inline_depth()
}
