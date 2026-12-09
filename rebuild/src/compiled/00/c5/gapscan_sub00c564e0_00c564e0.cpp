// CSalOpenAL3DVoice::Is3D() const -- returns true (the OpenAL 3D voice's one override)
// Leaf: ?Is3D@CSalOpenAL3DVoice@@UBE_NXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C564E0, 3 bytes: mov al,1 ; ret. Only retail reference: slot 5 of vftable 0x012B8CC8.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?Is3D@CSalOpenAL3DVoice@@UBE_NXZ, a 3-byte COMDAT byte-identical to
//   retail (sdkcmp2), emitted there beside ??_7CSalOpenAL3DVoice@@6B@ whose slot for Is3D it fills; retail slot 5 is the Is3D slot of the
//   fork's CSalVoice order (0x00C3F440 ?Is3D@CSalVoice in the base table 0x012BEE40). No PDB set names it. Was the gapscan stand-in
//   ?Get@T@@QAE_NXZ (NFB28 run oal23).
// An inline virtual has no out-of-line source of its own: it is emitted with the vftable by the translation unit of
//   ?Create3DVoice@CSalOpenAL 0x00C56860, included below.
#include "../src/compiled/00/c5/global_Create00c56860_00c56860.cpp"
