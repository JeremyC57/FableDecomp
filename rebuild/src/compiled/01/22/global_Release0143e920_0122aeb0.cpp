// CScriptDefinitionManager::`dynamic atexit destructor for 'PClass'' -- release the counted pointer CScriptDefinitionManager::PClass at exit
// Leaf: _$E2
// Retail: Fable.exe @ 0x0122AEB0, 57 bytes: the inline ~CCountedPointer on 0x0143E920 (count block 0x0143E924; DeleteFunc through [Info+4], operator delete 0x00BFE9BC), then Data = 0, Info = 0.
// Name: FableWin.pdb `dynamic initializer for 'CScriptDefinitionManager::PClass'` / `dynamic atexit destructor for
//   'CScriptDefinitionManager::PClass'` (the same pair in Ego_r.pdb, script_definition_manager.obj: initializer 12 bytes, as retail; and
//   Ego_d.pdb). The static is ?PClass@CScriptDefinitionManager@@1V?$CCountedPointer@VCScriptDefinitionManager@@@@A (Ego_d PUB32: one PDB set
//   for the data spelling; FableWin and Ego_r name it through the pair above), declared by engine/CScriptDefinitionManager.h.
// Initializer / atexit pair unit (EXTRA_RULES "static initializer / atexit pairs"; the 0x0121A2DC / 0x01228AF1 CStartupDefinitionManager::PClass
//   precedent): 0x01224CD0 and 0x0122AEB0 are the _$E1 / _$E2 VC7.1 emits for this one definition, so both rows compile the same TU and both
//   objects define PClass (the pair's known LNK2005, debt under the static-pair rule). Here retail expands ~CCountedPointer inline in _$E2
//   (the header's default destructor: release, then Data = 0; Info = 0).
//   Was a stand-in (CStatic_0122aeb0 g_CStatic_0122aeb0_0122aeb0 / Release_0143e920 over a local CCountedPointerStatic g_pointer_0143e920).
// Opt: /O2.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CSCRIPTDEFINITIONMANAGER_PCLASS
#include "engine/CCountedPointer.h"
#include "engine/CScriptDefinitionManager.h"

CCountedPointer<CScriptDefinitionManager> CScriptDefinitionManager::PClass;   // 0x0143E920
