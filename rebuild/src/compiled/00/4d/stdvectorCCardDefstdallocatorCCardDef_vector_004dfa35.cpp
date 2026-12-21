// std::vector<CCardDef>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DFA35, 35 bytes (size-optimised def TU, unaligned start), thiscall.
// Retail shape: push the tag address, edx = finish, ecx = start, call 0x004DA636 (the __fastcall range destructor
//   __destroy_aux<CCardDef*>, landed under that spelling), then `if (start) free(start)` (0x00BFEA14).
// Identity (LF21; was the stand-in free function ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z, shared by 67 rows): FableWin.pdb
//   ??1?$vector@VCCardDef@@V?$allocator@VCCardDef@@@std@@@std@@QAE@XZ (one PDB). Its only caller is CTavernGameCardBaseDef::
//   ~CTavernGameCardBaseDef 0x004E2DE7 (call 0x004E2DED), which destroys the Ego_r.pdb member CardPack (vector<CCardDef>, retail +0x78)
//   first and binds this spelling here. Its byte twin 0x004EC01C is the landed vector<CCardDef>::_M_clear. The symbol map's ?_Tidy@ name is
//   a Dinkumware spelling over a twin (not used).
// Shape: the header's STLport ~vector, explicitly instantiated (the landed 0x004DF9CC form, the same def TU run): the range destructor is the
//   /Gr out-of-line COMDAT (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, declaration only); the _Destroy -> __destroy dispatch above it is
//   expanded (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CCardDef.h"
#pragma optimize("s", on)

template std::vector<CCardDef>::~vector();
