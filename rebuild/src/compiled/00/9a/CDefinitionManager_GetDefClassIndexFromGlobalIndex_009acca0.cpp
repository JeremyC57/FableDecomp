// CDefinitionManager::GetDefClassIndexFromGlobalIndex(long globalIndex) const -- the class index of the instantiated def at a global
//   index (InstantiatedDefs[globalIndex]->ClassIndex)
// Leaf: ?GetDefClassIndexFromGlobalIndex@CDefinitionManager@@QBEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009ACCA0, `ret 4`.
// Name (P5C_DM_3): Ego_r.pdb / FableWin.pdb ?GetDefClassIndexFromGlobalIndex@CDefinitionManager@@QBEJJ@Z (public const, the spelling
//   its binders 0x006B3600 / 0x006B3680 / 0x006B37A0 / 0x006B3800 / 0x006B38D0 take through the header opt-in); was the stand-in
//   __fastcall free function CDefinitionManager_GetDefClassIndexFromGlobalIndex(CDefinitionManager*, int, int) over a row-local model.
//   Layout: engine/CDefinitionManager.h InstantiatedDefs (+0xA4, CArray<CInstantiatedDefInfo*>), CInstantiatedDefInfo::ClassIndex +0x08.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_SAVEBINARY_PASS23
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEFCLASSINDEX
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

long CDefinitionManager::GetDefClassIndexFromGlobalIndex(long globalIndex) const
{
    return InstantiatedDefs[globalIndex]->ClassIndex;
}
