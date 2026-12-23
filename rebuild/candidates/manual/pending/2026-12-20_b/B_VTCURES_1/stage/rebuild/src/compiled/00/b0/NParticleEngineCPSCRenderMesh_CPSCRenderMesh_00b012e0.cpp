// NParticleEngine::CPSCRenderMesh::CPSCRenderMesh() -- default mesh renderer component: no mesh/trail bank, six white colours, the database defaults packed into the bit-field parameters (render size 1 x 1 x 1, flicker speed 15, trail width 0.5, ...), two empty primitive handles, and the emitter manager's default blend mode / blend op for the mesh and the trail
// Leaf: ??0CPSCRenderMesh@NParticleEngine@@QAE@XZ
// Flags: /O2 /Oy /W3
// Retail-asm: 0x00B01378 `fld dword ptr [esp+0Ch]` + 0x00B0137C `fistp dword ptr [esp+10h]` (and 15 more sites) -- the engine's
//   inline-assembly GFFloatToLongNear inside the shared engine/GFPackFloat.h quantiser (round to two decimals, then pack); this row
//   carries no asm of its own. VC7.1 `(long)x` calls __ftol2.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B012E0, 1296 bytes, plain `ret` (no catalog length: extent from the retail bytes, BOUNDS_FIX.tsv).
// Name: Ego_r.pdb + FableWin.pdb ??0CPSCRenderMesh@NParticleEngine@@QAE@XZ + the manifest row; vtable 0x0129F96C.
// Callees: CPSCBase::CPSCBase() 0x00AF2620 (FableWin.pdb ??0CPSCBase@NParticleEngine@@QAE@XZ), CBaseClass() 0x0099A2D0 (the two
//   CEnginePrimitiveHandle members, vtable 0x0122F598), NParticleEngine::GetParticleEmitterManager() 0x00AEAAF0 (Ego_r.pdb
//   ?GetParticleEmitterManager@NParticleEngine@@YIAAVCParticleEmitterManager@1@XZ; retail `mov eax,[0x013D2E1C]`, between
//   GetParticleEmitterDatabase 0x00AEAAE0 and GetPSCManager 0x00AEAB00 as in the Ego_r TU order; manifest "GFGetPreMainMemoryUsed"
//   is propagated) -- called four times for its inline const GetDefaultBlendMode / GetDefaultBlendOp
//   (FableWin.pdb, return type `const long`), whose results fold to constants.
// Layout: the shared engine/CPSCRenderMesh.h (Ego_r.pdb members, every override of the vftable, which this unit emits); RenderSizeParam (+0x48) is not initialised.
//   Header opt-in FABLE_RETAIL_CPSCBASE_CTOR (hand3c overlay) declares the out-of-line CPSCBase() 0x00AF2620.
// Shape: every member, the bit fields included, is in the mem-initialiser list (the handles are built after the packed fields);
//   the blend defaults are assigned in the body. Each packed float is the engine's GFPackFloat(value, bits, min, max, 2)
//   (FableWin.pdb ?GFPackFloat@@YIKMKMMK@Z: the /Od ctor 0x02F2E920 calls it with ecx = bits, edx = 2 decimals, in member order;
//   shared engine/GFPackFloat.h, inlined here). The header's FABLE_RETAIL_GFROUNDFLOATNEAR_GROUP_PRODUCT body (as the landed
//   CPSCRenderMesh rows 0x00B01900 / 0x00B03CA0) gives retail's register choice at the SizeFadeMinimum store 0x00B016FD; the
//   default body swaps ecx / edx there (same instructions).
// Constants: 10.0f 0x01237F0C, 1.0f 0x0122DED8, 0.0f 0x0122DEDC, -1.0f 0x0122DEE0, 0.1f 0x0122EE58, 0.5f 0x0122F59C, 255.0f 0x01230014,
//   15.0f 0x0124E640, 0.05f 0x0125A15C, 127.0f 0x0125A160, 1/30 0x012856DC, 2047.0f 0x01288BE4, 1023.0f 0x0129EF90, 4095.0f 0x0129F668,
//   16383.0f 0x0129F66C, 1/99.9 0x0129F670 (read from the binary).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPSCBASE_CTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_BULLETTIME_PASS23
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_DEFAULTBLEND
#define FABLE_RETAIL_GFROUNDFLOATNEAR_GROUP_PRODUCT
#include "engine/CPSCRenderMesh.h"
#include "engine/CParticleEmitterManager.h"
#include "engine/GFPackFloat.h"

namespace NParticleEngine {

CPSCRenderMesh::CPSCRenderMesh()
    : BankIndex(0), TrailBankIndex(0),
      TrailStartColour(255, 255, 255, 255), TrailMidColour(255, 255, 255, 255), TrailEndColour(255, 255, 255, 255),
      StartColour(255, 255, 255, 255), MidColour(255, 255, 255, 255), EndColour(255, 255, 255, 255),
      FadeInEndInteger(0), FadeOutBeginInteger(1000),
      TrailLengthInteger(1000), FlickerMinAlphaInteger(0), FlickerMinSizeInteger(0),
      StartRenderSizeX(GFPackFloat(1.0f, 11, 0.0f, 20.0f, 2)), StartRenderSizeY(GFPackFloat(1.0f, 11, 0.0f, 20.0f, 2)),
      StartRenderSizeZ(GFPackFloat(1.0f, 11, 0.0f, 20.0f, 2)), CentredOnPos(0), AlphaFadeEnable(0),
      EndRenderSizeX(GFPackFloat(1.0f, 11, 0.0f, 20.0f, 2)),
      EndRenderSizeY(GFPackFloat(1.0f, 11, 0.0f, 20.0f, 2)), EndRenderSizeZ(GFPackFloat(1.0f, 11, 0.0f, 20.0f, 2)),
      SizeFadeEnable(0), FlickerEnable(0), TrailUseStartColour(1), TrailUseMidColour(0), TrailUseEndColour(0), UseRenderSizeParam(0),
      FlickerBias(GFPackFloat(0.0f, 8, -1.0f, 1.0f, 2)), FlickerSpeed(GFPackFloat(15.0f, 12, 0.0f, 30.0f, 2)),
      AlphaFadeMinimum(GFPackFloat(0.0f, 7, 0.0f, 1.0f, 2)), UseStartColour(1),
      SizeFadeMinimum(GFPackFloat(0.0f, 7, 0.0f, 1.0f, 2)), UseMidColour(0), TrailWidth(GFPackFloat(0.5f, 10, 0.0f, 10.0f, 2)), UseEndColour(0),
      ChildPrimIndex(-1), ChildTrailPrimIndex(-1)
{
    BlendMode = GetParticleEmitterManager().GetDefaultBlendMode();
    BlendOp = GetParticleEmitterManager().GetDefaultBlendOp();
    TrailBlendMode = GetParticleEmitterManager().GetDefaultBlendMode();
    TrailBlendOp = GetParticleEmitterManager().GetDefaultBlendOp();
}

} // namespace NParticleEngine
