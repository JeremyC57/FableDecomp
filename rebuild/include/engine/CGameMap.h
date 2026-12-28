#ifndef FABLE_ENGINE_CGAMEMAP_H
#define FABLE_ENGINE_CGAMEMAP_H
#ifdef FABLE_RETAIL_CGAMEMAP
// New header (no repo copy; chunk 2055 scout, row 0x00821A80 CMap::LoadFromFile). Retail class: RTTI .?AVCGameMap@@ :
// CBaseClassNonCopyable@0 (ghidra_out/rtti_bases.tsv), vtable 0x0125D558 (slot 0 0x006B81A0, rtti-vtables.tsv); sizeof 0x24
// (`push 24h`, CMap::InitGameMap 0x0081EE12). Ego_r.pdb members in order (struct_layouts_egor.tsv; Ego_r vector 16 bytes, retail
// STLport 12, so Map.. sit 4 below the PDB offset): Cells vector<CGameMapCell> +0x04, Map +0x10, World +0x14, WorldSeed +0x18, SizeX
// +0x1C, SizeY +0x20 (retail 0x008220A3 / 0x008220B0 / 0x008220E1 / 0x008220E5 read +0x1C, +0x20, +0x04). CGameMapCell (Ego_r, 7 bytes):
// AtmosThemes[3] +0, AtmosBlends[2] +3, SoundTheme schar +5, Music +6 (retail stores +0..+5 at 0x0082239A..0x0082241D, *7 stride).
// The ctor ??0CGameMap@@AAE@AAVCWorld@@AAVCMap@@ABVCGameMapInit@@@Z and Clear / Update / AreaChanged are private in FableWin.pdb:
// CMap is a friend. Inline bodies: FableWin.pdb debug sizes (fwsize, chunk 2055 scout/fwsize.txt).
#include <stddef.h>
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_CGAMEMAP_INLINE_DTOR
#include "fable_compiler.h"
#endif
#include "stlport/fable_containers.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/C2DCoordI.h"
class CWorld;class CMap;
#ifdef FABLE_RETAIL_CGAMEMAP_CTOR
// Opt-in (row 0x006B7760): Ego_r.pdb CGameMapInit, 8 bytes; the constructor reads both words (0x006B779D, 0x006B77A2).
class CGameMapInit {
public:
    long SizeX;                                                                    // +0x00
    long SizeY;                                                                    // +0x04
};
#endif
class CGameMapCell {
public:
#ifdef FABLE_RETAIL_CGAMEMAP_CTOR
    CGameMapCell() { }                                                             // leaves the cell unwritten (0x006B77CC passes raw frame bytes)
#endif
    // FableWin.pdb ?SetAtmosTheme@CGameMapCell@@QAEXJE@Z (11i/24b), ?SetAtmosBlend@CGameMapCell@@QAEXJE@Z (11i/25b),
    // ?SetSoundTheme@CGameMapCell@@QAEXC@Z (10i/22b): plain /Od of these texts gives exactly those sizes (fwsize SAME).
    void SetAtmosTheme(long index, unsigned char theme) { AtmosThemes[index] = theme; }
    void SetAtmosBlend(long index, unsigned char blend) { AtmosBlends[index] = blend; }
    void SetSoundTheme(signed char sound_theme) { SoundTheme = sound_theme; }
#ifdef FABLE_RETAIL_CGAMEMAPCELL_ATMOSGETTERS
    // NF81 opt-in (round 7, rows 0x0081F090 / 0x0081F170 CMap::GetEngineThemeAt / GetEngineBlendAt): FableWin.pdb
    // ?GetAtmosTheme@CGameMapCell@@QBEEJ@Z (0x01B50F50; inline in retail: 0x0081F115 reads AtmosThemes[index] in place; Ego_d.pdb
    // parameter index) and Ego_r.pdb 0x006F3800 / FableWin.pdb 0x024A07A0 ?GetAtmosBlend@CGameMapCell@@QBEEJ@Z (out of line in retail
    // at 0x006B74E0, the landed row; called from 0x0081F1EF). No layout change.
    unsigned char GetAtmosTheme(long index) const { return AtmosThemes[index]; }
    unsigned char GetAtmosBlend(long index) const;                                 // 0x006B74E0
#endif
#ifdef FABLE_RETAIL_CGAMEMAP_RESIZE
    // Opt-in (hand3c, row 0x006B75A0 CGameMap::Resize): Ego_r.pdb / FableWin.pdb ?Clear@CGameMapCell@@QAEXXZ (FableWin 0x024A0100, the
    // mem_fun_ref target of Resize's for_each; retail 0x006B7490, out of line, only its address is taken). Declaration only.
    void Clear();                                                                  // 0x006B7490
    // FableWin.pdb LF_FIELDLIST 0x533C9 marks the four data members private. With them private the class is no aggregate, so
    // STLport's `_Tp()` fill value in vector(size_type) (0x006B7D60) is left unwritten, as retail (`lea edx,[esp+9]`, no stores).
private:
#endif
    unsigned char AtmosThemes[3];                                                  // +0x00
    unsigned char AtmosBlends[2];                                                  // +0x03
    signed char   SoundTheme;                                                      // +0x05
    unsigned char Music;                                                           // +0x06
};
class CGameMap : public CBaseClassNonCopyable {
    friend class CMap;
public:
#ifdef FABLE_RETAIL_CGAMEMAP_INLINE_DTOR
    // Opt-in (row 0x006B7760): the class's own unit sees the empty body (??1 0x006B7570); its ??_G 0x006B81A0 has it expanded.
    // Inline-budget: FABLE_FORCEINLINE -- ??_G; a plain inline body is called there (30 bytes) because the constructor makes the vtable first.
    virtual FABLE_FORCEINLINE ~CGameMap() { }
#else
    virtual ~CGameMap();                                                           // slot 0 (??_E 0x006B81A0)
#endif
    // FableWin.pdb ?GetSizeX@CGameMap@@QBEJXZ / ?GetSizeY@CGameMap@@QBEJXZ (9i/17b each = `return SizeX;`, fwsize SAME).
    long GetSizeX() const { return SizeX; }
    long GetSizeY() const { return SizeY; }
    // FableWin.pdb ?GetCell@CGameMap@@QAEAAVCGameMapCell@@ABVC2DCoordI@@@Z (92i debug = asserts; size proves nothing). Release index from
    // retail 0x008220DC..0x008220F5: `(SizeY - pos.Y - 1) * SizeX + pos.X`, *7 into Cells (+0x04). Text otherwise UNVERIFIED.
    CGameMapCell& GetCell(const C2DCoordI& pos) { return Cells[(SizeY - pos.Y - 1) * SizeX + pos.X]; }
#ifdef FABLE_RETAIL_CGAMEMAP_RESIZE
    // Opt-in (hand3c): FableWin.pdb ?Resize@CGameMap@@QAEXJJJJ@Z (public; Ego_d.pdb parameters width, height, x_offset, y_offset).
    void Resize(long width, long height, long x_offset, long y_offset);           // 0x006B75A0
#endif
private:
#ifdef FABLE_RETAIL_CGAMEMAP_CTOR
    CGameMap(CWorld& world, CMap& map, const CGameMapInit& init);                  // 0x006B7760 (Ego_r.pdb / FableWin.pdb, AAE)
    void Clear();                                                                  // 0x006B7510 (?Clear@CGameMap@@AAEXXZ)
#endif
    std::vector<CGameMapCell> Cells;                                               // +0x04
    CMap*                     Map;                                                 // +0x10
    CWorld*                   World;                                               // +0x14
    unsigned long*            WorldSeed;                                           // +0x18
    long                      SizeX;                                               // +0x1C
    long                      SizeY;                                               // +0x20
};
#ifdef _MSC_VER
FABLE_STATIC_ASSERT_AT(49, sizeof(CGameMapCell) == 7);
FABLE_STATIC_ASSERT_AT(50, sizeof(CGameMap) == 0x24);
#endif
#else
class CGameMap;
#endif // FABLE_RETAIL_CGAMEMAP
#endif // FABLE_ENGINE_CGAMEMAP_H
