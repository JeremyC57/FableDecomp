// CSalOpenAL3DVoice::CSalOpenAL3DVoice() -- the default constructor, empty in the source: ??0CSalOpenALVoice, then this class's vftable
// Leaf: ??0CSalOpenAL3DVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C564C0, 18 bytes:
//   push esi ; mov esi,ecx ; call ??0CSalOpenALVoice (0x00C72600) ; mov dword ptr [esi],offset ??_7CSalOpenAL3DVoice (0x012B8CC8) ; mov eax,esi ; pop esi ; ret
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ??0CSalOpenAL3DVoice@@QAE@XZ: an 18-byte COMDAT of the same 7
//   instructions (sdkcmp2: 0 structural, 0 layout differences). The class is fixed by the vftable it stores (0x012B8CC8: the
//   CSalOpenALVoice table with the SDK class's one override, Is3D (slot 5 -> 0x00C564E0, byte-identical to the SDK COMDAT)) and by the factory that stores the same table,
//   ?Create3DVoice@CSalOpenAL 0x00C56860 (slot 5 of the platform vftable 0x012B8C18, the SDK slot). No retail caller (the factory inlines
//   it; the out-of-line copy is the COMDAT the compiler keeps, as in the SDK object). No PDB set names it. Was a stand-in class
//   named by vftable address (NFB28 run oal23).
// The constructor is written out, empty and inline, behind FABLE_RETAIL_CSALOPENAL3DVOICE_INLINE_CTOR (kit C_CTORBODY_1; the library's own record flags it as compiler-generated); 
//   the unit of ?Create3DVoice@CSalOpenAL 0x00C56860, which holds the class's only `new`, is included below and emits it.
#include "../src/compiled/00/c5/global_Create00c56860_00c56860.cpp"
