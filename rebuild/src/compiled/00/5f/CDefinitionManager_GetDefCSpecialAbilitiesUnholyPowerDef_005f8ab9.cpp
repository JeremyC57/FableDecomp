// CDefinitionManager::GetDef<CSpecialAbilitiesUnholyPowerDef>(long index, CDefPointer<const CSpecialAbilitiesUnholyPowerDef>* out) const -- fetch the def with this global index into out; false for no index or no def
// Leaf: ??$GetDef@VCSpecialAbilitiesUnholyPowerDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCSpecialAbilitiesUnholyPowerDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F8AB9, length 98 bytes. Name: FableWin.pdb. Callee: GetPDefFromGlobalIndex 0x009AD9E0.
// The body is the shared header's, instantiated here; the callers hold equal pick-any copies.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

class CSpecialAbilitiesUnholyPowerDef;

template bool CDefinitionManager::GetDef<CSpecialAbilitiesUnholyPowerDef>(long, CDefPointer<const CSpecialAbilitiesUnholyPowerDef>*) const;
