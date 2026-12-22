#ifndef FABLE_ENGINE_C2DBOXI_H
#define FABLE_ENGINE_C2DBOXI_H
// Original public fields and user default constructor from Ego_r TPI.
#include "engine/C2DCoordI.h"
#if defined(FABLE_RETAIL_C2DBOXI_OVERLAPPING_BODY) && defined(_MSC_VER)
#include <stdlib.h>                                          // chunk 1013: abs() in the Overlapping body
#endif
#ifdef FABLE_RETAIL_C2DBOXI
#include "engine/C2DExtentsI.h"
#endif
class C2DBoxI { public:
#ifdef FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
 bool ContainsPoint(const C2DCoordI&)const;
#endif
#ifdef FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
    // FableWin 01C82100. Upper bounds are excluded on both axes.
    bool ContainsPoint(const C2DCoordI& p) const {
        return p.X >= TLX && p.X < BRX && p.Y >= TLY && p.Y < BRY;
    }
#endif
 long TLX,TLY,BRX,BRY; C2DBoxI() {}
// Original Ego_r TPI0xb186; centre/radius arithmetic is native0074a685 onward.
#if defined(FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST)
// Retail opt-in (agent wfE10-5, rows 0x00795300 / 0x0078FD60): the FableWin direct four-field initialiser body (the RADIUS_INITIALIZERS
// text below) as the FIRST branch, so it wins over the TU's CTCVOLUMECONTAINMENTTRACKER_UPDATE out-of-line declaration: retail
// computes x-r, y-r, x+r, y+r and stores TL then BR (0x007954F2..0x0079550F).
C2DBoxI(const C2DCoordI& p,long radius):TLX(p.X-radius),TLY(p.Y-radius),BRX(p.X+radius),BRY(p.Y+radius){}
#elif defined(FABLE_RETAIL_C2DBOXI_RADIUS_INLINE)
// Retail opt-in (acctB, row 0x00795300; re-based by agent wfE10): the default inline (coord, radius) constructor body in a TU that also
// defines FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE (the spell FrameUpdate expands it: no call to 0x00434740).
C2DBoxI(const C2DCoordI& p,long radius){long x=p.X;long y=p.Y;Initialise(x-radius,y-radius,x+radius,y+radius);}
#elif defined(FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE) || defined(FABLE_RETAIL_C2DBOXI_CENTRE_RADIUS_OUTOFLINE)
// FABLE_RETAIL_C2DBOXI_CENTRE_RADIUS_OUTOFLINE (w22 agent2042, row 0x007F2DC0 CTCLightningNode::FrameUpdate): the same out-of-line
// declaration without the other CTCVolumeContainmentTracker opt-ins (FrameUpdate calls 0x00434740, 0x007F2EAD).
C2DBoxI(const C2DCoordI&,long); // Original both PDBs; native00434740.
#elif defined(FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS)
// Retail opt-in (Codex2026-11-10): FableWin01addbb0 has direct four field initialization.
C2DBoxI(const C2DCoordI& p,long radius):TLX(p.X-radius),TLY(p.Y-radius),BRX(p.X+radius),BRY(p.Y+radius){}
#else
C2DBoxI(const C2DCoordI& p,long radius){long x=p.X;long y=p.Y;Initialise(x-radius,y-radius,x+radius,y+radius);}
#endif
void Initialise(long tlx,long tly,long brx,long bry){TLX=tlx;TLY=tly;BRX=brx;BRY=bry;}
#ifdef FABLE_RETAIL_C2DBOXI_GETHEIGHT
// Retail opt-in (chunk 2031, row 0x00B54E30 CEngineWeatherRenderer::RenderSnow): FableWin.pdb ?GetHeight@C2DBoxI@@QBEJXZ (no Ego_r.pdb copy), inline
// (0x00B55222..0x00B55236: `mov edi,[box+4] ... mov edx,[box+0Ch] ; sub edx,edi`).
long GetHeight()const{return BRY-TLY;}
#endif
#ifdef FABLE_RETAIL_C2DBOXI_GETWIDTH
// egod opt-in (e08, row 0x00878430 GetAllThingsInRoughArea): Ego_d.pdb C2DBoxI::GetWidth (debug length 22, the GetHeight twin of
// FABLE_RETAIL_C2DBOXI_GETHEIGHT above, debug length 23), inline in retail (0x008784E1 `mov ecx,edx ; sub ecx,ebx`, the width kept as
// the x-loop count). Body only: no layout change.
long GetWidth()const{return BRX-TLX;}
#endif
#ifdef FABLE_RETAIL_PASS31_C2DBOXI_SETTL
void SetTLX(long tlx) { TLX=tlx; }
void SetTLY(long tly) { TLY=tly; }
#endif
#ifdef FABLE_RETAIL_C2DBOXI_SETBR
// Opt-in (hand4a, row 0x00537776 NUISystem::CList::CanMove): FableWin.pdb ?SetBRX@C2DBoxI@@QAEXJ@Z / ?SetBRY@C2DBoxI@@QAEXJ@Z (debug
// 0x02185DB0 / 0x02185DD0), inline in retail (the row's local view-area box; its dead BRX store is dropped). Bodies only, no layout change.
void SetBRX(long brx){BRX=brx;}
void SetBRY(long bry){BRY=bry;}
#endif
#ifdef FABLE_RETAIL_C2DBOXI_ACCESSORS
// Retail opt-in (agentC43, row 0x005379F5 NUISystem::CList::ComputeChildrenVisibility): FableWin.pdb ?GetTLX@C2DBoxI@@QBEJXZ, ?GetTLY@C2DBoxI@@QBEJXZ,
// ?GetBRX@C2DBoxI@@QBEJXZ, ?GetBRY@C2DBoxI@@QBEJXZ (inline in retail: `fild [def+14Ch]` .. `fiadd [def+158h]`, 0x00537B6A..0x00537BD5).
long GetTLX()const{return TLX;}
long GetTLY()const{return TLY;}
long GetBRX()const{return BRX;}
long GetBRY()const{return BRY;}
#endif
#ifdef FABLE_RETAIL_C2DBOXI_VALIDATEORIENTATION
// Opt-in (row 0x0063E950): the landed 0x00A3A150 spelling, out of line. Declaration only.
void ValidateOrientationAndFlip();                            // 0x00A3A150
#endif
#if defined(FABLE_RETAIL_C2DBOXI_CTORS) || defined(FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR)
// Retail opt-in (chunk 792, row 0x00AB8E10 CStaticFontBank::CStaticFontBank): Ego_r.pdb ??0C2DBoxI@@QAE@JJJJ@Z and
// ??0C2DBoxI@@QAE@ABVC2DCoordI@@ABVC2DExtentsI@@@Z, inline (no out-of-line copy bound in Fable.exe).
#ifdef FABLE_RETAIL_C2DBOXI_ORIGINAL_FOUR_COORD_CTOR
// Original donor01B377C0: direct member stores, with no Initialise call.
C2DBoxI(long tlx,long tly,long brx,long bry):TLX(tlx),TLY(tly),BRX(brx),BRY(bry){}
#else
C2DBoxI(long tlx,long tly,long brx,long bry){Initialise(tlx,tly,brx,bry);}
#endif
C2DBoxI(const C2DCoordI& tl,const C2DExtentsI& extents){Initialise(tl.X,tl.Y,tl.X+extents.X,tl.Y+extents.Y);}
#endif
#ifdef FABLE_RETAIL_C2DBOXI
// Header wave 2026-11-03 (row 0x00821010 reads the brush corners): Ego_r.pdb ?GetTLPos@C2DBoxI@@QBE?AVC2DCoordI@@XZ and
// ?GetBRPos@C2DBoxI@@QBE?AVC2DCoordI@@XZ, inline (no out-of-line copy in Fable.exe).
C2DCoordI GetTLPos()const{return C2DCoordI(TLX,TLY);}
C2DCoordI GetBRPos()const{return C2DCoordI(BRX,BRY);}
// Chunk 756 (row 0x0066C7B0 CRegionMinimap::InitialiseRegionBox): Ego_r.pdb ?GetExtents@C2DBoxI@@QBE?AVC2DExtentsI@@XZ, inline.
C2DExtentsI GetExtents()const{return C2DExtentsI(BRX-TLX,BRY-TLY);}
// Chunk 756 (row 0x0049C700): Ego_r.pdb ?ClipTo@C2DBoxI@@QAEXABV1@@Z, out of line in retail (0x0049C810).
void ClipTo(const C2DBoxI& bounds);
// Chunk 756 (row 0x0049C700, parked): the memberwise user copy ctor of the landed CWorldMap twin 0x004FC4D0 (unconfirmed in the TPI).
#ifdef FABLE_RETAIL_C2DBOXI_COPY
C2DBoxI(const C2DBoxI& o):TLX(o.TLX),TLY(o.TLY),BRX(o.BRX),BRY(o.BRY){}
#elif defined(FABLE_RETAIL_C2DBOXI_COPY_FORCEINLINE)
// Opt-in (hand4a, row 0x00537776 NUISystem::CList::CanMove): FableWin.pdb ??0C2DBoxI@@QAE@ABV0@@Z (debug 0x018B1BF0) is a user copy
// constructor (VC never emits a trivial one out of line); retail expands it member by member in that size TU (only the live TLY / BRY
// words are copied, 0x005377B8 / 0x005377BE), where c2 declines the plain inline. Same body as C2DBOXI_COPY, forced.
FABLE_FORCEINLINE C2DBoxI(const C2DBoxI& o):TLX(o.TLX),TLY(o.TLY),BRX(o.BRX),BRY(o.BRY){}
#endif
#endif
#if defined(FABLE_RETAIL_C2DBOXI_OVERLAPPING_BODY) && defined(_MSC_VER)
// Nested opt-in (chunk 1013, row 0x004FF150 CWorldMap::GetAllMapsInArea): Ego_r.pdb / FableWin.pdb ?Overlapping@C2DBoxI@@QBE_NABV1@@Z,
// out of line in retail at 0x004FAB40 (landed), which sits in the CWorldMap.cpp object: its body is visible to the CWorldMap rows, so
// VC7.1 knows the box it is given is only read (0x004FF150 keeps the clamped box.TLX / TLY in ebx / edi across AreaCoversOneLevel;
// with a declaration only they are reloaded). The landed 0x004FAB40 separating-axis test, kept out of line (noinline).
__declspec(noinline) bool Overlapping(const C2DBoxI& other) const   // 0x004FAB40
{
#ifdef FABLE_RETAIL_TARGET_MAP_AREA_PASS33
    // Native 004FAB40 returns bool. The two-axis conjunction computes the
    // full true/false result and short-circuits when the X ranges are disjoint.
    return abs((TLX + (BRX - TLX) / 2) - (other.TLX + (other.BRX - other.TLX) / 2)) <= (BRX - TLX) / 2 + (other.BRX - other.TLX) / 2 &&
           abs((TLY + (BRY - TLY) / 2) - (other.TLY + (other.BRY - other.TLY) / 2)) <= (BRY - TLY) / 2 + (other.BRY - other.TLY) / 2;
#else
    if (abs((TLX + (BRX - TLX) / 2) - (other.TLX + (other.BRX - other.TLX) / 2)) <= (BRX - TLX) / 2 + (other.BRX - other.TLX) / 2)
    {
        long dy = abs((TLY + (BRY - TLY) / 2) - (other.TLY + (other.BRY - other.TLY) / 2));
        if (dy <= (BRY - TLY) / 2 + (other.BRY - other.TLY) / 2)
            return true;
    }
    return false;
#endif
}
#elif defined(FABLE_RETAIL_C2DBOXI_OVERLAPPING) || defined(FABLE_RETAIL_C2DBOXI_OVERLAPPING_BODY)
// Nested opt-in (chunk 1013): Ego_r.pdb / FableWin.pdb ?Overlapping@C2DBoxI@@QBE_NABV1@@Z, out of line in retail at 0x004FAB40
// (landed). Declaration only.
bool Overlapping(const C2DBoxI& other) const;                // 0x004FAB40
#endif
#ifdef FABLE_RETAIL_C2DBOXI_EXTEND
// Nested opt-in (chunk 1013, row 0x004FEC80 CWorldMap::UpdateDestroyedThemeAreas): Ego_r.pdb / FableWin.pdb ??0C2DBoxI@@QAE@ABVC2DCoordI@@0@Z
// (FableWin 0x02043330; inline in retail: the four field copies of the two corners), ?ExtendToContain@C2DBoxI@@QAEXABVC2DCoordI@@@Z
// (out of line in retail at 0x00A39E20) and ?ExtendBordersBy@C2DBoxI@@QAEXJ@Z (out of line at 0x00A39E10).
C2DBoxI(const C2DCoordI& tl,const C2DCoordI& br):TLX(tl.X),TLY(tl.Y),BRX(br.X),BRY(br.Y){}
void ExtendToContain(const C2DCoordI& pos);                  // 0x00A39E20
void ExtendBordersBy(long border);                           // 0x00A39E10
#endif
#ifdef FABLE_RETAIL_C2DBOXI_TOC2DBOXF
// Nested opt-in (chunk 1013, row 0x004FEB70 CWorldMap::HeightAreaChanged): FableWin.pdb ?ToC2DBoxF@C2DBoxI@@QBE?AVC2DBoxF@@XZ, inline in
// retail (0x004FEC20..0x004FEC43: four `fild [box+N] ; fstp` stores TLX, TLY, BRX, BRY into the argument temporary). Needs
// FABLE_RETAIL_C2DBOXF (the four-float constructor); the body follows the class.
class C2DBoxF ToC2DBoxF() const;
#endif
};
#ifdef FABLE_RETAIL_C2DBOXI_TOC2DBOXF
#include "engine/C2DBoxF.h"
inline C2DBoxF C2DBoxI::ToC2DBoxF() const { return C2DBoxF((float)TLX,(float)TLY,(float)BRX,(float)BRY); }
#endif
#ifdef FABLE_RETAIL_C2DBOXI_CLIPTO_BODY
// Nested opt-in (p25N, rows 0x004FEB70 CWorldMap::HeightAreaChanged / 0x004FC4D0 ClipAndConvertWorldMapAreaToLocalArea): the inline body of
// ?ClipTo@C2DBoxI@@QAEXABV1@@Z. Ego_d.pdb has its line table in a header (file id 2736, lines 97..102 -- not CWorldMap.cpp's file 4704,
// although the debug copy sits in CWorldMap.obj's module stream), so every TU that calls it compiles the body; c2 keeps it out of line and
// the linker keeps one COMDAT, retail 0x0049C810 (landed: the same four statements). With the body visible a caller knows ClipTo writes
// only `this` (0x004FEB70 keeps the map number in ebx across ClipAndConvertWorldMapAreaToLocalArea). Ego_d.pdb parameter name box; Ego_d
// lines 98..101 = 48 / 54 / 52 / 54 bytes at /Od, this text the same. No layout change.
inline void C2DBoxI::ClipTo(const C2DBoxI& box)
{
    if (TLX < box.TLX) TLX = box.TLX; else if (TLX > box.BRX) TLX = box.BRX;
    if (TLY < box.TLY) TLY = box.TLY; else if (TLY > box.BRY) TLY = box.BRY;
    if (BRX < box.TLX) BRX = box.TLX; else if (BRX > box.BRX) BRX = box.BRX;
    if (BRY < box.TLY) BRY = box.TLY; else if (BRY > box.BRY) BRY = box.BRY;
}
#endif
#endif
