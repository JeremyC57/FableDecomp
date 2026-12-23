// CDefendingCombatantInfo::~CDefendingCombatantInfo() -- compiler-generated: release the attack-pattern def, the last-attacker pointer, the combat wheel's rings, then the attackers map
// Leaf: ??1CDefendingCombatantInfo@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F48A0, length 132 bytes, plain `ret`. 11 callers, all in the combat manager:
// CCombatManager::RegisterAttackedCombatant 0x006ED270 (x3) and RegisterAttackingCombatant 0x006EDA80 (x3) on stack
// CCombatantInfo temporaries, CCombatantMap::erase 0x006F4E40, and the CCombatantInfo destroyers 0x006F4A60.. (each calls it
// on `this + 0x34`, then destroys AttackerInfo.CombatSequences at +0x28 inline). The CCombatantInfo constructor 0x006F4A00
// builds the same member set inline at +0x34 (map head of 0x20-byte nodes, wheel vector zeroed, the CIntelligentPointer<CThing>
// with vtable 0x01238C6C, a null def). The manifest label (_Dest_val<allocator<pair<EAnimComponent,CIVCountedPointer
// <CAnimComponentBase>>>>) is propagated and wrong.
// Layout (Ego_r.pdb CDefendingCombatantInfo, 68 bytes; retail drops 4 per container): Attackers (map<unsigned __int64,
// CThingCreatureBase*>) +0x00, CombatWheel (CCombatWheel { vector<CCombatRing> CombatRings }) +0x0c, LastVictimWheelUpdatePos
// +0x18, LastWheelUpdateWorldFrame +0x24, PLastAttacker +0x28, PAttackPattern +0x30, AttackPatternIndex +0x34,
// FrameForNextInstruction +0x38.
// Callees: CDefPointeeBase slot 1 (DeleteThis) through the def, CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10,
// the ring destroy loop 0x006F44E0 (`__fastcall` first/last + the iterator tag by reference), free @ 0x00BFEA14, the map's
// _M_erase 0x006EFC70 (thiscall on the tree, root on the stack; manifest "FreeTree_CTreeOwner").
// Shape: members in reverse order; the ring vector is the landed 0x006FD040 form (tag temporary in the high byte of the
// reserved `push ecx` slot), the map is the landed CRetailTree clear-then-free form.
// Implicit form: both PDBs flag ~CDefendingCombatantInfo as compiler-generated; the class has no vftable.
// Model (2026-12-23): the local container and class stand-ins replaced by stlport/fable_containers.h and engine/CDefendingCombatantInfo.h.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CDefendingCombatantInfo.h"
namespace {
// Fidelity: scaffolding, not retail. It makes the compiler emit the implicit destructor as a COMDAT. Internal to this TU
// (hashed name), never called.
void DestroyDefendingCombatantInfo(CDefendingCombatantInfo* info)
{
    info->CDefendingCombatantInfo::~CDefendingCombatantInfo();
}
}
