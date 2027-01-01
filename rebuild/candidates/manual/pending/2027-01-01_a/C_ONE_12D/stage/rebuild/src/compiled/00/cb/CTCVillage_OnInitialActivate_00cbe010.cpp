// CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Update() -- sorts the entries if Dirty is set, and clears it
// Leaf: ?Update@?$CVectorMap@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@V?$CKeyPairCompareLess@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBE010.
// Map: CScriptBase::EntityScripts, CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > (Ego_r.pdb), 16-byte entries.
// Callee: the std::sort 0x00CBDEF0 of these entries, which fixes the type.
// Name: FableWin.pdb and Ego_d.pdb have this member. Fable.exe holds no reference to it.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CActiveEntityScriptBase;

typedef CCountedPointer<CActiveEntityScriptBase> TScript;
template void CVectorMap<unsigned __int64, TScript>::Update();
