// CReleaseBankBuffersVisitor::CReleaseBankBuffersVisitor(CStreamSoundBank* bank) -- store the bank whose buffers are to be released
// Leaf: ??0CReleaseBankBuffersVisitor@@QAE@PAVCStreamSoundBank@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22240, 18 bytes, thiscall `ret 4`.
// Retail bytes:  mov eax,ecx ; mov ecx,[esp+4] ; mov dword ptr [eax],offset CReleaseBankBuffersVisitor::`vftable' ; mov [eax+0x4],ecx ; ret 4
// Identity: stores the vtable 0x012B3858; the only caller is CSoundEventSet::ReleaseBankBuffers 0x00C22260. libpk has no PDB or RTTI; the class name is descriptive.
// The constructor comes from the unit of its caller, which needs the body for its register use; no code of its own.
#include "../src/compiled/00/c2/CUnprovenCollectionOwner00C22260_ApplyFilter_00c22260.cpp"
