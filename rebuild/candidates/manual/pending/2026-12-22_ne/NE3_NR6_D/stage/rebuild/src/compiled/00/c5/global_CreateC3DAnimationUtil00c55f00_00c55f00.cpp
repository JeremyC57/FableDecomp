// CSalOpenAL::CreateReverb() -- `new` of the EAX reverb object (0x220 bytes through CodaMalloc, constructor 0x00C71710)
// Leaf: ?CreateReverb@CSalOpenAL@@UAEPAVCSalBaseReverb@@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C55F00, 89 bytes; EH-framed so that a throwing constructor frees the block.
// Name: descriptive, one source (GameCODA SDK 2.10 CODAApi.lib, SalOpenAL.obj ??_7CSalOpenAL@@6B@): slot 6 of the class table 0x012B8C18.
// The object's class keeps the constructor's landed name CAudioContextEAX (0x00C71710).
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#include "engine/CSalOpenAL.h"

extern "C" void* __cdecl CodaMalloc(unsigned int size);   // 0x00C3C360
extern "C" void __cdecl CodaFree(void* p);                // 0x00C3C370
class CAudioContextEAX {
    unsigned char _body[0x220];
public:
    static void* __cdecl operator new(unsigned int size) { return CodaMalloc(size); }
    static void __cdecl operator delete(void* p) { CodaFree(p); }
    CAudioContextEAX();                                   // 0x00C71710
};

CSalBaseReverb* CSalOpenAL::CreateReverb()
{
    return (CSalBaseReverb*)new CAudioContextEAX;
}
