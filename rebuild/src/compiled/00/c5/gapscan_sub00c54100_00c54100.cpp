// CSalSwReverb::IsSoftware() const -- true
// Leaf: ?IsSoftware@CSalSwReverb@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C54100, `mov al,1 ; ret`; slot 3 of the class table 0x012B89C8.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSwReverb.obj defines the symbol, in the same slot (one source, descriptive line).
#include "rebuild_abi.h"
#include "engine/CSalSwReverb.h"

bool CSalSwReverb::IsSoftware() const
{
    return true;
}
