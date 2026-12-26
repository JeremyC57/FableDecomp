// CAIStateGroup_JackOfBladesBase::CAIStateGroup_JackOfBladesBase() -- the base class, the class table, three tracked pointers and two empty vectors
// Leaf: ??0CAIStateGroup_JackOfBladesBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00902FE8, 87 bytes, thiscall, `ret`; size-mode code (the class table of CIntelligentPointer<CThing> is kept in ebx).
// Identity: stores the class table 0x0128D384 (RTTI .?AVCAIStateGroup_JackOfBladesBase@@, 15 slots); Ego_r.pdb and FableWin.pdb.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 three times: PSwordEmitter +0x14, PArenaCentre +0x1C
//   (class table 0x01238C6C), PTargetThing +0x24 (0x0123E7D8). PillarMarkers +0x34 and Pillars +0x40 are 12-byte vectors (Ego_r.pdb has 16); EnemyKnockDownFrame and SpeechCounter stay unset.
// Class (account C, 2026-12-26): on engine/CAIStateGroup_JackOfBladesBase.h; both PDBs mark the constructor compiler-generated, its body stands in the class.
// The deleting destructor of CIntelligentPointer<CThingCreatureBase> is size-mode code in Fable.exe (0x004D6915), the one of CIntelligentPointer<CThing> speed-mode code (0x004A9710).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE
#define FABLE_RETAIL_JACK_SETUPARENA_PASS23
#define FABLE_RETAIL_CAISTATEGROUP_JACKOFBLADESBASE_CTOR_INLINE
#include "rebuild_abi.h"
#include "engine/C3DVector.h"      // the class header names C3DVector before it declares it
#pragma optimize("s", on)
#include "engine/CAIStateGroup_JackOfBladesBase.h"

namespace {
// Fidelity: scaffolding, not retail; unused: a class over the abstract base, so that the compiler writes the constructor of the base out of line
class __declspec(novtable) CAIStateGroup_JackOfBladesBaseScaffold : public CAIStateGroup_JackOfBladesBase { public: CAIStateGroup_JackOfBladesBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroup_JackOfBladesBaseScaffold::CAIStateGroup_JackOfBladesBaseScaffold() { }
#pragma inline_depth()
}
#pragma optimize("", on)
