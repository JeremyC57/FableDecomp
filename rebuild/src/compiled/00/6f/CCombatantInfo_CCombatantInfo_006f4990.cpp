// CCombatantInfo::CCombatantInfo(const CCombatantInfo& other) -- memberwise copy: parent pointer, the attacking info (scalars, dolly vector, sequence vector) and the defending info
// Leaf: ??0CCombatantInfo@@QAE@ABU0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F4990, 97 bytes (112 with padding).
// Callees: vector<CCountedPointer<CCombatSequenceBase>> copy constructor 0x006F19F0 (manifest label
//          CCombatantInfo::InitActiveScripts is propagated), CDefendingCombatantInfo copy constructor 0x006F46D0.
//
// Shape: PDB layout (struct_layouts_egor.tsv) with retail's 12-byte std::vector (the PDB's 16-byte
// vector puts DefenderInfo at +0x38; retail copies it from +0x34, GOTCHAS wave 23). CCombatantInfo =
// { Parent +0, CAttackingCombatantInfo AttackerInfo +4, CDefendingCombatantInfo DefenderInfo +0x34 }.
// The attacking info has an implicit (inlined) copy constructor: its dwords and the two bool bytes
// move through eax/ecx/edx in member order, the C2DVector is a plain two-float POD (integer moves),
// and only its CombatSequences vector calls an out-of-line copy constructor. The defending info's copy
// constructor is out of line.
// The class comes from its shared header; the constructor is the compiler-generated one (Ego_r.pdb and FableWin.pdb flag it so).
// It is written out because the implicit form would also bring a copy of ~CDefendingCombatantInfo that differs from its home 0x006F48A0; the bytes are the same.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CCOMBATANTINFO_COPIES_OUTOFLINE
#include "engine/CCombatantInfo.h"

inline CCombatantInfo::CCombatantInfo(const CCombatantInfo& other)
    : Parent(other.Parent), AttackerInfo(other.AttackerInfo), DefenderInfo(other.DefenderInfo)
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the constructor above as the pick-any copy its callers have. Internal to this TU; never called.
void* ReferenceCopyConstructor(const CCombatantInfo& other)
{
#pragma inline_depth(0)
    void* copy = new CCombatantInfo(other);
#pragma inline_depth()
    return copy;
}
}
