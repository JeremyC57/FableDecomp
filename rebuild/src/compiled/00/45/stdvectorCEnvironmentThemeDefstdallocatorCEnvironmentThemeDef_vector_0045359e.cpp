// std::vector<CEnvironmentThemeDef>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045359E, 35 bytes (size-optimised def TU, unaligned start), thiscall.
// Retail shape: push the tag address, edx = finish, ecx = start, call 0x00450B1B (the __fastcall range destructor
//   __destroy_aux<CEnvironmentThemeDef*>, landed under that spelling), then `if (start) free(start)` (0x00BFEA14).
// Identity (LF21; was the stand-in free function ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z, shared by 67 rows): FableWin.pdb
//   ??1?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@QAE@XZ (one PDB). Its only caller is
//   CEnvironmentThemeDaySetDef's scalar deleting destructor 0x00455C64 (call 0x00455C6A), which destroys the Ego_r.pdb member TimeTheme
//   (CArray<CEnvironmentThemeDef>, +0x40) and binds this spelling here. Its byte twin 0x00473023 is the vector's _M_clear (its callers
//   0x00472EDA / 0x00477169 bind _M_clear). The symbol map's ?_Tidy@ name is a Dinkumware spelling over a twin (not used).
// Shape: the header's STLport ~vector, explicitly instantiated (the landed 0x004DF9CC / 0x005BC0D3 form): the range destructor is the /Gr
//   out-of-line COMDAT (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, declaration only); the _Destroy -> __destroy dispatch above it is
//   expanded (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CEnvironmentThemeDef.h"
#pragma optimize("s", on)

template std::vector<CEnvironmentThemeDef>::~vector();
