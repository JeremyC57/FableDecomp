// std::vector<CAppearanceModifierScalingDef>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004533E3, 35 bytes (size-optimised def TU, unaligned start), thiscall.
// Retail shape: push the tag address, edx = finish, ecx = start, call 0x00450AB2 (the __fastcall range destructor
//   __destroy_aux<CAppearanceModifierScalingDef*>, landed under that spelling), then `if (start) free(start)` (0x00BFEA14).
// Identity (LF21; was the stand-in free function ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z, shared by 67 rows): FableWin.pdb
//   ??1?$vector@VCAppearanceModifierScalingDef@@V?$allocator@VCAppearanceModifierScalingDef@@@std@@@std@@QAE@XZ (one PDB). Its only caller
//   is CHeroStatsDef::~CHeroStatsDef 0x0045619E (call 0x00456237), which destroys the Ego_r.pdb member AppearanceModifierScaling
//   (vector<CAppearanceModifierScalingDef>) and binds this spelling here. Its byte twin 0x00478469 is the vector's clear (its callers
//   0x0047832D / 0x0047A1E9 bind Dispose / _M_clear).
// Shape: the header's STLport ~vector, explicitly instantiated (the landed 0x004DF9CC / 0x005BC0D3 form): the range destructor is the /Gr
//   out-of-line COMDAT (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, declaration only); the _Destroy -> __destroy dispatch above it is
//   expanded (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierScalingDef.h"
#pragma optimize("s", on)

template std::vector<CAppearanceModifierScalingDef>::~vector();
