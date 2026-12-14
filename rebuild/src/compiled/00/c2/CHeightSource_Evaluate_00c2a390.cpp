// CGridCursorWorld::GetTrackHeight(const SPosition2D& position) -- when a provider is attached (+0xD0) and the source is not disabled (+0xCC), return the provider's value at the position (its virtual slot 0, the position passed by value), else 0.0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A390, length 64 bytes (55 + int3 padding), __fastcall, `ret 4`, float result.
// Callers: 0x00C36F4A (adds the result to a +0x0C float) and 0x00C61ECF (stores it); both pass the address of a two-word local.
// Callee: the provider's virtual slot 0 (`call [edx]`) taking the two words by value (pushed +4 then +0) and returning a float.
// Name: no PDB name covers this object; the class, member and type names are descriptive (the catalog's
//   `Thiscall_GraphicsCallbackEvaluate` is descriptive too).
// Shape: the provider pointer is tested, then the disabled byte; the by-value 8-byte position is copied through esi/eax
//   (pushed high word first); the fallback is `fld [0.0f]`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c2a390 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetTrackHeight@CGridCursorWorld@@QAEMABUCGridCellKey@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: 00C36EA0 uses this spelling. Provider +D0, flag +CC, slot zero receives a by-value grid key.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_AUDIO_GRID_CURSOR_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CAmbientEvent.h"

float CGridCursorWorld::GetTrackHeight(const CGridCellKey& key)
{
    if (Provider && !ProviderDisabled)
        return Provider->GetHeight(key);
    return 0.0f;
}
