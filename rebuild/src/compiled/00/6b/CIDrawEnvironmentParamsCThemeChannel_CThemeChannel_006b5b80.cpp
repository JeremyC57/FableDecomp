// Leaf: ??1CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ
// CIDrawEnvironmentParams::CThemeChannel::~CThemeChannel(void) -- destructor of a class whose only destructible member is an array of three buffer pairs at +0x1a8: the pairs are destroyed last to first, each freeing its second buffer then its first
//   Was the stand-in label: CBufferPairTriple_006b5b80::~CBufferPairTriple_006b5b80() -- destructor of a class whose only destructible member is an array of three buffer pairs at +0x1a8: the pair...
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B5B80, length 56 bytes.
// Callees: free @ 0x00BFEA14 (x2 per element). Shape: VC7.1 destroys a member array in reverse: esi starts one element past the end
// (`lea esi,[ecx+1F0h]` = +0x1a8 + 3*0x18), the loop reads the second buffer pointer through `[esi-0Ch]`, steps the pointer down by 0x18,
// then reads the first buffer through `[esi]`; the counter runs in edi from 3. Each 12-byte buffer is a {pointer, size, capacity} record
// whose inline destructor is `if (p) free(p)` (the members of the pair are destroyed in reverse declaration order, hence +0xc before +0).
// The sibling body @ 0x006B5D80 is the same class shape with the array at +0x1ac. The manifest label
// "CEngineWaterBackgroundSubPatch::OnPostRelocation" is propagated; the class is named by address.
// Other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling; link-fix only): 0x006B5D50 keeps `?Dtor_006b5b80@T@@QAEXXZ`.
//   The tracker keeps this row open until those callers are respelt to this name.
// TU: VC7.1 emits ??1CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ as a pick-any COMDAT in the landed row 0x006B6B30 (stdvector_Mfillinsert_006b6b30.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/6b/stdvector_Mfillinsert_006b6b30.cpp"
