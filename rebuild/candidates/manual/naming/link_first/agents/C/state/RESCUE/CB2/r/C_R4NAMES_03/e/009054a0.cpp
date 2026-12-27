// public: virtual void * __thiscall NTCScriptedControl::CActionFollowCreature::`scalar deleting dtor'(unsigned int)
// Leaf: ??_GCActionFollowCreature@NTCScriptedControl@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009054A0.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("t", on)
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CBaseClassNonCopyable.h"
namespace NTCScriptedControl {
class CActionBase : public CBaseClassNonCopyable {   // 16 bytes (layout only)
public:
    unsigned char _pad04[0xc - 4];
};
class CActionFollowCreature : public CActionBase {
public:
    CScriptThing Target;                          // +0x0C (descriptive)
};
}
// forces the deleting destructor into the object; not part of the retail body
void* MakeOne_009054a0() { return new NTCScriptedControl::CActionFollowCreature; }
