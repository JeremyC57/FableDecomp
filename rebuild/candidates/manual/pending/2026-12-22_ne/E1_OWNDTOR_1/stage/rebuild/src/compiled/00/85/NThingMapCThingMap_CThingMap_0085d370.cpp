// NThingMap::CThingMap::CThingMap(CThingMapManager* manager, const C2DBoxI& area) -- empty level-info and cell vectors, the manager and area stored, NoThings 0, then InitMapwhoLevels() and Clear()
// Leaf: ??0CThingMap@NThingMap@@QAE@AAVCThingMapManager@1@ABVC2DBoxI@@@Z
// Naming (DEF70, run tmap): the self was ??0CThingMap@NThingMap@@QAE@PAVCThingMapManager@1@ABUC2DBoxI@1@@Z (manager by pointer, a row-local
//   struct NThingMap::C2DBoxI). Ego_r.pdb 0x00853B90 and FableWin.pdb 0x029D8D20 both carry ??0CThingMap@NThingMap@@QAE@AAVCThingMapManager@1@ABVC2DBoxI@@@Z
//   (manager by reference, the global class C2DBoxI), which is also what engine/NThingMap_CThingMap.h declares and the caller 0x006381A0 binds.
//   Declaration-only change; bytes unchanged. The row keeps its row-local layout model (a full port onto the header is debt).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085D370, length 91 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0 (stores vtable 0x0129A7C4),
// CThingMap::InitMapwhoLevels @ 0x0085D180, CThingMap::Clear @ 0x0085CEC0. Own vtable 0x01276B00.
// Layout (PDB NThingMap::CThingMap, retail vectors 12 bytes): MapwhoLevelInfo +0x04, Manager
// +0x10, Cells +0x14, Area (C2DBoxI) +0x20, NoThings +0x30.
// Shape: the vtable store precedes the zero stores of the first vector = STLport vectors with
// their own inline constructors (`_M_start(0), _M_finish(0), _M_end_of_storage(0)`) sharing the
// ecx zero register; the area is copied dword by dword through edx -- C2DBoxI has a memberwise
// user copy constructor (the implicit POD copy goes through `lea edx,[esi+20h]` and edi); both
// calls in the body.
class C2DBoxI { public:
    long X0, Y0, X1, Y1;
    C2DBoxI(const C2DBoxI& other) : X0(other.X0), Y0(other.Y0), X1(other.X1), Y1(other.Y1) { }
};
class CBaseClassNonCopyable {
protected:
    CBaseClassNonCopyable();                       // 0x0099A2F0 ??0CBaseClassNonCopyable@@IAE@XZ (protected)
    virtual ~CBaseClassNonCopyable();              // slot 0 (0x0099A300 ??1CBaseClassNonCopyable@@MAE@XZ)
};
namespace NThingMap {
template<class T> struct CRetailVector {
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    CRetailVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
};
class CMapwhoLevelInfo;
class CThingMapCell;
class CThingMapManager;
class CThingMap : public CBaseClassNonCopyable { public:
    CRetailVector<CMapwhoLevelInfo>               MapwhoLevelInfo;   // +0x04
    CThingMapManager*                             Manager;           // +0x10
    CRetailVector< CRetailVector<CThingMapCell> > Cells;             // +0x14
    C2DBoxI                                       Area;              // +0x20
    long                                          NoThings;          // +0x30
    CThingMap(CThingMapManager& manager, const C2DBoxI& area);
    protected: void InitMapwhoLevels(); public:                       // 0x0085D180
    void Clear();                                  // 0x0085CEC0
public:
    virtual ~CThingMap();   // 0x0085D0A0, called by the deleting destructor 0x0085ECF0 in slot 0
};

CThingMap::CThingMap(CThingMapManager& manager, const C2DBoxI& area)
    : MapwhoLevelInfo(), Manager(&manager), Cells(), Area(area), NoThings(0)
{
    InitMapwhoLevels();
    Clear();
}
}