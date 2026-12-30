// CLipSyncDataBankEntry::CData::Sizeof() const -- sizeof(CData) plus the two counted pointers' footprints (8 bytes of block each, plus the pointee's Sizeof when present)
// Leaf: ?Sizeof@CData@CLipSyncDataBankEntry@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A42AF0, length 62 bytes.
// Name: Ego_r.pdb 0x00B54660 / FableWin.pdb 0x03110460 (lib_lipsync_data_bank.cpp lines 425-430: an ordinary function). The row had the
//   catalog's C3DMeshLODInfo::Sizeof, whose copies are 0x00A244E0 and 0x00A2B1C0.
// Callees: 0x00A43960 CLipSyncSampleData::Sizeof, 0x009D5620 CBankFileAsyncData::Sizeof (InternalAllocatedBufferSize + 0x48)
// Unit: the function stands in the file of GFContainerSizeof 0x00A43DF0, which expands it and is included below (no code of its own).
#include "../src/compiled/00/a4/global_GFContainerSizeofCArrayCLipSyncDataBankEntry_00a43df0.cpp"
