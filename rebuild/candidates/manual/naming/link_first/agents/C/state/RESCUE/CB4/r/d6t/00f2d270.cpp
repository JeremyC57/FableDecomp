// CFeatDef::CFeatDef(const CFeatDef&) -- copy constructor: base CDefClassBase copy, own vtable 0x012FB778, then the fifteen feat fields in declaration order
// Leaf: ??0CFeatDef
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F2D270, length 117 bytes (+ int3 padding).
// Callees: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C (as in the landed CBlurredAttitudesDef copy 0x0067C6D0).
// Twin of CFeatDef::operator= 0x00F2D200 (same member copy run).
// Layout: PDB CFeatDef (sizeof 0x64): 0x28-byte CDefClassBase, then FeatName +0x28, Verb +0x2c, TimeLimit +0x30,
// TargetNumber +0x34, GoldReward +0x38, XPReward +0x3c, ItemReward +0x40, NoBlocking +0x44, KN_AttackType +0x48,
// KN_Perfect +0x4c, KN_CreatureType +0x50, GF_FromRegion +0x54, GF_ToRegion +0x58, GF_NoTeleporting +0x5c, CO_ItemName +0x60.
// Shape: memberwise initialiser list (the vtable store follows the base call), every member, each word through eax/ecx/edx in rotation, the bools through cl/al.
// No engine header exists for CFeatDef: modelled locally from struct_layouts_egor.tsv.

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CFeatDef.h"

