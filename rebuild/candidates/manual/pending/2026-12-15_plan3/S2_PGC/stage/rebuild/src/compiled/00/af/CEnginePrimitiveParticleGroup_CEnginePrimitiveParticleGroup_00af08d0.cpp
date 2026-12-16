// CEnginePrimitiveParticleGroup::CEnginePrimitiveParticleGroup(float, const C3DBoundingSphere&, bool, bool, EEngineEffectWaterStage, bool, bool, bool) -- primitive type 0x18: camera distance, render flags, water stage and bounding sphere
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF08D0, length 101 bytes. No callees.
// Leaf: ??0CEnginePrimitiveParticleGroup@@QAE@MABVC3DBoundingSphere@@_N1W4EEngineEffectWaterStage@@111@Z
// Name fix (PLAN3 S2_PGC, Ego_r.pdb + FableWin.pdb, as 0x00AEE560 binds it): the water stage parameter is the PDB enum
//   EEngineEffectWaterStage (MS forward enum, int-sized; the member keeps its long view), was `long` (`J`).
// Signature from Ego_r.pdb: ??0CEnginePrimitiveParticleGroup@@QAE@MABVC3DBoundingSphere@@_N1W4EEngineEffectWaterStage@@111@Z
// (8 stack words, `ret 20h`). Layout = PDB CEnginePrimitiveParticleGroup (0x2c): CEnginePrimitive base
// {Type +0, InterpolationSet +4, ThemeChannelDesc +8}, DistanceFromCam +0xc, ScreenDisplacement +0x10,
// ReadZBuffer +0x11, WaterStage +0x14, WaterEffect +0x18 (left uninitialised: no parameter feeds it),
// ZBufferWritable +0x19, ClipEffectToWeatherMask +0x1a, EnableDithering +0x1b, BSphere +0x1c.
// Shape: the base's inline constructor (default interpolation set 0) stores the zero word and the three channel
// bytes from one zero register; the bounding sphere is copied memberwise (C3DVector has a user copy
// constructor, so the implicit sphere copy goes member by member through one register per dword).

#include "engine/C3DVector.h"
class C2DVector { public:
    float X, Y;
    C2DVector(const C2DVector& other) : X(other.X), Y(other.Y) { }
};
class CRGBColour { public:                                      // the union's channel view: D3DCOLOR byte order
    unsigned char B, G, R, A;
    void Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { R = r; G = g; B = b; A = a; }
    CRGBColour(const CRGBColour& other) { Set(other.R, other.G, other.B, other.A); }
};

class CEnginePrimitiveThemeChannelDesc { public:                // 4 bytes (PDB)
    unsigned char ChannelIndex0, ChannelIndex1, ChannelBlendFactor, Pad;
    CEnginePrimitiveThemeChannelDesc() : ChannelIndex0(0), ChannelIndex1(0), ChannelBlendFactor(0) { }
};
class CEnginePrimitive { public:                                // 12 bytes (PDB)
    long                             Type;               // +0x00 EEnginePrimitiveType
    long                             InterpolationSet;   // +0x04 EEngineInterpolationSet
    CEnginePrimitiveThemeChannelDesc ThemeChannelDesc;   // +0x08
    CEnginePrimitive(long type, long interpolationSet = 0) : Type(type), InterpolationSet(interpolationSet) { }
};

class C3DBoundingSphere { public: C3DVector Center; float Radius; };
enum EEngineEffectWaterStage;                                  // MS forward enum (int-sized), the PDB parameter type

struct CEnginePrimitiveParticleGroup : CEnginePrimitive {
    float             DistanceFromCam;                   // +0x0c
    bool              ScreenDisplacement;                // +0x10
    bool              ReadZBuffer;                       // +0x11
    long              WaterStage;                        // +0x14 EEngineEffectWaterStage
    bool              WaterEffect;                       // +0x18
    bool              ZBufferWritable;                   // +0x19
    bool              ClipEffectToWeatherMask;           // +0x1a
    bool              EnableDithering;                   // +0x1b
    C3DBoundingSphere BSphere;                           // +0x1c   sizeof == 0x2c
    CEnginePrimitiveParticleGroup(float distanceFromCam, const C3DBoundingSphere& bSphere, bool screenDisplacement,
                                  bool readZBuffer, EEngineEffectWaterStage waterStage, bool zBufferWritable,
                                  bool clipEffectToWeatherMask, bool enableDithering);
};

CEnginePrimitiveParticleGroup::CEnginePrimitiveParticleGroup(float distanceFromCam, const C3DBoundingSphere& bSphere,
                                                             bool screenDisplacement, bool readZBuffer, EEngineEffectWaterStage waterStage,
                                                             bool zBufferWritable, bool clipEffectToWeatherMask,
                                                             bool enableDithering)
    : CEnginePrimitive(0x18)                             // ENGINE_PRIMITIVE_PARTICLE_GROUP
    , DistanceFromCam(distanceFromCam)
    , ScreenDisplacement(screenDisplacement)
    , ReadZBuffer(readZBuffer)
    , WaterStage(waterStage)
    , ZBufferWritable(zBufferWritable)
    , ClipEffectToWeatherMask(clipEffectToWeatherMask)
    , EnableDithering(enableDithering)
    , BSphere(bSphere)
{
}