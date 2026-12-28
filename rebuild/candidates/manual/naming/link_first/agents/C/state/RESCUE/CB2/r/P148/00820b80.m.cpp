// Leaf: ?ApplyScriptedMapBrush@CMap@@QAEXABVCCharString@@_N@Z
// CMap::ApplyScriptedMapBrush(const CCharString& name, bool overTime) -- queue a scripted map brush as an update area (timer + name) and, when it is applied at once (or its creation time fits in one frame), apply it fully and zero the new area's timer
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00820B80, length 194 bytes (`ret 8`).
// Callees: CMap::GetScriptedMapBrush @ 0x0081E960, CScriptedMapBrush::GetGameArea @ 0x0082E280 (result unused) and GetBrushName @ 0x0082E250
// (both labelled CModeBlock::GetAnimFilter), CCharString copy ctor @ 0x0099EC30, ~CCharString @ 0x0099EAE0,
// vector<CScriptedMapBrushUpdateArea>::_M_insert_overflow @ 0x00826450, CMap::ApplyScriptedMapBrushUpdate(float, CScriptedMapBrush*) @ 0x008203A0,
// the frame-rate global @ 0x01375550 (long), the 1.0f pool constant @ 0x0122DED8.
// Layout: retail CMap = Ego_r.pdb - 8 after the 4-byte retail list: ScriptedMapBrushUpdateAreas (STLport vector, 12 bytes) +0x10;
// CScriptedMapBrush = PDB - 0x10: GameArea +0x38, BrushName +0x48, CreationTimeSeconds +0x4C. No engine header for CMap.
// Shape: the creation time is a named float parked in the dead `name` argument slot across the GetBrushName call; the update area is a
// stack temporary pushed with the inline STLport push_back (placement copy, else _M_insert_overflow with the __false_type tag).
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
class CCharString { public:
    void* PStringData;
    CCharString(const CCharString& other);      // 0x0099EC30
    ~CCharString();                             // 0x0099EAE0
};
class C2DBoxI { public: long X0, Y0, X1, Y1; };
class CScriptedMapBrush { public:
    unsigned char _pad00[0x38];
    C2DBoxI       GameArea;                     // +0x38
    unsigned char _pad48[0x4];
    float         CreationTimeSeconds;          // +0x4c
    const C2DBoxI& GetGameArea() const;         // 0x0082E280
    const CCharString& GetBrushName() const;    // 0x0082E250
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
class CMap { public:
    class CScriptedMapBrushUpdateArea { public:  // 8 bytes
        float       Timer;
        CCharString Name;
        CScriptedMapBrushUpdateArea(float timer, const CCharString& name) : Timer(timer), Name(name) { }
        FABLE_FORCEINLINE CScriptedMapBrushUpdateArea(const CScriptedMapBrushUpdateArea& o) : Timer(o.Timer), Name(o.Name) { }
    };
    void*             __vftable;                // +0x00
    unsigned char     _pad04[0xc];
    std::vector<CScriptedMapBrushUpdateArea> ScriptedMapBrushUpdateAreas;   // +0x10
    CScriptedMapBrush* GetScriptedMapBrush(const CCharString& name);   // 0x0081E960
    void ApplyScriptedMapBrushUpdate(float amount, CScriptedMapBrush* brush);   // 0x008203A0
    void ApplyScriptedMapBrush(const CCharString& name, bool overTime);
};
void* FindRef_CMap_GetScriptedMapBrush_1();   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it only writes a word through the reference parameter inline, so
// VC7.1 knows the caller's address-taken local does not escape the call.
#pragma auto_inline(off)
__declspec(noinline) CScriptedMapBrush* CMap::GetScriptedMapBrush(const CCharString& name)
{
    void* p = FindRef_CMap_GetScriptedMapBrush_1();
    if (!p)
        return 0;
    *(void**)&name = p;
    return 0;
}
#pragma auto_inline(on)
void* FindRef_CMap_ApplyScriptedMapBrushUpdate_0();   // stand-in callee of the stand-in body below
// Stand-in body (the real one is out of line in retail): it only writes a word through the reference parameter inline, so
// VC7.1 knows the caller's address-taken local does not escape the call.
#pragma auto_inline(off)


void CMap::ApplyScriptedMapBrushUpdate(float amount, CScriptedMapBrush* brush)
{
    const C2DBoxI& area = brush->GetGameArea();
    C2DBoxI box = area;
    ++box.TLX;
    ++box.TLY;
    long centreX = box.BRX - (box.BRX - box.TLX) / 2;
    long centreY = box.BRY - (box.BRY - box.TLY) / 2;
    float invRadius = 1.0f / C2DVector((float)(centreX - box.BRX), (float)(centreY - box.BRY)).GetLength();
    if (fabs(amount - 1.0f) > 1e-4f) {
        for (long y = box.TLY; y < box.BRY; ++y) {
            for (long x = box.TLX; x < box.BRX; ++x) {
                float distance = C2DVector((float)(x - centreX), (float)(y - centreY)).GetLength() * invRadius;
                float falloff = 1.0f - distance;
                falloff = falloff * falloff;
                float weight = falloff * amount;
                double p3 = pow(amount, 3.0);
                double p4 = pow(amount, 4.0);
                weight = weight * (float)p3 + (float)p4;
                if (weight > 1.0f)
                    weight = 1.0f;
                float oldHeight = HeightMap->GetCellIncludingExtraCells(x, y).Height;
                float height = brush->GetGameHeight(x, y) * weight + (1.0f - weight) * oldHeight;
                HeightMap->SetSizeZAt(C2DCoordI(x, y), height);
            }
        }
    } else {
        for (long y = box.TLY; y < box.BRY; ++y) {
            for (long x = box.TLX; x < box.BRX; ++x) {
                float height = brush->GetGameHeight(x, y);
                HeightMap->SetSizeZAt(C2DCoordI(x, y), height);
                for (long layer = 0; layer < 3; ++layer)
                    SetEngineThemeAtIncludingExtraCells(x, y, brush->GetTheme(x, y, layer), layer);
                for (long blend = 0; blend < 2; ++blend)
                    SetEngineBlendAtIncludingExtraCells(x, y, brush->GetThemeBlend(x, y, blend), blend);
            }
        }
        UpdateBrushHeights(brush);
        UpdateBrushThemes(brush);
        UpdateBrushBlends(brush);
    }
    long region = POwner->GetRegionTable()->GetRegionIndex(RegionKey);
    C2DBoxI worldBox = reinterpret_cast<const CWorldMap*>(POwner->GetRegionTable())->ConvertLocalMapAreaToWorldArea(region, brush->GetGameArea());
    POwner->GetUpdateSink()->AddUpdateArea(worldBox);
}
#pragma auto_inline(on)

void CMap::ApplyScriptedMapBrush(const CCharString& name, bool overTime)
{
    CScriptedMapBrush* brush = GetScriptedMapBrush(name);
    brush->GetGameArea();
    float time = brush->CreationTimeSeconds;
    ScriptedMapBrushUpdateAreas.push_back(CScriptedMapBrushUpdateArea(time, brush->GetBrushName()));
    if (!overTime || 1.0f / CMainGameComponent::GetConstantFPS() >= brush->CreationTimeSeconds) {
        ApplyScriptedMapBrushUpdate(1.0f, brush);
        ScriptedMapBrushUpdateAreas.back().Timer = 0;
    }
}