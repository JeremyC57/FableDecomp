// NSpeechGainManager::CDialogueLayerDef::operator=(const CDialogueLayerDef&) -- the assignment that the compiler makes: the base, then the six floats
// Leaf: ??4CDialogueLayerDef@NSpeechGainManager@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004663AE, 57 bytes. Six calls (three in 0x00472C2A) and the jump of CDialogueLayerDef::Copy 0x0046656A.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Thin row of 0x00472C2A vector<CDialogueLayerDef>::_M_fill_insert: the class declares no such member (both PDBs mark it as the compiler's), and that file makes VC7.1 write it.
#include "../src/compiled/00/47/stdvector_Mfillinsert_00472c2a.cpp"
