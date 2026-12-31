// Leaf: _CODA_ListenerSetOrientation@12
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C33920, length 74 bytes.
// ecx never read on entry) of the 0x00C3xxxx module, called from 0x00C1C316. Shape: VC evaluates the two temporary
// arguments right to left, so the THIRD argument is copied first (into [esp]) and the second into [esp+0Ch]; each copy goes
// through three registers. The copies need C3DVector's memberwise user copy constructor: with it the z word is stored
// first and eax is reused for the second source pointer (a POD C3DVector, or named locals, allocate ecx/edx/eax differently).
// CODA_ListenerSetOrientation(CHANDLE hListener, const CVECTOR* pvFront, const CVECTOR* pvTop) -- C API of the sound library: sets the front and top vectors of the listener.
// Name (one source: GameCODA SDK 2.10, CODA/include/CODA.h). Callee: CCodaListener::SetOrientation 0x00C404F0.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODALISTENER_SETORIENTATION_ONE
#define FABLE_RETAIL_CODA_LISTENER_API_ONE
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"
#include "engine/CodaPositionApi.h"

extern "C" void FABLE_STDCALL CODA_ListenerSetOrientation(CHANDLE hListener, const CVECTOR* pvFront, const CVECTOR* pvTop)
{
    static_cast<CCodaListener*>(hListener)->SetOrientation(CCodaVector(*pvFront), CCodaVector(*pvTop));
}
