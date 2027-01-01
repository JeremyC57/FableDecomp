// CMap::InitThemePalette() -- empty the theme palette, refill it with 256 unused zero entries, mark entry 0 used and add the global def's invalid-theme stand-in
// Leaf: ?InitThemePalette@CMap@@IAEXXZ
// Retail 0x008F71A0, 0xAD bytes (+int3 padding), thiscall, plain `ret`. Manifest label "CMap_InitializePalette"
//   (_global); FableWin PDB name set: `?InitThemePalette@CMap@@IAEXXZ` (the one void() CMap member about the palette
//   besides the landed ZeroAllUnusedThemePaletteEntries). Callers: the two CMap constructors 0x00820CC0 / 0x008224E0
//   (the landed ctor calls it "InitialisePalette").
// Callees: vector<CThemePaletteEntry>::_M_insert_overflow 0x008F7390 (manifest "std_vector_insert_range_fill"),
//   CMap::AddThemeDefIndexToPalette(unsigned long) 0x008F70F0 (`?AddThemeDefIndexToPalette@CMap@@IAEEK@Z`).
// Layout: retail CMap DefinitionManager +0x1c, ThemePaletteEntryList +0x1a6c (the landed CMap ctor model; Ego_r.pdb +0x1a78);
//   CGameDefinitionManager's global-def CDefPointer +0xd0 (landed 0x00450BFF); retail CGlobalDef InvalidThemeStandin +0x50
//   (landed CGlobalDef::operator= 0x00465EB3); CThemePaletteEntry { ulong ThemeDefIndex +0; bool ThemePaletteIndexUsed +4 }.
// Shape: STLport 4.6 clear() = erase(begin(), end()) through __copy_ptrs(__false_type) -> the random-access __copy loop
//   (its `end - end` count is not folded) and the empty trivial _Destroy; the 256 push_backs use one entry local built
//   before the loop. The STLport body of _M_insert_overflow (stlport/fable_containers.h, equal to 0x008F7390) in view lets VC7.1 forward the
//   entry's zero ThemeDefIndex from ebx in the inline copy-construct (`mov [eax],ebx`) as retail does.
#include "stlport/fable_containers.h"

class CGlobalDef {
public:
    unsigned char _pad00[0x50];
    long InvalidThemeStandin;                           // +0x50
};
template <class T> class CDefPointer {
public:
    T* Data;
    T& operator*() const { return *Data; }
};
class CGameDefinitionManager {
public:
    unsigned char _base[0xd0];                          // CDefinitionManager
    CDefPointer<const CGlobalDef> PGlobalDef;           // +0xd0
    const CGlobalDef& PeekGlobalDef() const { return *PGlobalDef; }
};

class CThemePaletteEntry {
public:
    unsigned long ThemeDefIndex;                        // +0x00
    bool ThemePaletteIndexUsed;                         // +0x04
    CThemePaletteEntry(unsigned long themeDefIndex, bool used) : ThemeDefIndex(themeDefIndex), ThemePaletteIndexUsed(used) {}
    void SetThemePaletteIndexUsed(bool used) { ThemePaletteIndexUsed = used; }
};

class CMap {
public:
    unsigned char _pad00[0x1c];
    const CGameDefinitionManager* DefinitionManager;    // +0x1c
    unsigned char _pad20[0x1a6c - 0x20];
    std::vector<CThemePaletteEntry> ThemePaletteEntryList;   protected: // +0x1a6c
    unsigned char AddThemeDefIndexToPalette(unsigned long themeDefIndex); public:   // 0x008F70F0
    protected:
    void InitThemePalette();
    public:
};

void CMap::InitThemePalette()
{
    ThemePaletteEntryList.clear();
    CThemePaletteEntry entry(0, false);
    for (long i = 0; i < 256; ++i) {
        ThemePaletteEntryList.push_back(entry);
        ThemePaletteEntryList[i].SetThemePaletteIndexUsed(false);
    }
    ThemePaletteEntryList[0].SetThemePaletteIndexUsed(true);
    AddThemeDefIndexToPalette(DefinitionManager->PeekGlobalDef().InvalidThemeStandin);
}