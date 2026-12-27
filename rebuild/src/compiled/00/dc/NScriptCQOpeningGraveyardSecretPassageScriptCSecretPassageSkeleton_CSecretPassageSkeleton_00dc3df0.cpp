// NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton::CSecretPassageSkeleton(CQ_OpeningGraveyardSecretPassageScript& parent, CScriptDataBase* data, const CScriptThing& me) -- the secret-passage skeleton's entity script: entity-script base over the quest's interface and Me, the parent, the four skeleton_object strings, and the master data last
// Leaf: ??0CSecretPassageSkeleton@CQ_OpeningGraveyardSecretPassageScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DC3DF0, 79 bytes (+ int3 padding), `ret 0Ch`; its only caller is the
//   factory 0x00DC3D70 (`push 34h`, CSecretPassageSkeleton::Alloc), bound as "SecretPassageSkeleton" at 0x00DC28DC.
//   PDB ctor shape ??0CX@CQ_Y@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (the parent by reference).
// Callees: CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90, CCharString::CCharString() @ 0x0099E4B0 (x4).
// Layout = Ego_r.pdb CSecretPassageSkeleton (52 bytes, entity scripts keep their PDB offsets): CEntityScriptBase {vptr
//   0x012C3224, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18, returned[4] +0x1c, skeleton_object[4] +0x20,
//   collected_all +0x30 (the bools are left uninitialised). Vtable 0x012DA494.
// Shape: the landed entity-script constructors (CDarkwoodTrader 0x00E01670, CBriarRose 0x00D9E930): Game (the parent's
//   interface at +0x40) is a plain initialiser of the base stored before the base vtable, ParentClass an initialiser, the
//   CCharString array (constructor only, no destructor in the TU) an inline counted loop, PMasterData a body assignment
//   stored last.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CTORS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_OpeningGraveyardSecretPassageScript.h"

NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton::CSecretPassageSkeleton(CQ_OpeningGraveyardSecretPassageScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
