// std::vector<std::map<unsigned long, NUISystem::CUIState> >::~vector() -- STLport 4.6 _vector.h: destroy [start, finish) (__destroy_aux,
// the maps' destructors), then free the storage (allocator<T>::deallocate: `if (p) free(p)`)
// Leaf: ??1?$vector@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@V?$allocator@V?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@@2@@std@@QAE@XZ
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053CD46, 35 bytes, thiscall; size TU (`pop ecx`): ecx / edx = start / finish and the __false_type
//   tag by reference (`lea eax,[esp+7]`) to the __fastcall __destroy_aux 0x0053CC6A (bound ??$__destroy_aux@PAV?$map@KVCUIState..YI..
//   witness 0x0053CD69), then free 0x00BFEA14.
// Identity: called only by NUISystem::CList::~CList (0x0053B8EB) on +0x17C, ScrollingChildrenStates (Ego_r.pdb member type
//   std::vector<std::map<unsigned long, NUISystem::CUIState> >). STLport has no PDB copy: descriptive-by-library.
// Was: the wrong-module stand-in ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z (catalog CActiveFile::OnReadFinished / StdList_Dtor_0053cd46).
// Model: the shared STLport vector / map by explicit instantiation; /Gr as the NUISystem TUs (the STLport free templates are __fastcall; without it the range _Destroy is called out of line as __cdecl).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_map.h"
template std::vector<std::map<unsigned long, NUISystem::CUIState> >::~vector();
