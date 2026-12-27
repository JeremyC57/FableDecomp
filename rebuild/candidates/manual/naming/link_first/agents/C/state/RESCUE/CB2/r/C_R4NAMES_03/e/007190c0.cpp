// public: virtual void * __thiscall NTCScriptedControl::CActionTalkedTo::`scalar deleting dtor'(unsigned int)
// Leaf: ??_GCActionTalkedTo@NTCScriptedControl@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007190C0.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("t", on)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
#include "engine/CBaseClassNonCopyable.h"
class CThing;
namespace NTCScriptedControl {
class CActionBase : public CBaseClassNonCopyable {   // 12 bytes (layout only)
public:
    unsigned char _pad04[0x0c - 4];
};
class CActionTalkedTo : public CActionBase {
public:
    CBaseIntelligentPointer PThing;               // +0x0C (descriptive)
    CScriptThing Target;                          // +0x14 (descriptive)
};
}
// forces the deleting destructor into the object; not part of the retail body
void* MakeOne_007190c0() { return new NTCScriptedControl::CActionTalkedTo; }
