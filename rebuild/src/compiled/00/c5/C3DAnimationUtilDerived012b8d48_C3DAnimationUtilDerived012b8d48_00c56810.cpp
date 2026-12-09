// CSalOpenAL2DVoice::CSalOpenAL2DVoice() -- the implicit constructor: ??0CSalOpenALVoice, then this class's vftable
// Leaf: ??0CSalOpenAL2DVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56810, 18 bytes:
//   push esi ; mov esi,ecx ; call ??0CSalOpenALVoice (0x00C72600) ; mov dword ptr [esi],offset ??_7CSalOpenAL2DVoice (0x012B8D48) ; mov eax,esi ; pop esi ; ret
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ??0CSalOpenAL2DVoice@@QAE@XZ: an 18-byte COMDAT of the same 7
//   instructions (sdkcmp2: 0 structural, 0 layout differences). The class is fixed by the vftable it stores (0x012B8D48: the
//   CSalOpenALVoice table with the SDK class's one override, GetBufferID (slot 19 -> 0x00C73340, the SDK ?GetBufferID@CSalOpenAL2DVoice body instruction for instruction)) and by the factory that stores the same table,
//   ?Create2DVoice@CSalOpenAL 0x00C56CD0 (slot 4 of the platform vftable 0x012B8C18, the SDK slot). No retail caller (the factory inlines
//   it; the out-of-line copy is the COMDAT the compiler keeps, as in the SDK object). No PDB set names it. Was a stand-in class
//   named by vftable address (NFB28 run oal23).
// A compiler-generated member has no source of its own: it is produced by the translation unit of ?Create2DVoice@CSalOpenAL 0x00C56CD0
//   (which holds the class's only `new`), included below.
#include "../src/compiled/00/c5/global_Create00c56cd0_00c56cd0.cpp"
