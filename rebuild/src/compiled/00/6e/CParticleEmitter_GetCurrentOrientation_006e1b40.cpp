// CParticleEmitter::GetCurrentOrientation() const -- returns the emitter's orientation as a CRightHandedSet: Up = row 2 and Forward = row 1 of the current Transform
// Leaf: ?GetCurrentOrientation@CParticleEmitter@NParticleEngine@@QBE?AVCRightHandedSet@@XZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E1B40, length 78 bytes (`ret 4`: hidden result pointer).
// Callees: none (everything inline).
// Layout: Transform (CMatrix3x4: rows X, Y, Z, position) at +0xb0 in the retail emitter -- the PDB
// +0xbc less the 0xc the retail 12-byte vector and 16-byte CVectorMaps save; CParticleEmitter::
// SetOrientation (0x00AEDE60) writes the cross product into +0xb0..+0xb8 and the orientation's
// Forward into +0xbc.., so the rows read here (+0xbc.., +0xc8..) are Y (Forward) and Z (Up).
// engine/CParticleEmitter.h carries the PDB offset and an opaque matrix, so the class is modelled
// locally. PDB CRightHandedSet = { C3DVector Up; C3DVector Forward; }.
// Shape: CRightHandedSet(const C3DVector& up, const C3DVector& forward) built from two by-value row
// accessors (the matrix returns rows by value, arguments evaluated right to left): row 1 lands in
// the one 12-byte frame temporary (its Z goes through the frame as an integer, X/Y stay on the x87),
// row 2 is loaded straight onto the x87, and the memberwise C3DVector copy constructors store all
// six floats into the result (`fxch st(2)` + `fstp` chain).

#include "engine/C3DVector.h"

class CRightHandedSet { public:
    C3DVector Up;                                                         // +0x00
    C3DVector Forward;                                                    // +0x0c
    CRightHandedSet(const C3DVector& up, const C3DVector& forward) : Up(up), Forward(forward) {}
};

class CMatrix3x4 { public:
    C3DVector Row[4];
    C3DVector GetRow(long index) const { return Row[index]; }
};

// NF502 scope route: CParticleEmitter lives in NParticleEngine (the PDB spelling's scope)
namespace NParticleEngine { 
struct CParticleEmitter {
    virtual void v00();
    unsigned char _state[0xac];                                           // +0x04 .. +0xb0
    CMatrix3x4    Transform;                                              // +0xb0
    CRightHandedSet GetCurrentOrientation() const;
};
}
using NParticleEngine::CParticleEmitter;


CRightHandedSet NParticleEngine::CParticleEmitter::GetCurrentOrientation() const
{
    return CRightHandedSet(Transform.GetRow(2), Transform.GetRow(1));
}
// Naming (NF502 scope route, R499-5): CParticleEmitter moved into NParticleEngine from the PDB spelling (was ?GetCurrentOrientation@CParticleEmitter@@QBE?AVCRightHandedSet@@XZ); body unchanged
