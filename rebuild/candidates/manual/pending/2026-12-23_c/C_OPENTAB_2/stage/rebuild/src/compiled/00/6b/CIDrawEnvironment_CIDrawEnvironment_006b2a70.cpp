// CIDrawEnvironment::CIDrawEnvironment() -- the constructor that the compiler makes: the base, then the class table
// Leaf: ??0CIDrawEnvironment@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B2A70, 18 bytes. Nothing in Fable.exe calls it. Class table stored: 0x0125D4E4 (RTTI .?AVCIDrawEnvironment@@).
// Name: FableWin.pdb and Ego_d.pdb.
// The table has two slots: the destructor and PeekInterpolatedParams, pure.
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
#define FABLE_RETAIL_CIDRAWENVIRONMENT_BASE
#include "engine/CIDrawEnvironment.h"
namespace {   // Fidelity: scaffolding, not retail (never called): two derived classes. The first names the class table under the command line's setting, so the deleting destructor
              // 0x006B2AD0 is compiled for speed and has the destructor expanded (it calls 0x0099A300 itself); the second is compiled for size and makes VC7.1 write the constructor; novtable: no table of its own.
class CNamed : public CIDrawEnvironment {
public:
    CNamed() { }
    virtual const CIDrawEnvironmentParams& PeekInterpolatedParams() const;
};
class __declspec(novtable) CDrawn : public CIDrawEnvironment {
public:
    CDrawn();
    virtual const CIDrawEnvironmentParams& PeekInterpolatedParams() const;
};
#pragma optimize("s", on)
CDrawn::CDrawn() { }
#pragma optimize("", on)
}
