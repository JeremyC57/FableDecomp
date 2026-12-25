// public: virtual void * __thiscall NTCScriptedControl::CActionPlayAnimation::`scalar deleting dtor'(unsigned int)
// Leaf: ??_GCActionPlayAnimation@NTCScriptedControl@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00905070.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("t", on)
class CCharString { public:
    void* PStringData;
    ~CCharString();                               // 0x0099EAE0
};
#include "engine/CBaseClassNonCopyable.h"
namespace NTCScriptedControl {
class CActionBase : public CBaseClassNonCopyable {   // 16 bytes (layout only)
public:
    unsigned char _pad04[0x10 - 4];
};
class CActionPlayAnimation : public CActionBase {
public:
    CCharString Name;                             // +0x10 (descriptive)
};
}
// forces the deleting destructor into the object; not part of the retail body
void* MakeOne_00905070() { return new NTCScriptedControl::CActionPlayAnimation; }
