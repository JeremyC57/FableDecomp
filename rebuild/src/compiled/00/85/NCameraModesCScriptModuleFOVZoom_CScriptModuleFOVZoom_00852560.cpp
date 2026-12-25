// NCameraModes::CScriptModuleFOVZoom::CScriptModuleFOVZoom(const C3DVector& lookAt, const C3DVector& from, const C3DVector& to, float fovFraction, long frames, bool shortenOnOcclusion) -- constructor: store the look-at, start and options, default 0 frames to 15, compute the per-frame increment and the end frame
// Leaf: ??0CScriptModuleFOVZoom@NCameraModes@@QAE@ABVC3DVector@@00MJ_N@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00852560, length 144 bytes (130 + int3 padding).
// Callees: NCameraModes::CScriptModuleBase::CScriptModuleBase() @ 0x005ED070,
// CScriptModuleFOVZoom::CalculateIncrementVector @ 0x008520F0, GFGetCurrentFrame @ 0x0049D870.
// Vtable: 0x01275A1C (NCameraModes::CScriptModuleFOVZoom, rtti-vtables.tsv).
// Shape: C3DVector carries an inline user copy constructor (the implicit copy goes through a
// `lea` destination register); initialiser list in declaration order (LookAtPos, FOVFraction, StartPos, ShortenOnOcclusion,
// ResetCamera = true); the body sets WorldFrames = frames ? frames : 15, passes the `from` PARAMETER
// (not the member) to CalculateIncrementVector, and adds the raw `frames` to the current frame.
// Layout: PDB NCameraModes::CScriptModuleFOVZoom (see 0x008520F0). Parameter names: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CSCRIPTMODULE_CONSTRUCTORS
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/NCameraModes_CScriptModuleFOVZoom.h"

NCameraModes::CScriptModuleFOVZoom::CScriptModuleFOVZoom(const C3DVector& look_at_pos, const C3DVector& start_pos, const C3DVector& end_pos,
                                                         float fraction_of_fov_to_reach, long world_frames, bool shortenonocclusion)
    : LookAtPos(look_at_pos), FOVFraction(fraction_of_fov_to_reach), StartPos(start_pos), ShortenOnOcclusion(shortenonocclusion),
      ResetCamera(true)
{
    WorldFrames = world_frames ? world_frames : 15;
    CalculateIncrementVector(start_pos, end_pos, WorldFrames);
    EndFrame = CWorld::GetFrame() + world_frames;
}

namespace {
// Scaffolding, not retail: with this explicit call the compiler emits ~CScriptModuleFOVZoom and expands it in the deleting destructor, as Fable.exe has both.
// Internal to this file; never called.
void ReferenceDestructor(NCameraModes::CScriptModuleFOVZoom& a) { a.NCameraModes::CScriptModuleFOVZoom::~CScriptModuleFOVZoom(); }   // Fidelity: scaffolding, not retail; unused: with it the compiler expands the implicit destructor in the deleting destructor, as Fable.exe has it
}
