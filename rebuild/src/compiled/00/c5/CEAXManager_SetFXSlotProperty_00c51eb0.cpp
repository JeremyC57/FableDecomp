// CCodaEAX::SetEAX4FXSlot(unsigned int slot, unsigned int id, void* data, unsigned int size, EAXSOURCE_tag* source) -- write an EAX 4 effect-slot property through the listener and process the changes it returns
// Leaf: ?SetEAX4FXSlot@CCodaEAX@@AAEHIIPAXIPAUEAXSOURCE_tag@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C51EB0, 74 bytes, thiscall `ret 14h`, one local (`push ecx`).
// Name: GameCODA SDK 2.10 CODAApi.lib CodaEAX.obj, private: the same two calls in the same order on the same members; it returns 0 there, the
//   setter's result here. No direct caller in the image.
// Callees: CEAXListener::EAX4FXSlot 0x00C68F90 (rejects a slot of 4 or more with -3), ProcessChanges 0x00C51A20.
// Shape: the change list starts empty (`mov [esp+1Ch],0` between the pushes and the call), the result waits in edi over the
//   second call, which runs whatever the setter returned.
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

int CCodaEAX::SetEAX4FXSlot(unsigned int slot, unsigned int id, void* data, unsigned int size, EAXSOURCE_tag* source)
{
    _CHANGES* changes = 0;
    int result = m_pEAXListener->EAX4FXSlot(slot, id, data, size, &changes);
    ProcessChanges(changes, source);
    return result;
}
