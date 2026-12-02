// CParticleAttacherDef::CParticleAttacherDef() -- the default constructor of the header class: the out-of-line CSubDefClassBase() 0x0044C0C0, this class's
//   vftable 0x01242364, then the members default-constructed: ParticlesToAttach (+0x28, the STLport vector's three zero stores)
// Leaf: ??0CParticleAttacherDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E0B9C, thiscall. Identity: stores vtable 0x01242364, RTTI .?AVCParticleAttacherDef@@ : CSubDefClassBase;
//   Ego_r.pdb / FableWin.pdb ??0CParticleAttacherDef@@QAE@XZ.
// Port (wfh5 F-WH4-DEFS-5; unit with the scalar deleting destructor 0x004E2B10): the implicit constructor VC7.1 emits for the shared
//   header class (engine/CParticleAttacherDef.h under FABLE_RETAIL_CPARTICLEATTACHERDEF_VIRTUAL_DECLS). This TU also emits the class's vftable and
//   ??_GCParticleAttacherDef@@UAEPAXI@Z, which is the row 0x004E2B10 (an include of this file, the Option S thin-row pattern of 0x0044F65A).
#define FABLE_RETAIL_CPARTICLEATTACHERDEF_VIRTUAL_DECLS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CParticleAttacherDef.h"
#pragma optimize("s",on)
// (the pragma follows the includes, F519-3: the header inline copies this TU emits keep the default optimisation)
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit default constructor (this row's leaf), the class's vftable and its
// scalar deleting destructor (the leaf of 0x004E2B10).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCParticleAttacherDef()
{
    delete new CParticleAttacherDef;   // implicit default constructor (RN-WN3A-3)
}
}
