// CDriveManager::~CDriveManager() -- nothing to release; the inline empty base destructor re-installs the base template's vftable
// Leaf: ??1CDriveManager@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E4D90, 7 bytes: `mov dword ptr [ecx], 0x0129AFEC ; ret` (0x0129AFEC = the vftable of
//   CTBaseSingletonNoDefaultAlloc<CDriveManager>, RTTI .?AV?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@; the derived store is dead).
//   Called by CDriveManager's deleting destructor 0x009A6E80.
// Name: Ego_r.pdb (0x00B36820) + FableWin.pdb (0x03087BB0) ??1CDriveManager@@UAE@XZ.
// HP37 (F567-2 unit 009a6610): was the stand-in ??1T@@QAE@XZ (a row-local polymorphic struct T). Now engine/CDriveManager.h's PATH class
//   (Ego_r complete type) with the base template's destructor inline and empty (FABLE_RETAIL_SINGLETON_INLINE_DTOR, the landed 0x009A6B70
//   form).
#define FABLE_RETAIL_SINGLETON_INLINE_DTOR
#define FABLE_RETAIL_CDRIVEMANAGER_PATH
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CDriveManager.h"

CDriveManager::~CDriveManager()
{
}
