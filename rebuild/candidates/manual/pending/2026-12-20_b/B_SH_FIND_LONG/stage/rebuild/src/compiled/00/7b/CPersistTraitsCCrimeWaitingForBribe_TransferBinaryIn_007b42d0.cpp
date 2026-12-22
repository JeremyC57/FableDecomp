// CPersistTraits<CCrimeWaitingForBribe>::TransferBinaryIn(CMemoryDataInputStream& stream, CCrimeWaitingForBribe& value) -- binary read of one bribe record: DeedHandle, then Type
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCCrimeWaitingForBribe@@@@QAEXAAVCMemoryDataInputStream@@AAVCCrimeWaitingForBribe@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B42D0, 225 bytes, `ret 8`. Name: Ego_r.pdb / FableWin.pdb.
// Callee: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 when the chunk runs out. Caller: GFSerialiseVectorBinaryIn<CCrimeWaitingForBribe> 0x007B5370.
// Option S thin row: the body is in the unit owner 0x007B5370, whose loop needs it visible.
// B_SH_FIND_LONG (2026-12-22): thin row. Bytes unchanged.
#include "../src/compiled/00/7b/global_GFSerialiseVectorBinaryInCCrimeWaitingForBribe_007b5370.cpp"
