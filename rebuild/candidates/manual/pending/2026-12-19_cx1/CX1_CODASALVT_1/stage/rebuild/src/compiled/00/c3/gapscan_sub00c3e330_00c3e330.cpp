// CSalContext::AllocateHw2DStreamVoice(const CCodaSource*, CSalVoice**) -- slot 2 of the CSalContext vftable 0x012B5B80 (inherited at 0x012B5BC8): a tail call of AllocateHw2DVoice 0x00C4D440
// Leaf: ?AllocateHw2DStreamVoice@CSalContext@@UAEHPBVCCodaSource@@PAPAVCSalVoice@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E330, 5 bytes (`jmp 0x00C4D440`) + int3 padding.
// Names (CX1 CX1_CODASALVT_1): made-up name (descriptive_names line, EXTRA_RULES "CSalContext slot 2 name"): SDK 2.10 has no slot between ReleaseBufferStream and Release (all four SDK libs); no PDB set, FSE manifest or string names it. SDK Allocate<Kind>Voice style: Hw2D = its forward target (SDK ?AllocateHw2DVoice@CSalContext@@QAEHPBVCCodaSource@@PAPAVCSalVoice@@@Z, 110 bytes = 0x00C4D440), Stream = the IsStreaming test of its only call site, the remote-streaming branch of CCodaSource::AllocateVoice 0x00C43B30 (buffer IsRemote && IsStreaming && format 1|0x40); U because it is called from outside the class; no Win32 override. The same kit respells the callee 0x00C4D440. Was _Forward calling _ForwardTarget_00c4d440.
// Option S include row (CX1_CODASRC_1 slot-body form): the destructor unit 0x00C3E2A0 emits the vftable ??_7CSalContext@@6B@ and with it
//   this slot function as a pick-any COMDAT whose bytes and relocations equal retail's here; it is included below with no code of its own
//   (CATALOG_EDITS gives the row that unit's flags). Rule-3 pick-any home: every other unit that emits the vftable (0x00C4D000,
//   0x00C3E520, 0x00C3F380) emits an identical copy.
#include "../src/compiled/00/c3/CAudioPlatform_CAudioPlatform_00c3e2a0.cpp"
