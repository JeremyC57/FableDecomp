// Leaf: ??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z
// CDefinitionManager::GetDef<CFactionDef>(long, CDefPointer<const CFactionDef>*) const -- the global-index lookup: GetPDefFromGlobalIndex
// (0x009AD9E0), then the out pointer takes the def through the re-reading SetDynamicCast; true on a hit, false for a non-positive index or a
// null def. Retail: Fable.exe (TLC, VC7.1) @ 0x006B9D90, 108 bytes.
// Name: FableWin.pdb 0x01F3D3A0 ??$GetDef@VCFactionDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCFactionDef@@@@@Z (one PDB set,
//   used as proven; Ego_r.pdb names the same CDefinitionManager pointer-parameter form for its other GetDef<T> instances, e.g. 0x0075F5C0).
//   Its caller CTCOpinionSource::SetupFromDef 0x007713C0 fills Ego_r's CDefPointer<const CFactionDef> RestrictToFactionAndAllies (+0x24).
//   Was the made-up ?GetDef_006b9d90@CDefinitionManager@@QAE_NJAAV?$CDefPointer@$$CBVCDefClassBase@@@@@Z on a local model, and bound by
//   0x007713C0 as the non-retail CGameDefinitionManager / reference spelling (agent NFB3, acctB_b12b6).
// Form: the landed GetDef<CRegionDef> 0x006BD060 (one of 46 bodies of this shape), on the shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "engine/CFactionDef.h"
#include "engine/CDefinitionManager.h"
template bool CDefinitionManager::GetDef<CFactionDef>(long, CDefPointer<const CFactionDef>*) const;
