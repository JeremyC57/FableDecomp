// Leaf: ?DrawEmoteTypeText@CTCEmoteIcon@@ABEXABVCEnginePrimitivePrepareInfo@@@Z
// CTCEmoteIcon::DrawEmoteTypeText(const CEnginePrimitivePrepareInfo& info) -- within 24 units of the camera, draw the emote text in white half a unit above the thing's static focal point, scaled 1.4x the emote scale
// Retry 10b (combined getter sweep, FIXES B-15): the graphic appearance and the emote font are read through inline getters (`ParentThing->GetGraphicAppearance()`, `PeekComponent()->GetEmoteFont()`); plain member reads give the parked register difference.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071AB20, 244 bytes (+ int3 padding), `ret 4`.
// Callees: CTCBase::GetCamera @ 0x00686A80 (`[g_pMainGameComponent]+0x24`, the world's current camera; manifest
//   "CViewBase::GetDisplayEngine" is propagated), CThing::GetPosition @ 0x004C73D0, the camera's virtual slot 8 (+0x20,
//   position by value through a hidden pointer), CTCGraphicAppearance::GetStaticFocalPosIfLoaded(C3DVector*) @
//   0x004C11F0, CTCBase::GetGameSubsystem @ 0x00686D60 (its +0x16144 font), CEnginePrimitiveText(unsigned __int64,
//   const C3DVector&, float, const CWideString&, const CFontBank&, const CRGBColour&, bool, EEngineInterpolationSet) @
//   0x004C3120, the prepare info's primitive renderer (+0x34) virtual slot 20 (+0x50, add the primitive),
//   ~CWideString @ 0x0099B510 (the text primitive's only non-trivial member).
// Globals: 576.0f @ 0x01265AB0 (24 squared), 1.4f @ 0x01265AAC, the emote text height 0.5f @ 0x01381044 (an extern
//   float variable, named descriptively).
// Layout = Ego_r.pdb CTCEmoteIcon (no retail shift): EmoteText +0x10, EmoteScale +0x18; CThing 64-bit UID +0x18, the
//   appearance TC +0x64.
// Shape: camera and position are named locals fetched in that order (the landed CThingAICreature::
//   WorldUpdateBulletTime 0x0082FD90); `(camPos - pos).GetLengthSquared() < 576` as one expression (the Z*Z term first);
//   the focal point reuses the camera temporary's frame words; the font is a named local fetched first; the text
//   primitive is a named local built from the white CRGBColour temporary and handed to the renderer.
extern float g_EmoteTextHeight;                 // 0x01381044 (0.5f)
class C3DVector { public:
    float X, Y, Z;
    C3DVector() { }
    C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) { }
    C3DVector(const C3DVector& v) : X(v.X), Y(v.Y), Z(v.Z) { }
    C3DVector operator-(const C3DVector& v) const { return C3DVector(X - v.X, Y - v.Y, Z - v.Z); }
    float GetLengthSquared() const { float s = Z * Z; s += Y * Y; s += X * X; return s; }
};
class CRGBColour { public:                             // D3DCOLOR byte order
    unsigned char B, G, R, A;
    void Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { R = r; G = g; B = b; A = a; }
    CRGBColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { Set(r, g, b, a); }
};
class CWideString { public:
    void* PStringData;
    ~CWideString();                             // 0x0099B510
};
class CFontBank;
// NF108 (2026-11-19, q4702): the constructor's last parameter is EEngineInterpolationSet (Ego_r.pdb + FableWin.pdb), was long.
#include "engine/EEngineInterpolationSet.h"
class CEnginePrimitiveText { public:                   // 0x2c bytes
    unsigned char _base[0x20];
    CWideString   Text;                         // +0x20
    CFontBank*    PFont;                        // +0x24
    bool          ScaleIn3D;                    // +0x28
    CEnginePrimitiveText(unsigned __int64 handle, const C3DVector& pos, float scale, const CWideString& text,
                         const CFontBank& font, const CRGBColour& colour, bool scaleIn3D, EEngineInterpolationSet interpolationSet);   // 0x004C3120
};
class CEnginePrimitiveRenderer { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void AddPrimitive(const CEnginePrimitiveText& primitive);   // slot 20 (+0x50)
};
class CEnginePrimitivePrepareInfo { public:
    unsigned char _pad00[0x34];
    CEnginePrimitiveRenderer* PRenderer;        // +0x34
};
class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual C3DVector GetPosition() const;      // slot 8 (+0x20)
};
// wfn2 WN2A (2026-12-01; NF544-1 row-local respell, header-exact): 0x004C11F0 is ?GetStaticFocalPosIfLoaded@CTCGraphicAppearance@NGraphicAppearance@@QBE_NAAVC3DVector@@@Z
//   (Ego_r + FableWin; engine/NGraphicAppearance_CTCGraphicAppearance.h FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL declares exactly this: const,
//   output by reference -- R489-3: the row passes its own local), was the global stand-in ?GetStaticFocalPosIfLoaded@CTCGraphicAppearance@@QAE_NPAVC3DVector@@@Z.
//   The header cannot be included over this row's local C3DVector / CTCBase models (probe zi0071ab20: C2011).
namespace NGraphicAppearance {
class CTCGraphicAppearance { public:
    bool GetStaticFocalPosIfLoaded(C3DVector& position) const;   // 0x004C11F0
};
}
using NGraphicAppearance::CTCGraphicAppearance;
class CThing { public:
    unsigned char _pad00[0x18];
    unsigned __int64 UID;                       // +0x18
    unsigned char _pad20[0x64 - 0x20];
    CTCGraphicAppearance* PGraphicAppearance;   // +0x64
    CTCGraphicAppearance* GetGraphicAppearance() const { return PGraphicAppearance; }
    const C3DVector& GetPos() const;    // 0x004C73D0
};
class CMainGameComponent { public:
    unsigned char _pad00[0x16144];
    CFontBank* EmoteFont;                       // +0x16144
    CFontBank* GetEmoteFont() const { return EmoteFont; }
};
class CTCBase
{
public:
    virtual void v00();
protected:
    const CWorld& PeekWorld() const;   // 0x00686A80
    const CMainGameComponent& PeekComponent() const;   // 0x00686D60
};

class CTCEmoteIcon : public CTCBase { public:
    CThing* ParentThing;                        // +0x04 (CTCBase)
    unsigned char _pad08[0x0c - 0x08];
    long        ActiveTimer;                    // +0x0c
    CWideString EmoteText;                      // +0x10
    long        EmoteIcon;                      // +0x14
    float       EmoteScale;                     // +0x18
    private:
    void DrawEmoteTypeText(const CEnginePrimitivePrepareInfo& info) const;
    public:
};

void CTCEmoteIcon::DrawEmoteTypeText(const CEnginePrimitivePrepareInfo& info) const
{
    const CWorld* camera = (&PeekWorld());
    const C3DVector& pos = ParentThing->GetPos();
    if ((camera->GetPosition() - pos).GetLengthSquared() < 576.0f) {
        C3DVector focal;
        if (ParentThing->GetGraphicAppearance()->GetStaticFocalPosIfLoaded(focal)) {
            focal.Z += g_EmoteTextHeight;
            CFontBank* font = PeekComponent().GetEmoteFont();
            CEnginePrimitiveText text(ParentThing->UID, focal, EmoteScale * 1.4f, EmoteText, *font,
                                      CRGBColour(255, 255, 255, 255), true, ENGINE_INTERPOLATION_SET_ALWAYSUPDATE);
            info.PRenderer->AddPrimitive(text);
        }
    }
}