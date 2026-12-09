//   (1) STLport's out-of-line `__find(first, last, val, __true_type)` gets its real four-way-unrolled body in the TU under
//       auto_inline(off) + noinline. VC7.1 then homes the empty tag in the live `map` slot (GOTCHAS 24l recipe).
//   (2) A named `CThingMapInfo* pinfo = &info;` declared before `--info.RefCount` splits the decrement (load / dec / &info
//       store / store) as retail does.
//   (3) ThingMaps operator[] is STLport's `*(begin() + i)`: one more inline level loads Dimensions.X before _M_start.
//   (4) `__find(ActiveThingMaps.begin(), ActiveThingMaps.end(), ...)` through inline begin()/end() loads _M_start into ecx
//       before the pushes.
//   (5) An inline `CWorldMap::GetGameMaps()` accessor materialises the record address (`lea ecx,[eax+ecx*8]`) before
//       the TLY load.
//   The vector erase tests `_M_finish != next`.
// CThingMapManager::RemoveGameMap(long map) -- release every 128x128 thing-map cell the game map's area touches; a cell whose reference count drops to zero leaves the active list and its CThingMap is deleted; then the game map leaves the active set
// Leaf: ?RemoveGameMap@CThingMapManager
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00638340, length 334 bytes, `ret 4`.
//   Name from Ego_r.pdb (`?RemoveGameMap@CThingMapManager@NThingMap@@QAEXJ@Z`).
// Callees: PWorld virtual slot 12 (+0x30, the world map), STLport __find(first, last, const T&, tag) @ 0x006387F0 (same-TU body)
//   (`__fastcall`), memmove @ 0x00BFEAE6, the cell map's virtual deleting destructor (slot 0, `push 1`), the active set's
//   erase(iterator, iterator) @ 0x00638EE0 (iterators by value).
// Layout (retail): as 0x006381A0 -- ThingMaps +0x08, ActiveThingMaps +0x14, ActiveGameMaps +0x20 (STLport set<long>:
//   header node pointer first; node left +8, right +0xc, value +0x10), Dimensions.X +0x30; the world map's game-map
//   records (0x48 bytes, area box first) at +0x20.
// nfb21 (DEF69, D-DEF64-6): the made-up CLongSet stand-in replaced by std::set<long> on stlport/fable_map.h (Ego_r.pdb CThingMapManager::ActiveGameMaps
//   is set<long>); erase(const key_type&) is the header's STLport text, its erase(first, last) bound at 0x00638EE0. Self and bytes unchanged.
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_POSTINC
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DISTANCE   // STLport _tree.c text: distance(first, last), its count dead here
#define FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27   // pick-any: _Rb_global<bool>::_M_increment 0x004292C0
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY
#include "stlport/fable_map.h"
#include "fable_compiler.h"
class C2DBoxI { public: long TLX, TLY, BRX, BRY; };
class C2DExtentsI { public: long X, Y; };
struct CGameMapRecord {
    C2DBoxI       Area;                                 // +0x00
    unsigned char _pad10[0x48 - 0x10];
};
class CWorldMap { public:
    unsigned char   _pad00[0x20];
    CGameMapRecord* GameMaps;                           // +0x20
    CGameMapRecord* GetGameMaps() const { return GameMaps; }
};
class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual CWorldMap* GetWorldMap();                   // slot 12 (+0x30)
};

struct CThingMap {
    virtual ~CThingMap();
};
struct CThingMapInfo {
    CThingMap* PThingMap;
    long       RefCount;
};

#include <string.h>
struct __true_type { __true_type() {} };
#pragma auto_inline(off)
__declspec(noinline) CThingMapInfo** __fastcall __find(CThingMapInfo** first, CThingMapInfo** last, CThingMapInfo* const& value, const __true_type&)   // 0x006387F0
{
    int trip_count = (last - first) >> 2;
    for (; trip_count > 0; --trip_count) {
        if (*first == value) return first;
        ++first;
        if (*first == value) return first;
        ++first;
        if (*first == value) return first;
        ++first;
        if (*first == value) return first;
        ++first;
    }
    switch (last - first) {
    case 3:
        if (*first == value) return first;
        ++first;
    case 2:
        if (*first == value) return first;
        ++first;
    case 1:
        if (*first == value) return first;
    case 0:
    default:
        return last;
    }
}
#pragma auto_inline(on)
struct CThingMapInfoPtrVector {                         // STLport vector<CThingMapInfo*>
    CThingMapInfo** _M_start;
    CThingMapInfo** _M_finish;
    CThingMapInfo** _M_end_of_storage;
    CThingMapInfo** begin() { return _M_start; }
    CThingMapInfo** end() { return _M_finish; }
    CThingMapInfo** erase(CThingMapInfo** position)
    {
        CThingMapInfo** next = position + 1;
        if (_M_finish != next)
            memmove(position, next, (char*)_M_finish - (char*)next);
        --_M_finish;
        return position;
    }
};
struct CThingMapInfoVector {
    CThingMapInfo* _M_start;
    CThingMapInfo* _M_finish;
    CThingMapInfo* _M_end_of_storage;
    CThingMapInfo* begin() { return _M_start; }
    CThingMapInfo& operator[](unsigned int i) { return *(begin() + i); }
};

struct CThingMapManager {
    void*                   __vftable;                  // +0x00
    CWorld*                 PWorld;                     // +0x04
    CThingMapInfoVector     ThingMaps;                  // +0x08
    CThingMapInfoPtrVector  ActiveThingMaps;            // +0x14
    std::set<long>          ActiveGameMaps;             // +0x20
    long                    NoThings;                   // +0x2c
    C2DExtentsI             Dimensions;                 // +0x30
    void SetGameMapInactive(long game_map) { ActiveGameMaps.erase(game_map); }   // Ego_r / FableWin ?SetGameMapInactive@CThingMapManager@NThingMap@@IAEXJ@Z, expanded in line here
    void RemoveGameMap(long map);
};

void CThingMapManager::RemoveGameMap(long map)
{
    const C2DBoxI& area = PWorld->GetWorldMap()->GetGameMaps()[map].Area;
    for (long y = area.TLY / 128; y <= area.BRY / 128; ++y) {
        for (long x = area.TLX / 128; x <= area.BRX / 128; ++x) {
            CThingMapInfo& info = ThingMaps[y * Dimensions.X + x];
            CThingMapInfo* pinfo = &info;
            if (--info.RefCount == 0) {
                ActiveThingMaps.erase(__find(ActiveThingMaps.begin(), ActiveThingMaps.end(), pinfo, __true_type()));
                delete info.PThingMap;
                info.PThingMap = 0;
            }
        }
    }
    SetGameMapInactive(map);
}