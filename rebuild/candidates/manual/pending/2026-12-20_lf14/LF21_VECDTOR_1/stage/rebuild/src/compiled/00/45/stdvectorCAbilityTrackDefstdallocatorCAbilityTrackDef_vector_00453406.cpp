// std::vector<CAbilityTrackDef>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@VCAbilityTrackDef@@V?$allocator@VCAbilityTrackDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00453406, 35 bytes (size-optimised def TU, unaligned start), thiscall.
// Retail shape: push the tag address, edx = finish, ecx = start, call 0x00450ACE (the __fastcall range destructor
//   __destroy_aux<CAbilityTrackDef*>, respelt in this kit), then `if (start) free(start)` (0x00BFEA14).
// Identity (LF21; was the stand-in free function ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z, shared by 67 rows): FableWin.pdb
//   ??1?$vector@VCAbilityTrackDef@@V?$allocator@VCAbilityTrackDef@@@std@@@std@@QAE@XZ (one PDB). Its only caller is CHeroStatsDef::
//   ~CHeroStatsDef 0x0045619E (call 0x004561EB), which destroys the Ego_r.pdb member StatLevels (vector<CAbilityTrackDef>) and binds this
//   spelling here. Its byte twin 0x004786AC is the vector's clear (its callers 0x0047857D / 0x0047A5FF bind Dispose / _M_clear).
// Shape: the header's STLport ~vector, explicitly instantiated (the landed 0x004DF9CC / 0x005BC0D3 form): the range destructor is the /Gr
//   out-of-line COMDAT (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, declaration only); the _Destroy -> __destroy dispatch above it is
//   expanded (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CAbilityTrackDef.h"
#pragma optimize("s", on)

template std::vector<CAbilityTrackDef>::~vector();
