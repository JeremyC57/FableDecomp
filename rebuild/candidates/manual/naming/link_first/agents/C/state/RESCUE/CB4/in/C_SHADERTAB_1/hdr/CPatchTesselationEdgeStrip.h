#ifndef FABLE_ENGINE_CPATCHTESSELATIONEDGESTRIP_H
#define FABLE_ENGINE_CPATCHTESSELATIONEDGESTRIP_H
#include "fable_compiler.h"
// Retail layout (hand-written, chunk 706): RTTI .?AVCPatchTesselationEdgeStrip@@ : CBaseClassNonCopyable : CBaseClass, vtable
// 0x012A8318; Ego_r.pdb sizeof 0x2C with StartPos +0x04, Size +0x06, the four CEdgeStipVertexArray<T> members +0x08..+0x27 and
// Tesselated +0x28 / Vertical +0x29 (struct_layouts_egor.tsv); the four vertex types are nested structs (class key U in both PDB
// name sets). Checked against retail: CLandscapeBackgroundPatch::GetEdgeStrip 0x00BE5C60 returns +0x08 / +0x34 / +0x60 / +0x8C
// for EdgeStrips[0..3] (stride 0x2C). Member functions are not modelled yet.
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CEdgeStipVertexArray.h"
#ifdef FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_LOAD
class CDataInputStream;
class CMovableResource;
#endif

