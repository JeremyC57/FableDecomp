// CDefinitionManager::GetDef<CEngineVideoOptionsDef>(const CCharString& name, CDefPointer<const CEngineVideoOptionsDef>* out) const -- look the def up by name; when there is one, *out gets it (counted) and the result is true, else false
// Leaf: ??$GetDef@VCEngineVideoOptionsDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCEngineVideoOptionsDef@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B28E40, oracle length 104 bytes.
// Name: the PDBs hold this member template (GetDef by name) for other classes, not this instance; the class is the one of its only caller, the CEngine constructor
//   0x00B26360, which asks for "ENGINE_VIDEO_OPTIONS_LOW", ".._NORMAL", ".._HIGH" and ".._HIGHEST" (see descriptive_names.tsv).
// Callee: CDefinitionManager::GetPDefFromInstantiationName 0x009ADA40 returns a CDefPointer by value through the hidden pointer, which VC homes in the dead key
//   argument slot; the temporary is read from that slot again at every use.
// Shape: the member template of engine/CDefinitionManager.h, in the form of FableWin.pdb's instances (Get, then SetDynamicCast). SetDynamicCast is inlined: unless the out
//   pointer holds the def already, its old def is released (virtual slot 1 at zero) and nulled, the new one stored and counted. Then the temporary releases the def.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

class CEngineVideoOptionsDef;
template bool CDefinitionManager::GetDef<CEngineVideoOptionsDef>(const CCharString&, CDefPointer<const CEngineVideoOptionsDef>*) const;
