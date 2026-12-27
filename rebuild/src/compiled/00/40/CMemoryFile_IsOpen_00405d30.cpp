// CMemoryFile::IsOpen() const -- whether the memory file is open
// Thin row of 0x0040A740: CUserProfileManager::Save, which expands this function; its file has the class with the body in it.
// Leaf: ?IsOpen@CMemoryFile@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00405D30, thiscall; slot 10 of the class table 0x0122E0FC.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. Ego_r.pdb and FableWin.pdb list the function in user_profile_manager.obj and not in lib_memory_file.obj, where
// CMemoryFile::Read and CMemoryFile::Write are: it is written in the class.
#include "../src/compiled/00/40/CUserProfileManager_Save_0040a740.cpp"