class CPatchTesselationEdgeStrip : public CBaseClassNonCopyable {
public:
#ifdef FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_CTOR_DECL
    CPatchTesselationEdgeStrip();                                        // Opt-in (row 0x00BE5FA0): 0x00BFC370, out of line in retail
#endif
#ifdef FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_RELOCATEDATA
    // Opt-in (row 0x00BE65A0): Ego_r.pdb + FableWin.pdb ?RelocateData@CPatchTesselationEdgeStrip@@QAE_NPAX0@Z. Declaration only.
    bool RelocateData(void* oldBase, void* newBase);                     // 0x00BFC590
#endif
#ifdef FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_DTOR
    // Opt-in (row 0x00BE6090): Ego_r.pdb + FableWin.pdb ??1CPatchTesselationEdgeStrip@@UAE@XZ, out of line in retail. Declaration only.
    virtual ~CPatchTesselationEdgeStrip();                               // 0x00BFC410
#endif
#ifdef FABLE_RETAIL_LANDSCAPE_BUILD_DEFAULT_SECTION_PASS28
    // Ego_r and FableWin spellings, called by BuildDefaultSection at 0x00BE6B91 and 0x00BE6E49.
    void Reset(long start_pos, long size, bool vertical, class CMovableResource* owner);
    void ResizeVertexCount(long verts, long fan_verts, long water_verts, long water_fan_verts, class CMovableResource* owner);
#endif
    struct CVertex;
    struct CFanBaseVertex;
    struct CWaterVertex;
    struct CWaterFanBaseVertex;
    unsigned short                             StartPos;            // +0x04
    unsigned short                             Size;                // +0x06
    CEdgeStipVertexArray<CVertex>              Verts;               // +0x08
    CEdgeStipVertexArray<CFanBaseVertex>       FanBaseVerts;        // +0x10
    CEdgeStipVertexArray<CWaterVertex>         WaterVerts;          // +0x18
    CEdgeStipVertexArray<CWaterFanBaseVertex>  WaterFanBaseVerts;   // +0x20
    bool                                       Tesselated;          // +0x28
    bool                                       Vertical;            // +0x29
#ifdef FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_ACCESSORS
    // Retail opt-in (chunk 785, rows 0x00BE4660 / 0x00BE4FE0 CWaterPatchTesselatorBase<T>::TesselateEdge): the Ego_r.pdb inline
    // accessors (?GetWaterVertex@..@@QAEAAUCWaterVertex@1@K@Z, ?GetVert@, ?GetFanBaseVert@, ?GetWaterFanBaseVert@, ?FindWaterVert@..QBEKK@Z,
    // ?GetMainAxisVertexWorldPos@..QAEJK@Z, ?PeekIsVertical@, ?PeekSize@, ?PeekEndPos@, ?PeekWaterVertexCount@); retail has no
    // out-of-line copy of any of them (both tesselators expand them in place).
    inline CWaterVertex& GetWaterVertex(unsigned long index);
    inline CVertex& GetVert(unsigned long index);
    inline CFanBaseVertex& GetFanBaseVert(unsigned long index);
    inline CWaterFanBaseVertex& GetWaterFanBaseVert(unsigned long index);
#ifdef FABLE_RETAIL_PATCH_EDGE_LANDSCAPE_PASS31
    long PeekVertexCount() const { return Verts.Size(); }
    inline unsigned long FindVert(unsigned long pos) const;
#endif
    inline unsigned long FindWaterVert(unsigned long pos) const;
    inline long GetMainAxisVertexWorldPos(unsigned long index);
    bool PeekIsVertical() const { return Vertical; }
    long PeekSize() const { return Size; }
    long PeekEndPos() const { return StartPos + Size; }
    long PeekWaterVertexCount() const { return WaterVerts.Size(); }
#endif
#ifdef FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_LOAD
    // Retail opt-in (F568-10, row 0x00BFC600): Ego_r.pdb / FableWin.pdb ?Load@CPatchTesselationEdgeStrip@@QAE_NAAVCDataInputStream@@PAVCMovableResource@@@Z
    // (Ego_r 0x00A4AEB0, FableWin 0x02E03980) and the private member template ??$LoadVerts@U<T>@CPatchTesselationEdgeStrip@@@..@@AAE_NAAV?$CEdgeStipVertexArray@U<T>@..@@@@
    // AAVCDataInputStream@@PAVCMovableResource@@@Z over the four vertex structs (0x00BFC880 / 0x00BFCA20 / 0x00BFCBC0 / 0x00BFCD60). Declarations only.
public:
    bool Load(CDataInputStream& stream, CMovableResource* resource);   // 0x00BFC600 (Ego_r 0x00A4AEB0)
private:
    template<class T> bool LoadVerts(CEdgeStipVertexArray<T>& verts, CDataInputStream& stream, CMovableResource* resource);   // 0x00BFC880 / 0x00BFCA20 / 0x00BFCBC0 / 0x00BFCD60
public:
#endif
};
#ifdef FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_ACCESSORS
// The four nested vertex structs (class key U in both PDB name sets; Ego_r.pdb layouts, struct_layouts_egor.tsv), checked against the
// retail tesselators: CVertex 0x14 (WorldX +8 / WorldY +0x0A / FanBaseIndex +0x10), CFanBaseVertex 0x10 (WorldX +8 / WorldY +0x0A),
// CWaterVertex 0x3C (EdgeVertexBufferIndex +0x34, EdgeIndexBufferIndex +0x36, FanBaseIndex +0x38, LandscapeVertexIndex +0x3A),
// CWaterFanBaseVertex 0x38 (VertexBufferIndex +0x34).
struct CPatchTesselationEdgeStrip::CVertex {
    float          WorldZ;                                      // +0x00
    unsigned long  Normal;                                      // +0x04
    unsigned short WorldX;                                      // +0x08
    unsigned short WorldY;                                      // +0x0A
    unsigned short VertexBufferIndex;                           // +0x0C
    unsigned short IndexBufferIndex;                            // +0x0E
    unsigned short FanBaseIndex;                                // +0x10
    unsigned char  U;                                           // +0x12
    unsigned char  V;                                           // +0x13
};
struct CPatchTesselationEdgeStrip::CFanBaseVertex {
    float          WorldZ;                                      // +0x00
    unsigned long  Normal;                                      // +0x04
    unsigned short WorldX;                                      // +0x08
    unsigned short WorldY;                                      // +0x0A
    unsigned short VertexBufferIndex;                           // +0x0C
    unsigned char  U;                                           // +0x0E
    unsigned char  V;                                           // +0x0F
};
struct CPatchTesselationEdgeStrip::CWaterVertex {
    float          Z;                                           // +0x00
    float          ShoreLookUpArray[12];                        // +0x04
    unsigned short EdgeVertexBufferIndex;                       // +0x34
    unsigned short EdgeIndexBufferIndex;                        // +0x36
    unsigned short FanBaseIndex;                                // +0x38
    unsigned short LandscapeVertexIndex;                        // +0x3A
};
struct CPatchTesselationEdgeStrip::CWaterFanBaseVertex {
    float          Z;                                           // +0x00
    float          ShoreLookUpArray[12];                        // +0x04
    unsigned short VertexBufferIndex;                           // +0x34
};
#ifdef FABLE_RETAIL_PATCH_EDGE_LANDSCAPE_PASS31
// Inline-budget: Both calls expand in TesselateEdge. Plain inline left the first call in the object.
FABLE_FORCEINLINE unsigned long CPatchTesselationEdgeStrip::FindVert(unsigned long pos) const {
        unsigned long i = 0;
        if (Vertical) {
            while (i < static_cast<unsigned long>(Verts.Size()) && Verts[i].WorldY < pos) ++i;
        } else {
            while (i < static_cast<unsigned long>(Verts.Size()) && Verts[i].WorldX < pos) ++i;
        }
        return i;
    }
