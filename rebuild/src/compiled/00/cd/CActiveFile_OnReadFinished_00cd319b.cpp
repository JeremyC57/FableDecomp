// std::vector<CScriptGameResourceObjectScriptedThingBase>::~vector() -- destroy the elements through the out-of-line __destroy_aux, then free the block
// Leaf: ??1?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD319B, 35 bytes (size-optimised TU, unaligned start), thiscall.
// Retail shape: push the tag address, edx = finish, ecx = start, call 0x00CD2725 (the __fastcall range destructor
//   __destroy_aux<CScriptGameResourceObjectScriptedThingBase*>, respelt in this kit), then `if (start) free(start)` (0x00BFEA14).
// Identity (LF21; was the stand-in free function ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z, shared by 67 rows): Ego_r.pdb +
//   FableWin.pdb ??1?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@QAE@XZ.
//   Eight call sites (0x00CCC91C .. 0x00DE4C8E: the NScript TUs' local vector<CScriptGameResourceObjectScriptedThingBase>); the landed callers
//   RunCutsceneMacro 0x00CBFB7D, CQ_GuildTrainingWoodsWillScript::Main 0x00D67890 and 0x00DE4710 bind this spelling here. Its byte twin
//   0x00CD325F is the vector's _M_clear (its caller 0x00CD36DF binds _M_clear).
// Shape: the header's STLport ~vector, explicitly instantiated (the landed 0x004DF9CC / 0x005BC0D3 form): the range destructor is the /Gr
//   out-of-line COMDAT (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL, declaration only); the _Destroy -> __destroy dispatch above it is
//   expanded (FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE). Element model: the shared engine/CScriptGameResourceObjectScriptedThingBase.h
//   (0x10 bytes, virtual destructor in slot 0).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#pragma optimize("s", on)

template std::vector<CScriptGameResourceObjectScriptedThingBase>::~vector();
