// CEnginePrimitiveText::CEnginePrimitiveText(unsigned __int64, const C3DVector&, float, const CWideString&, const CFontBank&, const CRGBColour&, bool, EEngineInterpolationSet) -- primitive type 5: position, scale, colour, copied text, font and 3D-scaling flag
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C3120, length 117 bytes.
// Callees: 0x0099B720 CWideString::CWideString(const CWideString&) (the text member's copy constructor).
// Signature from Ego_r.pdb: ??0CEnginePrimitiveText@@QAE@_KABVC3DVector@@MABVCWideString@@ABVCFontBank@@ABVCRGBColour@@_NW4EEngineInterpolationSet@@@Z
// (9 stack words, `ret 24h`); the 64-bit primitive handle is not stored. Layout = PDB CEnginePrimitiveText
// (0x2c): CEnginePrimitive base {Type +0, InterpolationSet +4, ThemeChannelDesc +8}, Pos +0xc, Scale +0x18,
// Colour +0x1c, Text +0x20 (CWideString: one data pointer), PFont +0x24, ScaleIn3D +0x28.
// Shape: base inline constructor (interpolation set argument, type immediate, zero channel bytes), the vector
// copied memberwise, the colour through the inline Set(r, g, b, a) copy (its four byte stores are scheduled
// around the push of the string argument), the out-of-line CWideString copy constructor, then the font
// pointer (a reference parameter stored by address) and the flag; `this` is kept in esi across the call.

// NF108 (2026-11-19, q4702): the last parameter is EEngineInterpolationSet (Ego_r.pdb + FableWin.pdb), was long: in-place respelling of the
//   row's pre-existing local model with the shared engine/EEngineInterpolationSet.h.
// Leaf: ??0CEnginePrimitiveText@@QAE@_KABVC3DVector@@MABVCWideString@@ABVCFontBank@@ABVCRGBColour@@_NW4EEngineInterpolationSet@@@Z
#include "engine/C3DVector.h"
#include "engine/EEngineInterpolationSet.h"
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

class CWideString { public:                                     // 4 bytes: PStringData
    void* PStringData;
    CWideString(const CWideString& other);               // 0x0099B720
};
class CFontBank;

class CEnginePrimitiveText : public CEnginePrimitive { public:
    C3DVector   Pos;                                     // +0x0c
    float       Scale;                                   // +0x18
    CRGBColour  Colour;                                  // +0x1c
    CWideString Text;                                    // +0x20
    CFontBank*  PFont;                                   // +0x24
    bool        ScaleIn3D;                               // +0x28   sizeof == 0x2c
    CEnginePrimitiveText(unsigned __int64 handle, const C3DVector& pos, float scale, const CWideString& text,
                         const CFontBank& font, const CRGBColour& colour, bool scaleIn3D, EEngineInterpolationSet interpolationSet);
};

inline CEnginePrimitiveText::CEnginePrimitiveText(unsigned __int64 handle, const C3DVector& pos, float scale,
                                           const CWideString& text, const CFontBank& font,
                                           const CRGBColour& colour, bool scaleIn3D, EEngineInterpolationSet interpolationSet)
    : CEnginePrimitive(5, interpolationSet)              // ENGINE_PRIMITIVE_TEXT
    , Pos(pos)
    , Scale(scale)
    , Colour(colour)
    , Text(text)
    , PFont(const_cast<CFontBank*>(&font))
    , ScaleIn3D(scaleIn3D)
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor(unsigned __int64 a0, class C3DVector const & a1, float a2, class CWideString const & a3, class CFontBank const & a4, class CRGBColour const & a5, bool a6, enum EEngineInterpolationSet a7) { return new CEnginePrimitiveText(a0, a1, a2, a3, a4, a5, a6, a7); }
#pragma inline_depth()
}
