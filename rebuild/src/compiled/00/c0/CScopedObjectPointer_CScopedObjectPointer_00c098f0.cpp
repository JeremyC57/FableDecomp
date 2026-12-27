// PKCAutoDelete<CStreamSoundBank>::~PKCAutoDelete(): deletes the owned bank and forgets it.
// Leaf: ??1?$PKCAutoDelete@VCStreamSoundBank@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C098F0, 24 bytes.
// Identity: the only reference is a jump of the unwind code of CSoundSystem::LoadBank 0x00C08D40 (at 0x01210AB3), for the owner that GetChecked 0x00C09920 and
//   Release 0x00C099F0 are called on. It deletes through slot 6 of the object's table; that is the deleting destructor of the bank, 0x00C0FFA0 in table 0x012B25A8. Descriptive.
// Naming (kit C_BANK_CLASS_1, 2026-12-24): the self was ??1CScopedObjectPointer@@QAE@XZ.
#define FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#include "libpk/CStreamSoundBank.h"
#include "libpk/PKCAutoDelete.h"

template PKCAutoDelete<CStreamSoundBank>::~PKCAutoDelete();
