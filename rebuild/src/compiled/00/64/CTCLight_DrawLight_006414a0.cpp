// CTCLight::DrawLight(long, const C3DVector&, NGraphicAppearance::CTCGraphicAppearance&, const NGraphicAppearance::CGraphicAppearanceDrawInfo&) -- draw one point light: grow the light-primitive list on demand, take the light's colour (override info or def), blend the old and new flicker factors by the draw interpolation, attenuate by the def's daylight curve (four fade times, midnight wrap) or by the sunlight attenuator (the thing's facing against the flattened sun direction, clamped, with the environment's diffuse colour), invert if asked, then send the scaled CEnginePrimitiveLight with the def's lighting-channel mask and count the light
// Leaf: ?DrawLight@CTCLight@@IAEXJABVC3DVector@@AAVCTCGraphicAppearance@NGraphicAppearance@@ABVCGraphicAppearanceDrawInfo@4@@Z
// Retail: Fable.exe (TLC, VC7.1 RTM) @ 0x006414A0, 1596 bytes incl. the 4-entry EffectChannel jump table 0x00641ACC..0x00641ADB (code ends
//   `ret 10h` at 0x00641AC8 + one nop; DrawFlare 0x00641AE0 follows after int3 padding). Ego_r.pdb / FableWin.pdb
//   ?DrawLight@CTCLight@@IAEXJABVC3DVector@@AAVCTCGraphicAppearance@NGraphicAppearance@@ABVCGraphicAppearanceDrawInfo@4@@Z (protected);
//   called from OnAppearanceDraw (0x00641CA6 / 0x00641E09). Jump table checked case by case: 0 -> 1 << LightingChannel.ChannelIndex0
//   (0x006419CA), 1 -> ~1 (0x006419DA), 2 -> 1 (0x006419E1), 3 -> all channels (0x006419E8); our labels sit at the same offsets.
// Callees (each checked against retail with relva.py): CTCGraphicAppearance::GetFadeDistance 0x004BC180 (result dropped) /
//   AddPersistentPrimitive 0x004C0050 / SetPrimitiveGraphics 0x004BD620, vector<CPrimitive*>::resize 0x006426A0, CBaseClass ctor 0x0099A2D0
//   (the CPrimitive temporary's handle, vtable 0x0122F598) / ~CPrimitive 0x004C4160, CTCBase::PeekWorld 0x00686A80 (x4), the facing vector
//   (CTCPhysicsBase slot 70 GetFacingVector, +0x118) and CEnvironment slot 4 PeekSunVector (+0x10), __ftol2 0x00BFEA70 (x4).
//   Data: GFastOneOverSqrtTable 0x013CE558, the light counter 0x013BA85C (reset by the display engine each frame, 0x004355BB; no
//   data-symbol name in either PDB name set: descriptive g_LightsDrawnThisFrame), float pool 1/255, 1/24, 0, 1, 3, 0.5, 255.
// Shape: GetColour / GetInnerRadius / GetOuterRadius / IsInverted / GetTime / PeekSunlightAttenuatorAngleFade* / PeekDiffuseColour /
//   the CRGBFloatColour conversions and operator*=(float) / the CEnginePrimitiveLight constructor are all inline and expanded (overlay
//   opt-ins, hdr/README.md). The segment result is an if / else-if chain (`test ecx,ecx ; je`, `cmp ecx,1 ; jne`, 0x006416C9; a switch
//   gives `sub ecx,0 ; dec ecx`). The sun direction is built from a reference with a literal zero Z (`C3DVector sun(-v.X, -v.Y, 0.0f)`)
//   and dotted as sun.Dot(facing): the zero Z then stays an expression temporary that the Z product consumes (`fxch ; fmul [Z]`,
//   0x0064186E); `-v` then `sun.Z = 0` keeps it as a variable (`fld [Z] ; fmul st(2)` and an extra pop). GFFastOneOverSqrt is the
//   NEWTON_PAREN body (C3DVector.h opt-in): its extra no-code PAREN tuple moves the scheduling-region cut so that `mov ecx,esi` for the
//   next PeekWorld issues between `fld [esp+1Ch]` and `fmul st(1)` (0x00641842), as retail.
// Layout: shared headers plus the chunk 2020 overlay: CTCLight DRAWLIGHT (nested CLightInfo + the inline getters), the new
//   NGraphicAppearance_CGraphicAppearanceDrawInfo.h, CEnginePrimitiveLight INLINE, CGameTimeManager GETTIME, CEnvironment
//   SUNLIGHTATTENUATOR, CRGBFloatColour SCALE, and the CTCGraphicAppearance LIGHTINGCHANNEL fix for MOVEMENT includers.
// TU: retail's CTCLight.cpp defines DrawLight ahead of OnAppearanceDraw 0x00641C30, which matches only with this body in view. Both come
//   from that row's source, included below; this row adds no code of its own.
#include "../src/compiled/00/64/CTCLight_OnAppearanceDraw_00641c30.cpp"
