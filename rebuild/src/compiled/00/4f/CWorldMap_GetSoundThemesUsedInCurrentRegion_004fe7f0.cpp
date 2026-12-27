// CWorldMap::GetSoundThemesUsedInCurrentRegion(set<unsigned long>& themes) const -- collect the sound-theme switch IDs used by the current region: every game-map cell's SoundTheme across the region's maps goes into a local set, then each theme's SOUND_THEME definition (by class index) adds its switch ID to themes
// Leaf: ?GetSoundThemesUsedInCurrentRegion@CWorldMap@@QBEXAAV?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FE7F0, 562 bytes (+ int3 padding), `ret 4`, an `and esp,-8` aligned frame
//   (Ego_r.pdb ?GetSoundThemesUsedInCurrentRegion@CWorldMap@@QBEXAAV?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@@Z).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the local set's header and nodes), CWorldMap::PeekMap (virtual slot 19,
//   +0x4C; 0x0051CE40), _Rb_tree<signed char>::insert_unique(const signed char&) 0x00514B50, _Rb_tree<signed char>::_M_erase 0x00510DA0
//   (the recursive call of the one inlined level), CCharString(const char*, long) 0x0099EBF0 / ~ 0x0099EAE0,
//   CGameDefinitionManager::Get 0x0044C6B0 (`__fastcall`), CDefinitionManager::GetGlobalIndexFromClassIndex 0x009AD390,
//   CDefinitionManager::GetDef<CSoundThemeDef> 0x00512E60, _Rb_tree<unsigned long>::insert_unique 0x00514C10, the
//   def's virtual slot 1 (destroy at zero references). "SOUND_THEME" 0x01235E60.
// Layout: CWorldMap Regions +0x2C (0x58-byte CRegion, map numbers vector<long> +0), CurrentRegion +0x9C; CMap GameMap
//   +0x1A78; CGameMap Cells +0x04 (7-byte cells, SoundTheme +5), SizeX +0x1C, SizeY +0x20 (landed 0x0063D8A0 model).
// Shape: the `and esp,-8` frame (ebp frame pointer, so sizeY lives in memory) appears only once STLport's pair has its
//   user constructors and set::insert converts the tree's pair (an 8-byte object built through a hidden pointer inside
//   the loop); the def object stays in edi across the insert and the release only with a same-TU noinline GetDef body;
//   the class-name string is a block-scoped named local (built before the classIndex push, destroyed before the test).
// Element: signed char. FableWin.pdb lists set<signed char> and CGameMapCell::GetSoundTheme (a signed char) in world_map.obj; the functions of set<char> stand at
//   0x00999E50 to 0x0099A1F0.
// Label correction: catalogued "CollectSoundThemeSwitchDefs"; the PDB name set holds GetSoundThemesUsedInCurrentRegion.
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x00512E60 is called under the home row's own name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CSOUNDTHEMEDEF_PASS22
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CSoundThemeDef.h"
#include "engine/CDefPointer.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"

class C2DCoordI { public: long X, Y; C2DCoordI(long x, long y) : X(x), Y(y) { } };
class CGameMapCell {                                   // 7 bytes
public:
    unsigned char AtmosThemes[3];
    unsigned char AtmosBlends[2];
    signed char   SoundTheme;                           // +5
    unsigned char Music;
    signed char GetSoundTheme() const { return SoundTheme; }   // FableWin.pdb, inline in retail
};
template <class T> struct CVector {
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    const T* begin() const { return _M_start; }
    unsigned long size() const { return (unsigned long)(_M_finish - _M_start); }
    const T& operator[](unsigned long n) const { return *(begin() + n); }
};
class CGameMap {
public:
    void*                 _vptr;                        // +0x00
    CVector<CGameMapCell> Cells;                        // +0x04
    void*                 Map;                          // +0x10
    void*                 World;                        // +0x14
    unsigned long*        WorldSeed;                    // +0x18
    long                  SizeX;                        // +0x1C
    long                  SizeY;                        // +0x20
    const CGameMapCell* PeekCell(const C2DCoordI& pos) const { return &Cells[(SizeY - pos.Y - 1) * SizeX + pos.X]; }
};
class CMap {
public:
    unsigned char _pad[0x1a78];
    CGameMap*     GameMap;                              // +0x1A78
};
class CRegion {                                        // 0x58 bytes
public:
    CVector<long> MapNumbers;                           // +0x00
    unsigned char _rest[0x58 - 0x0c];
};

class CWorldMap {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual const CMap& PeekMap(long index) const;      // slot 19 (+0x4C) 0x0051CE40
    unsigned char     _pad04[0x2c - 4];
    CVector<CRegion>  Regions;                          // +0x2C
    unsigned char     _pad38[0x9c - 0x38];
    long              CurrentRegion;                    // +0x9C
    void GetSoundThemesUsedInCurrentRegion(std::set<unsigned long>& themes) const;
};

void CWorldMap::GetSoundThemesUsedInCurrentRegion(std::set<unsigned long>& themes) const
{
    const CRegion* region = &Regions[CurrentRegion];
    std::set<signed char> soundThemes;
    for (unsigned long i = 0; i < region->MapNumbers.size(); ++i) {
        const CGameMap* gameMap = PeekMap(region->MapNumbers[i]).GameMap;
        long sizeX = gameMap->SizeX;
        long sizeY = gameMap->SizeY;
        for (long x = 0; x < sizeX; ++x)
            for (long y = 0; y < sizeY; ++y)
                soundThemes.insert(gameMap->PeekCell(C2DCoordI(x, y))->GetSoundTheme());
    }
    for (std::set<signed char>::iterator it = soundThemes.begin(); it != soundThemes.end(); ++it) {
        CDefPointer<const CSoundThemeDef> def;
        long index;
        {
            CCharString className("SOUND_THEME");
            index = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex(className, *it);
        }
        if (index > 0) {
            if (CGameDefinitionManager::Get().GetDef(index, &def))
                themes.insert(def->AtmosIndex);
        }
    }
}
