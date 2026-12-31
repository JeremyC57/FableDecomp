// Leaf: _CODA_ListenerSetPosition@8
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C338C0, length 45 bytes (+ int3 padding).
// Callee: CTrackedTransform_00c40450::SetPosition(const CTrackedVector&) @ 0x00C40450 (stores the
// three floats at +0x0c when they differ and sets the 0x8000 dirty bit at +0x48; the manifest's
// a CArray at +0x0c). `this` is not used: a two-argument __fastcall whose body only touches its
// arguments (`ret 8`). The 12-byte temporary is built in the frame with three dword moves
// (through ecx/edx/eax) and passed by address. The sibling @ 0x00C338F0 forwards to the
// second setter @ 0x00C404A0 (+0x18, dirty bit 0x10000).
// CODA_ListenerSetPosition(CHANDLE hListener, const CVECTOR* pvPosition) -- C API of the sound library: sets the position of the listener.
// Name (one source: GameCODA SDK 2.10, CODA/include/CODA.h). `__stdcall`, two arguments, `ret 8`.
#define FABLE_RETAIL_CODA_LISTENER_API_ONE
#include "engine/CodaPositionApi.h"

struct CTrackedVector {                        // the setter's argument
    CVECTOR Value;
    CTrackedVector(const CVECTOR& value) : Value(value) { }
};

struct CTrackedTransform_00c40450 {
    void SetPosition(const CTrackedVector& position);     // 0x00C40450
};

extern "C" void FABLE_STDCALL CODA_ListenerSetPosition(CHANDLE hListener, const CVECTOR* pvPosition)
{
    static_cast<CTrackedTransform_00c40450*>(hListener)->SetPosition(CTrackedVector(*pvPosition));
}
