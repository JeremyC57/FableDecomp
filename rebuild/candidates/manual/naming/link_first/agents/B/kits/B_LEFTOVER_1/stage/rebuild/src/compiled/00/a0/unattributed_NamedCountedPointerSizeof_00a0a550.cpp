// CMeshBankManager::CMeshDataBankInfo::Sizeof() const -- the bytes of the bank's handle and of the bank it points to
// Leaf: ?Sizeof@CMeshDataBankInfo@CMeshBankManager@@QBEKXZ
// Name: FableWin.pdb 0x0317B010 (one PDB; Ego_r.pdb expands it).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0A550, 50 bytes. The pointer's part comes first (its bank's virtual Sizeof, slot 20 of CMeshDataBank's table 0x0129CE94,
//   + 8, or 8 when null), then the handle's CCharString::Sizeof 0x0099E500. No caller is left: retail expands the list's GFContainerSizeof.
// Identity: lib_mesh_bank_manager unit (0x00A09D80..0x00A0A8E0). FableWin.pdb has CMeshBankManager::Sizeof with GFContainerSizeof<const std::list<
//   CMeshDataBankInfo> >, which calls GFSizeof<const CMeshDataBankInfo>, which calls CMeshDataBankInfo::Sizeof: with the inner calls expanded the last two are
//   the same 50 bytes. The member is written in the source, the template at the end of the object, so 0x00A0A550 is the member and 0x00A0A610 the template.
#define FABLE_RETAIL_CMESHBANKMANAGER_CTOR_DTOR
#define FABLE_RETAIL_CMESHBANKMANAGER_BANKINFO_SIZEOF
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_TALK_TEXT_ENTRY_VIRTUALS_PASS32   // declares CCharString::Sizeof 0x0099E500
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/GFSizeof.h"
class CLipSyncEntry;
#include "engine/CMeshDataBank.h"
#include "engine/CMeshBankManager.h"
// The handle's size and the counted pointer's (its bank's virtual Sizeof, slot 20, + 8).
unsigned long CMeshBankManager::CMeshDataBankInfo::Sizeof() const { return GFSizeof(BankHandle) + GFPSizeof(MeshDataBank); }
// 0x00A0A610 (its row includes this file): GFSizeof<const CMeshBankManager::CMeshDataBankInfo>, with the member expanded.
template unsigned long __fastcall GFSizeof<const CMeshBankManager::CMeshDataBankInfo>(const CMeshBankManager::CMeshDataBankInfo&);
