// CIDrawEnvironment::CIDrawEnvironment() -- the constructor that the compiler makes: the base, then the class table
// Leaf: ??0CIDrawEnvironment@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B2A70, 18 bytes. Nothing in Fable.exe calls it. Class table stored: 0x0125D4E4 (RTTI .?AVCIDrawEnvironment@@).
// Name: FableWin.pdb and Ego_d.pdb.
// The table has two slots: the destructor and PeekInterpolatedParams, pure.
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
#define FABLE_RETAIL_CIDRAWENVIRONMENT_BASE
#include "engine/CIDrawEnvironment.h"

namespace {   // Fidelity: scaffolding, not retail (never called): two members of a derived class make VC7.1 write the constructor
class CDrawn : public CIDrawEnvironment {
public:
    CDrawn();
    virtual const CIDrawEnvironmentParams& PeekInterpolatedParams() const;
};
#pragma inline_depth(0)
CDrawn::CDrawn() { }
#pragma inline_depth()
}
