// CParticleProgram::PrepareForRendering(C4DVector*, CParticleSimulation*, float, float) -- fill the render vertices: the fixed (non-simulated) positions first, then the simulated ones interpolated between the saved and current simulation states, blended towards the initial simulation when the blend is significant
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE1600, length 181 bytes (`ret 10h`; the 4-argument overload).
// Leaf: ?PrepareForRendering@CParticleProgram@@QAEXPAVC4DVector@@AAVCParticleSimulation@@MM@Z
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ?PrepareForRendering@CParticleProgram@@QAEXPAVC4DVector@@PAVCParticleSimulation@@MM@Z respelled to the PDB spelling ?PrepareForRendering@CParticleProgram@@QAEXPAVC4DVector@@AAVCParticleSimulation@@MM@Z (the one the
//   table binds here; no engine header declares this overload). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Callees: the 8-argument vector interpolation @ 0x00A5BBA0 and NVectorMath::GFInterpolateVectors @ 0x00A5B870 (__cdecl, labels
//          both "GFInterpolateVectors"; strides 16). Global: 1e-4f @ 0x0129BA3C (ordered greater-than test).
// Layout: engine/CParticleProgram.h is the PDB layout with 16-byte CArrays and a 0x14-byte vector map; the retail
// containers are 12 / 0x10 bytes, so NonSimCount/NonSimPositions sit at +0xbc/+0xc0 and SimGroups/NonSimGroups at
// +0xfc/+0x108 (modelled locally). The initial simulation's Positions is at +0x24.
// Shape: the non-sim copy is the inline SGI random-access copy (n = (last - first), 16-byte elements; the result
// pointer runs in a copy so the argument is re-read after the loop).
#include "fable_compiler.h"
class C4DVector { public: float X, Y, Z, W; };
class CMatrix4x4;
class C3DGroup2;
class C3DAnimationBlendState;
class C3DAnimationManager;
class C3DVector;
class C3DMesh2;
class CMovableResourceMemoryPool;

template<class T> class CArray { public:                  // retail CArray<T>: three pointers
    T* m_pData;
    T* m_pLast;
    T* m_pEnd;
};

namespace NVectorMath {                         // Ego_r.pdb / FableWin.pdb: both overloads live in NVectorMath (donor order 0x00BD5D90 / 0x00BD60F0 = retail 0x00A5B870 / 0x00A5BBA0)
// Interpolate `count` vectors from `from` towards `to` by `t` into `out` (strides in bytes).
void __cdecl GFInterpolateVectors(C4DVector* out, unsigned long outStride, const C4DVector* from, unsigned long fromStride,
                                          const C4DVector* to, unsigned long toStride, unsigned long count, float t);   // 0x00A5BBA0 (Ego_r.pdb ?GFInterpolateVectors@NVectorMath@@YAXPAVC4DVector@@KPBV2@K1KKM@Z)
// Blend `count` vectors of `out` towards `to` by `t` in place.
void __cdecl GFInterpolateVectors(C4DVector* out, unsigned long outStride, const C4DVector* to, unsigned long toStride,
                                 unsigned long count, float t);                                                      // 0x00A5B870 (Ego_r.pdb ?GFInterpolateVectors@NVectorMath@@YAXPAVC4DVector@@KPBV2@KKM@Z)
}

extern const float DELTA_NOTIONAL_ZERO;            // 0x0129BA3C (1e-4f)

class CParticleSimulation { public:                       // Ego_r.pdb, retail 0x80 bytes
    void*         __vftable;                       // +0x00
    unsigned char RenderData[8];                   // +0x04 CCountedPointer<CParticleSimulationRenderData>
    float         Timestep;                        // +0x0c
    bool          TimestepChanged;                 // +0x10
    float         TimestepMultiplier;              // +0x14
    unsigned long Size;                            // +0x18
    C4DVector*    Positions;                       // +0x1c
    C4DVector*    LastPositions;                   // +0x20
    C4DVector*    SavedPositions;                  // +0x24
    C4DVector*    Accelerations;                   // +0x28
    float*        SimulationAlphas;                // +0x2c
    unsigned char _rest[0x50];                     // +0x30 .. +0x80
};

template<class In, class Out> FABLE_FORCEINLINE Out CopyVectors(In first, In last, Out result)
{
    for (long n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

class CParticleProgram {
public:
    void*               __vftable;                 // +0x00
    unsigned char       _base04[4];                // +0x04
    CParticleSimulation InitialSimulation;         // +0x08
    unsigned char       ExportParticles[0x10];     // +0x88 CVectorMap<CCharString, unsigned long>
    CArray<void>        RenderTris;                // +0x98
    CArray<void>        RenderQuads;               // +0xa4
    CArray<void>        RenderVertices;            // +0xb0
    unsigned long       NonSimCount;               // +0xbc
    C4DVector*          NonSimPositions;           // +0xc0
    CArray<void>        IndexedTextureCoords;      // +0xc4
    CArray<C4DVector>   TempVertexPositions;       // +0xd0
    CArray<long>        ParticleIndices;           // +0xdc
    CArray<long>        VertexIndices;             // +0xe8
    bool                BezierEnable;              // +0xf4
    float               AveragePatchSize;          // +0xf8
    CArray<C3DGroup2>   SimGroups;                 // +0xfc
    CArray<C3DGroup2>   NonSimGroups;              // +0x108
    void PrepareForRendering(C4DVector* vertices, CParticleSimulation& simulation, float simulationInterpolate, float initialBlend);
};

void CParticleProgram::PrepareForRendering(C4DVector* vertices, CParticleSimulation& simulation, float simulationInterpolate, float initialBlend)
{
    CopyVectors(NonSimPositions, NonSimPositions + NonSimCount, vertices);
    NVectorMath::GFInterpolateVectors(vertices + NonSimCount, sizeof(C4DVector), simulation.SavedPositions, sizeof(C4DVector),
                                  simulation.Positions, sizeof(C4DVector), simulation.Size, simulationInterpolate);
    if (initialBlend > DELTA_NOTIONAL_ZERO)
        NVectorMath::GFInterpolateVectors(vertices + NonSimCount, sizeof(C4DVector), InitialSimulation.Positions, sizeof(C4DVector),
                             simulation.Size, initialBlend);
}