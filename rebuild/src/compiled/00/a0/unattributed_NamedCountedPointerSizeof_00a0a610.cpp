// CMeshBankManager::CMeshDataBankInfo::Sizeof() const -- memory size of the entry: the counted pointer's 8 bytes with the bank's own Sizeof() when there is one, and the name's Sizeof()
// Leaf: ?Sizeof@CMeshDataBankInfo@CMeshBankManager@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0A610, 50 bytes. Nothing in Fable.exe calls it or holds its address.
// Name: FableWin.pdb (one PDB name set), lib_mesh_bank_manager.obj number 80; inline in the class (lib_mesh_bank_manager.hpp line 35), so the shared header has the body.
// Unit: Option S thin row (owner ruling 2026-11-24) of 0x00A0A550, GFSizeof<const CMeshDataBankInfo>, the instance that uses it; it has no code of its own.
// Callees: CMeshDataBank::Sizeof by its table (slot 20, +0x50), CCharString::Sizeof 0x0099E500.
#include "../src/compiled/00/a0/unattributed_NamedCountedPointerSizeof_00a0a550.cpp"
