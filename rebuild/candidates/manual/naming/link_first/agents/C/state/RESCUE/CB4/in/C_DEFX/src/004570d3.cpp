// Retry 10: RELOCATION_MATCH -- the vector modelled as STLport _Vector_base (plain _M_start/_M_finish, _M_end_of_storage an _STLP_alloc_proxy with its own ctor); three plain pointers schedule the member-ctor `lea` two stores too early.
// CSpecialAbilitiesBattleChargeDef::CSpecialAbilitiesBattleChargeDef() -- base CParentDefClassBase() (0x00430370), this class's vtable, then the four retail vectors DashDistance / RadiusOfEffect / BattleChargeDamage (+0x40, +0x4c, +0x58) and NumPeopleHit (+0x90) built empty
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004570D3, length 61 bytes.
// Callees: 0x00430370 (the shared def root constructor). Vtable 0x012340C4 = CSpecialAbilitiesBattleChargeDef
// (rtti-vtables.tsv; slot 20 GetSizeofClass is 0x00457110, right behind this body).
// Layout from the PDB (Ego_r: RunSpeed +0x40, three vector<float> +0x44/+0x54/+0x64, eleven floats, the
// vector<long> NumPeopleHit +0xa0, two floats; 184 bytes) shifted to the retail build: the def root ends at
// +0x3c and retail vectors are 12 bytes (first/last/end), so RunSpeed +0x3c, the vectors +0x40/+0x4c/+0x58,
// the floats +0x64..+0x8c, NumPeopleHit +0x90, the two dragon floats +0x9c/+0xa0 (0xa4 bytes).
// Shape: the vtable store precedes the zero stores (the vectors are member objects with inline
// constructors); the size-optimised def module (`#pragma optimize("s", on)`) forms the address of the
// far vector once (`lea eax,[esi+90h]`, three short-displacement stores) while the near ones keep their
// disp8 stores; eax is busy with that address, so the zero register is ecx.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CSpecialAbilitiesBattleChargeDef.h"
#pragma optimize("s", on)

CSpecialAbilitiesBattleChargeDef::CSpecialAbilitiesBattleChargeDef()
{
}
