// CSystemManager::~CSystemManager() -- destroy the system manager's members (strings and the counted manager pointers) and chain to CInitBaseClass
// Leaf: ??1CSystemManager@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail 0x009A5800, 416 bytes (tail `jmp` to the base destructor). Callees: ~CCharString @ 0x0099EAE0,
// ~CWideString @ 0x0099B510, operator delete @ 0x00BFE9BC, CInitBaseClass::~CInitBaseClass @ 0x0099A410;
// each counted pointer's per-type destroy function is called through its count block (+4, object in ecx).
// Layout: Ego_r.pdb CSystemManager (0x178) has LibDebugManager +0x50, PInputManager +0x58, PDisplayManager +0x60,
// DebugManager +0x68, PGraphicBankManager +0x6c, PMeshBankManager +0x74, PFontManager +0x7c, then bools at +0x84.
// Retail destroys one counted pointer more than the PDB has, at +0x7c (RetailSoundManager007C in engine/CSystemManager.h, a descriptive name);
// PFontManager stands at +0x84 and every later member sits 8 bytes higher (WinAppName +0xa0, ProfileManager +0xf8, TempPath +0x164,
// ApplicationName +0x168). Vtable 0x0129AFFC.
// Shape: the compiler-generated member destruction in reverse order; the counted pointer's inline destructor
// re-reads the block after the decrement (count touched through the block pointer) and clears both words.
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_CSYSTEMMANAGER_LIFETIME_PASS23
#define FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER
#define FABLE_RETAIL_MOVIE_PARSE_PASS29
#define FABLE_RETAIL_CSYSTEMMANAGER_APPLICATIONNAME
#include "fable_string.h"
#include "engine/CSystemManager.h"

CSystemManager::~CSystemManager()
{
}
