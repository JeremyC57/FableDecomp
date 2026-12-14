// bind2nd_std::greater_long_,long_ @ 00c20440
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C1BBD0 ?Set18@CSoundPlayParameters@@QAEXJ@Z (was ?add@Inner@@QAEXJ@Z)
// __fastcall(void* self, long arg):
//   mov eax,[esp+4]; push esi; mov esi,ecx; push eax;
//   lea ecx,[esi+8]; call 0xc1bbd0;   (helper, ecx=self+8, one stack long arg)
//   or dword[esi],0x20; pop esi; ret 4
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   member => __fastcall: ecx=this, one stack long arg
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c20440 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetLoopCount@CSoundPlayParameterOverride@@QAEXH@Z
// Flags: /O2 /Oy /W3
// Descriptive: LHA option field at 00C27C10 and packed receiver at +8.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#include "libpk/CSoundPlayParameterOverride.h"

void CSoundPlayParameterOverride::SetLoopCount(int value)
{
    Params.SetLoopCount(value);
    WhichParams |= 0x20;
}
