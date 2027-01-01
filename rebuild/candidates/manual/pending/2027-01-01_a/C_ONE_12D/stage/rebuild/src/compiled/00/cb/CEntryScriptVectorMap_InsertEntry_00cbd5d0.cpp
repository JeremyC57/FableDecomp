// CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Insert(key, value) -- appends the pair and sets Dirty
// Leaf: ?Insert@?$CVectorMap@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@V?$CKeyPairCompareLess@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@@@@QAEXAB_KABV?$CCountedPointer@VCActiveEntityScriptBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CBD5D0, 145 bytes, `ret 8`.
// Map: CScriptBase::EntityScripts, CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > (Ego_r.pdb), 16-byte entries.
// Callees: the vector _M_insert_overflow 0x00CBC850 of these entries, which fixes the type; operator delete 0x00BFE9BC.
// Name: FableWin.pdb and Ego_d.pdb have this member. Fable.exe holds no reference to it.
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CActiveEntityScriptBase;

typedef CCountedPointer<CActiveEntityScriptBase> TScript;
template void CVectorMap<unsigned __int64, TScript>::Insert(const unsigned __int64&, const TScript&);
