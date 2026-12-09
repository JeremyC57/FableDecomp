// CSalOpenAL2DVoice::~CSalOpenAL2DVoice() -- the implicit destructor of the OpenAL 2D voice, 5 bytes: jmp ??1CSalBaseVoice (0x00C3F3D0)
// Leaf: ??1CSalOpenAL2DVoice@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C56850, 5 bytes. Only retail reference: the call in ??_GCSalOpenAL2DVoice 0x00C56833.
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The destructor the deleting destructor in slot 0 of the
//   CSalOpenAL2DVoice vftable 0x012B8D48 calls; the SDK release objects carry no out-of-line ??1CSalOpenAL2DVoice. The VC7.1 /EHsc
//   translation unit of ?Create2DVoice@CSalOpenAL emits it byte-equal (R-NFB26-2: an implicit derived destructor). Retail keeps three
//   distinct 5-byte bodies (0x00C564B0 ??1CSalOpenALVoice, 0x00C56850, 0x00C568E0), so they are three symbols, not one folded COMDAT.
//   No PDB set names it. Was the stand-in extern "C" _Forward (NFB28 run oal23).
// An implicit member has no source of its own: it is produced by the translation unit of ?Create2DVoice@CSalOpenAL 0x00C56CD0
//   (which holds the class's only `new`), included below.
#include "../src/compiled/00/c5/global_Create00c56cd0_00c56cd0.cpp"
