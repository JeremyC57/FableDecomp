// std::pair<std::pair<CCharString, CCharString>, CSoundAtmosChannelLH*>::~pair() -- the compiler-generated destructor: destroys the two strings, the second first
// Leaf: ??1?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3F470; nothing in Fable.exe refers to it.
// Name: the element of CSoundManagerLH's atmos channel map, as in the landed 0x00A3FBC0 (__uninitialized_copy) and 0x00A3FDC0 (swap).
//   No PDB has this instance.
// Callee: CCharString::~CCharString 0x0099EAE0, for +0x04 and then +0x00.
// Form: the implicit destructor of the shared class with an emission harness, as the landed 0x00CB6000.
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
class CSoundAtmosChannelLH;
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit destructor (the row's leaf) as its COMDAT. Never called in the game.
typedef std::pair<std::pair<CCharString, CCharString>, CSoundAtmosChannelLH*> TDestroyed;
void EmitDestructor_00a3f470(TDestroyed* p)
{
    p->TDestroyed::~TDestroyed();
}
}
