#ifndef FABLE_ENGINE_CIDRAWWORLDMAP_H
#define FABLE_ENGINE_CIDRAWWORLDMAP_H
#include "rebuild_abi.h"
class CDrawMapInfo;class C2DBoxI;class C3DVector;
// Ego_r TPI0x27a42, original secondary interface, size4.
class CIDrawWorldMap {
public: virtual long DrawGetNoMaps() const =0;
public: virtual CDrawMapInfo DrawGetMapInfo(long) const =0;
public: virtual C2DBoxI DrawGetDimensions() const =0;
public: virtual long DrawGetGranularity() const =0;
public: virtual bool DrawIsPosInMap(const C3DVector &) const =0;
public: virtual float DrawGetSizeZAt(const C3DVector &,float) const =0;
public: virtual C3DVector DrawConvertWorldMapCoordsToLocalCoords(long,const C3DVector &) const =0;
public: virtual long DrawGetMyPlayerMapNumber() const =0;
public: virtual bool DrawFindLastUnblockedGroundPositionAndReportCollision(const C3DVector &,const C3DVector &,C3DVector &) const =0;
public: virtual bool DrawFindLastUnblockedThemePositionAndReportCollision(const C3DVector &,const C3DVector &,C3DVector &) const =0;
public: virtual long DrawGetFrame() const =0;
#ifdef FABLE_RETAIL_CIDRAWWORLDMAP_INLINE_DTOR
// Add-only opt-in (P4A round 24, row 0x00506940 ~CWorldMap): the empty inline destructor retail expands in its derived destructors (the store of
// ??_7CIDrawWorldMap@@6B@ 0x01244284 at the end of ~CWorldMap) and emits per TU (the 31-byte ??_G copies such as 0x004FA550). No new slot.
public: virtual ~CIDrawWorldMap() { }
#else
public: virtual ~CIDrawWorldMap();
#endif
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CIDrawWorldMap)==4);
#endif
