// std::vector<CCardPositionsDef>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DFA12, 35 bytes (size-optimised def TU, unaligned start), thiscall.
// Retail shape: push the tag address, edx = finish, ecx = start, call 0x004DA61A (the __fastcall range destructor
//   __destroy_aux<CCardPositionsDef*>, landed under that spelling), then `if (start) free(start)` (0x00BFEA14).
// Identity (LF21; was the stand-in free function ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z, shared by 25 rows): FableWin.pdb
//   ??1?$vector@VCCardPositionsDef@@V?$allocator@VCCardPositionsDef@@@std@@@std@@QAE@XZ (one PDB). Its only caller is
//   CTavernGameCardBaseDef::~CTavernGameCardBaseDef 0x004E2DE7 (call 0x004E2DF5), which destroys the Ego_r.pdb member CardOrders
//   (vector<CCardPositionsDef>, +0x6C) second and binds this spelling here. Its byte twin 0x004EBD8D is the landed
//   vector<CCardPositionsDef>::_M_clear. The symbol map's ?_Tidy@ name is a Dinkumware spelling over a twin (not used).
// Shape: the header's STLport ~vector, explicitly instantiated (the landed 0x004DF9CC form, the same def TU run): the range destructor is the
//   /Gr out-of-line COMDAT (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, declaration only); the _Destroy -> __destroy dispatch above it is
//   expanded (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CCardPositionsDef.h"
#pragma optimize("s", on)

template std::vector<CCardPositionsDef>::~vector();
