// CAIBrain::~CAIBrain() -- AI brain dtor: run OnKill unless it already ran, delete every state group (popping them off the back of the state-group vector map), then the member dtors in reverse order (update zones, brain def, the output's look-at thing and action, the state-group storage) and the tail jump to ~CSuspendableProcessMicrothread
// Leaf: ??1CAIBrain@@UAE@XZ
// Plan phase 5 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088BBE0, 199 bytes, tail jump to the base destructor.
// Identity: the one vptr store 0x012780C4 carries RTTI `.?AVCAIBrain@@` (rtti_bases: CSuspendableProcessMicrothread at +0);
//   both PDBs have `??1CAIBrain@@UAE@XZ`. The catalog label is right.
// Callees: CAIBrain::OnKill 0x0088B6F0 (landed under that name; both PDBs `?OnKill@CAIBrain@@QAEXXZ`, the OnKillCalled guard
//   here; reloc_bindings also carries an invented `?OnLevelUnload@CAIBrain@@QAEXXZ` for it), each state group's scalar
//   deleting dtor (slot 0, `push 1`), free 0x00BFEA14 (STLport deallocate), CBaseIntelligentPointer::~CBaseIntelligentPointer
//   0x00A01C10 (Output.LookAtThing: CIntelligentPointer<T> has no dtor of its own), operator delete 0x00BFE9BC (the action's
//   count block), CSuspendableProcessMicrothread::~CSuspendableProcessMicrothread 0x00A44620 (both PDBs: protected
//   `??1CSuspendableProcessMicrothread@@MAE@XZ`; reloc_bindings carries UAE). The brain def's last release is its slot 1.
// Layout: Ego_r.pdb CAIBrain with the retail 0x10-byte CVectorMap and 12-byte vector (as engine/CAIBrain.h's retail column
//   and the landed OnKill 0x0088B6F0): StateGroupList +0x28 (8-byte {key, group} pairs), Output +0x44 (CBrainOutput 0x48:
//   PAction +0x20, LookAtThing +0x40), PBrainDef +0x90, UpdateZones +0x94, OnKillCalled +0xa4. The engine header flattens
//   the vptr and the base into data members, so a local polymorphic model is used (NOTES.md Header debt).
// Shape: `while (!StateGroupList.empty()) { delete StateGroupList.back().second; StateGroupList.pop_back(); }`; the def
//   pointer release reads the pointer once (`dec [ecx+4] ; jne`), the counted pointer re-reads Info after each step.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_CAIBRAIN_STATEGROUPINFO
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAIBRAIN_CTOR_PASS23
#define FABLE_RETAIL_CAIBRAIN_LIFETIME
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "fable_string.h"
#include "engine/campfire_types.h"
#include "engine/CBrainUpdateZone.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroupBase.h"

CAIBrain::~CAIBrain()
{
    if (!OnKillCalled)
        OnKill();
    while (!StateGroupList.empty()) {
        delete StateGroupList.back().second;
        StateGroupList.pop_back();
    }
}
