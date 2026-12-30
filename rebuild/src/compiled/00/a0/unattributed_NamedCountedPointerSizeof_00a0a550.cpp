// GFSizeof<const CMeshBankManager::CMeshDataBankInfo>(const CMeshBankManager::CMeshDataBankInfo& t) -- `return t.Sizeof();`, with the member 0x00A0A610 expanded in it
// Leaf: ??$GFSizeof@$$CBVCMeshDataBankInfo@CMeshBankManager@@@@YIKABVCMeshDataBankInfo@CMeshBankManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0A550, 50 bytes. Nothing in Fable.exe calls it or holds its address.
// Name: FableWin.pdb (one PDB name set), lib_mesh_bank_manager.obj: number 79 is this template instance (lib_sizeof.hpp lines 37 to 39), number 80 is
//   CMeshDataBankInfo::Sizeof (lib_mesh_bank_manager.hpp line 35), here 0x00A0A610 with the same bytes.
// Callees: CMeshDataBank::Sizeof by its table (slot 20, +0x50), CCharString::Sizeof 0x0099E500.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_TALK_TEXT_ENTRY_VIRTUALS_PASS32   // CCharString::Sizeof 0x0099E500
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_VT_CMESHDATABANK
#define FABLE_RETAIL_CMESHBANKMANAGER_CTOR_DTOR
#define FABLE_RETAIL_CMESHBANKMANAGER_CMESHDATABANKINFO_SIZEOF_ONE
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#include "engine/GFSizeof.h"
#include "engine/CMeshBankManager.h"
#include "engine/CMeshDataBank.h"

template unsigned long FABLE_FASTCALL GFSizeof<const CMeshBankManager::CMeshDataBankInfo>(const CMeshBankManager::CMeshDataBankInfo&);