#endif
inline CPatchTesselationEdgeStrip::CWaterVertex& CPatchTesselationEdgeStrip::GetWaterVertex(unsigned long index) { return WaterVerts[index]; }
inline CPatchTesselationEdgeStrip::CVertex& CPatchTesselationEdgeStrip::GetVert(unsigned long index) { return Verts[index]; }
inline CPatchTesselationEdgeStrip::CFanBaseVertex& CPatchTesselationEdgeStrip::GetFanBaseVert(unsigned long index) { return FanBaseVerts[index]; }
inline CPatchTesselationEdgeStrip::CWaterFanBaseVertex& CPatchTesselationEdgeStrip::GetWaterFanBaseVert(unsigned long index) { return WaterFanBaseVerts[index]; }
#ifdef FABLE_RETAIL_PASS31_CPATCHTESSELATIONEDGESTRIP_FINDWATERVERT_EARLYOUT
// Retail opt-in (B24C2, rows 0x00BE4660 / 0x00BE4FE0): the text whose plain /Od build is FableWin.pdb's
// ?FindWaterVert@CPatchTesselationEdgeStrip@@QBEKK@Z (65 instructions / 194 bytes, byte count and instruction count equal):
// an early `return 0` on an empty water array, then one while loop per axis (the sibling FindVert, 48i / 140b, is the same
// while loop without the empty test).
FABLE_FORCEINLINE unsigned long CPatchTesselationEdgeStrip::FindWaterVert(unsigned long pos) const
{
#ifdef FABLE_RETAIL_WATER_SEARCH_COUNT_GUARD_PASS31
    // FableWin FindWaterVert tests Size() before the cursor is initialized.
    if (WaterVerts.Size() == 0) return 0;
    unsigned long i = 0;
#else
    unsigned long i = 0;
    if (WaterVerts.Size() == 0) return 0;
#endif
    if (Vertical) {
        while (i < (unsigned long)WaterVerts.Size() && Verts[WaterVerts[i].LandscapeVertexIndex].WorldY < pos) i++;
    } else {
        while (i < (unsigned long)WaterVerts.Size() && Verts[WaterVerts[i].LandscapeVertexIndex].WorldX < pos) i++;
    }
    return i;
}
#else
FABLE_FORCEINLINE unsigned long CPatchTesselationEdgeStrip::FindWaterVert(unsigned long pos) const
{
    unsigned long i = 0;
    if (WaterVerts.Size()) {
        if (Vertical) {
            for (; i < (unsigned long)WaterVerts.Size(); i++)
                if (Verts[WaterVerts[i].LandscapeVertexIndex].WorldY >= pos) break;
        } else {
            for (; i < (unsigned long)WaterVerts.Size(); i++)
                if (Verts[WaterVerts[i].LandscapeVertexIndex].WorldX >= pos) break;
        }
    }
    return i;
}
#endif
inline long CPatchTesselationEdgeStrip::GetMainAxisVertexWorldPos(unsigned long index)
{
    return Vertical ? Verts[index].WorldY : Verts[index].WorldX;
}
#endif

FABLE_STATIC_ASSERT_AT(105, sizeof(CPatchTesselationEdgeStrip) == 0x2C);

#endif // FABLE_ENGINE_CPATCHTESSELATIONEDGESTRIP_H
