// std::vector::resize(unsigned int new_size) -- STLport vector<CLipSyncDataBankEntry>::resize(n): resize the lip-sync entry list to n entries, filling with an empty entry (no data, zero duration)
// Leaf: ?resize@?$vector@VCLipSyncDataBankEntry@@V?$allocator@VCLipSyncDataBankEntry@@@std@@@std@@QAEXI@Z
// Flags: /Gr
// Calling convention: the range helpers of this unit (0x00A43500, 0x00A43630, 0x00A43720, 0x00A43890, 0x00A438E0, 0x00A43A00) take first / last in ecx / edx.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A43FF0, 39 bytes, thiscall on the vector, `ret 4`.
// Identity: FableWin.pdb ?resize@?$vector@VCLipSyncDataBankEntry@@...@@QAEXI@Z; no direct call site in the image (xref:
//   0 calls / 0 references); its callee is the two-argument resize that CLipSyncDataBank::NotifyEntryAdded 0x00A42DF0 /
//   NotifyBankSize 0x00A42E70 call on CLipSyncDataBank::Entries (CArray<CLipSyncDataBankEntry>).
// Callees: vector<CLipSyncDataBankEntry>::resize(n, const CLipSyncDataBankEntry&) 0x00A43F20 (out of line).
// Layout: Ego_r.pdb CLipSyncDataBankEntry (8 bytes): Data CIVCountedPointer<CLipSyncDataBankEntry::CData> +0,
//   Duration float +4; FableWin.pdb lists its user default constructor.
// Shape: STLport 4.x `void resize(size_type n) { resize(n, _Tp()); }` with the two-argument resize out of line: the
//   temporary's null pointer and 0.0f duration are immediate stores after the pushes. The CIVCountedPointer release
//   (the 0x00A43A00 form) folds away as in retail because the two-argument resize stands in view with its STLport body (stlport/fable_containers.h, equal to
//   0x00A43F20), which never writes through the value reference; declaration-only, VC7.1 re-tests the pointer after the call (66 v 39 bytes).
// Label correction: catalogued as `vector<EWeaponClass>::_Umove<EWeaponClass*>` (propagated); the body is
//   vector<CLipSyncDataBankEntry>::resize(n).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_CLIPSYNCDATABANKENTRY_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "rebuild_abi.h"
#include "engine/CLipSyncDataBankEntry.h"
#include "stlport/fable_containers.h"

template void std::vector<CLipSyncDataBankEntry>::resize(size_type);
