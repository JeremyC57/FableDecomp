// GFSizeof<const CMeshBankManager::CMeshDataBankInfo>(const CMeshBankManager::CMeshDataBankInfo& t) -- t.Sizeof()
// Leaf: ??$GFSizeof@$$CBVCMeshDataBankInfo@CMeshBankManager@@@@YIKABVCMeshDataBankInfo@CMeshBankManager@@@Z
// Name: FableWin.pdb 0x0317AFF0 (one PDB; Ego_r.pdb expands it).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0A610, 50 bytes. The pointer's part comes first (its bank's virtual Sizeof, slot 20 of CMeshDataBank's table 0x0129CE94,
//   + 8, or 8 when null), then the handle's CCharString::Sizeof 0x0099E500. No caller is left: retail expands the list's GFContainerSizeof.
// Identity: lib_mesh_bank_manager unit (0x00A09D80..0x00A0A8E0). FableWin.pdb has CMeshBankManager::Sizeof with GFContainerSizeof<const std::list<
//   CMeshDataBankInfo> >, which calls GFSizeof<const CMeshDataBankInfo>, which calls CMeshDataBankInfo::Sizeof: with the inner calls expanded the last two are
//   the same 50 bytes. The member is written in the source, the template at the end of the object, so 0x00A0A550 is the member and 0x00A0A610 the template.
// Unit: compiled from the source of 0x00A0A550, which expands the member here (Option S).
#include "../src/compiled/00/a0/unattributed_NamedCountedPointerSizeof_00a0a550.cpp"
