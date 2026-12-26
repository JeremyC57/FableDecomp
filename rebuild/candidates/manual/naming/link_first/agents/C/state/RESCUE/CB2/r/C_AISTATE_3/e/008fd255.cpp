// CAIStateGroupBase::CAIStateGroupBase() -- CBaseClass(), own vtable, then the Name string built out of line
// Leaf: ??0CAIStateGroupBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FD255, 26 bytes, thiscall, `ret`.
// Identity: stores vtable 0x01288C60 (RTTI .?AVCAIStateGroupBase@@ : CBaseClass, 14 slots); Ego_r.pdb / FableWin.pdb ??0CAIStateGroupBase@@QAE@XZ;
//   the base ctor of every CAIStateGroup_* ctor (chunk 703 NAME_FIXES).
// Callees: CBaseClass::CBaseClass 0x0099A2D0 (engine/CBaseClass.h), CCharString::CCharString 0x0099E4B0 (??0CCharString@@QAE@XZ).
// Layout: engine/CAIStateGroupBase.h's retail branch (Ego_r.pdb members: PBrain +0x04, ScriptAIPriority +0x08, Name +0x0C,
//   Terminated / Priority / Enabled +0x10..+0x12; 0x14 bytes).
// Shape: implicit default constructor (compiler-generated in both PDBs): CBaseClass(), the vtable store, then Name's default ctor; the other members stay uninitialised.
// Unit (account C, 2026-12-26): the object also holds the deleting destructor 0x008FD29B (slot 0 of the class table) and the implicit destructor 0x008FD288,
//   which stand behind this function in Fable.exe; their rows are thin rows of this file. Size-mode code, as all of this run of Fable.exe.
#pragma optimize("s", on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS          // the whole class table
#define FABLE_RETAIL_CAISTATEGROUPBASE_IMPLICIT_CTOR
#include "engine/CAIStateGroupBase.h"                  // CAIStateGroupBase : CBaseClass (0x14), ctor 0x008FD255

namespace {
// Fidelity: scaffolding, not retail; unused: a class over the abstract base, so that the compiler writes the constructor and the destructor of the base out of line
class __declspec(novtable) CAIStateGroupBaseScaffold : public CAIStateGroupBase { public: CAIStateGroupBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroupBaseScaffold::CAIStateGroupBaseScaffold() { }
void DestroyOne(CAIStateGroupBaseScaffold* p)   // Fidelity: scaffolding, not retail; unused: a call of the destructor, so that the compiler writes it out of line
{ p->CAIStateGroupBaseScaffold::~CAIStateGroupBaseScaffold(); }
#pragma inline_depth()
}
