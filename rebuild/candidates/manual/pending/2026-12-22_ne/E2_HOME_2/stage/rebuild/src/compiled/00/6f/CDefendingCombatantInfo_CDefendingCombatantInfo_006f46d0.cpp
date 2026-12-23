// CDefendingCombatantInfo::CDefendingCombatantInfo(const CDefendingCombatantInfo& other) -- copy constructor: attacker map and combat-wheel ring vector copied out of line, the scalars word by word, the last-attacker intelligent pointer re-pointed, the attack-pattern def pointer shared with an add-ref
// Leaf: ??0CDefendingCombatantInfo@@QAE@ABV0@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F46D0, length 116 bytes (`ret 4`).
// Callees: map<unsigned __int64, CThingCreatureBase*> copy constructor @ 0x006F33A0, vector<CCombatRing> copy constructor
// @ 0x006F43C0 (CombatWheel's only member), CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10,
// ::GetPItem @ 0x00A01B50, ::SetPItem @ 0x00A01B90 (CIntelligentPointer<CThing> vtable 0x01238C6C).
// Layout (Ego_r.pdb with retail 12-byte STLport containers): Attackers +0x00, CombatWheel +0x0c, LastVictimWheelUpdatePos
// +0x18, LastWheelUpdateWorldFrame +0x24, PLastAttacker +0x28, PAttackPattern +0x30, AttackPatternIndex +0x34,
// FrameForNextInstruction +0x38.
// Shape: a memberwise copy constructor in declaration order; the inline CDefPointer copy constructor loads, tests and
// stores the object word before `inc dword ptr [eax+4]`; C3DVector's memberwise user copy constructor moves its three
// words straight through ecx/edx/eax (an implicit struct copy goes through `lea` re-based pointers).
// The class comes from its shared header; the constructor is the compiler-generated one (Ego_r.pdb and FableWin.pdb flag it so).
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#include "engine/CDefendingCombatantInfo.h"

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the constructor above as the pick-any copy its callers have. Internal to this TU; never called.
void* ReferenceCopyConstructor(const CDefendingCombatantInfo& other)
{
#pragma inline_depth(0)
    void* copy = new CDefendingCombatantInfo(other);
#pragma inline_depth()
    return copy;
}
}
