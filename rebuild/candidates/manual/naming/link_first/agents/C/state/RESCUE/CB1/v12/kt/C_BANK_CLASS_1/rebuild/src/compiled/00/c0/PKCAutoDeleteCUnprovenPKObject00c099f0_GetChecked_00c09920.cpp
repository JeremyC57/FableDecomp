// PKCAutoDelete<CStreamSoundBank>::GetChecked(): the owned pointer; reports an empty owner first.
// Leaf: ?GetChecked@?$PKCAutoDelete@VCStreamSoundBank@@@@QAEPAVCStreamSoundBank@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09920, 186 bytes.
// Identity: the assertion's text names libpk's PKCAutoDelete.h, line 32; the only caller, CSoundSystem::LoadBank 0x00C08D40, gives it a new bank. Descriptive.
// Naming (kit C_BANK_CLASS_1, 2026-12-23): the self was ?GetChecked@?$PKCAutoDelete@VCUnprovenPKObject_00c099f0@@@@QAEPAVCUnprovenPKObject_00c099f0@@XZ.
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#include "libpk/CStreamSoundBank.h"
#include "libpk/PKCAutoDelete.h"

template CStreamSoundBank* PKCAutoDelete<CStreamSoundBank>::GetChecked();
