// CEnginePrimitiveParticleDecal::CEnginePrimitiveParticleDecal(long, const C3DVector&, const C2DVector&, const CRGBColour&, const CRightHandedSet&) -- primitive type 0x19: world position, size, colour, decal frame and orientation set
// Leaf: ??0CEnginePrimitiveParticleDecal@@QAE@JABVC3DVector@@ABVC2DVector@@ABVCRGBColour@@ABVCRightHandedSet@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B1FE80, length 144 bytes. No callees.
// Signature from Ego_r.pdb: ??0CEnginePrimitiveParticleDecal@@QAE@JABVC3DVector@@ABVC2DVector@@ABVCRGBColour@@ABVCRightHandedSet@@@Z
// (5 stack words, `ret 14h`). Layout = PDB CEnginePrimitiveParticleDecal (0x40): the CEnginePrimitive base
// {Type +0, InterpolationSet +4, ThemeChannelDesc +8}, WorldPos +0xc, Size +0x18, Colour +0x20, DecalFrame +0x24,
// RHSet +0x28 (Up, Forward).
// Shape: the base's inline constructor stores the type immediate, then the interpolation set and the three
// channel bytes from one zero register (this constructor has no interpolation-set parameter, so the base
// default 0 is used). The vectors are plain PODs copied dword by dword; the colour's copy constructor goes
// through the inline Set(r, g, b, a) (landed shape 0x005BA48A): the four channel bytes are loaded A, B, G, R
// (arguments right to left; B spilled into the dead argument slot) and stored R, G, B, A, which with the
// D3DCOLOR byte order (B, G, R, A) gives the retail +0x22, +0x23, +0x20, +0x21 permutation.
// Unit (2026-12-24): constructor and user 0x00B1F200 come from the same object file in the PDBs (psc_update_decal.obj); that file holds the class and this constructor's body, which the compiler has to see there; no code of its own.
#include "../src/compiled/00/b1/NParticleEngineCPSCDecalRenderer_PreparePrimitives_00b1f200.cpp"
