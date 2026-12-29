// Behaviour test of 0x005066E0, run on the object of the row: the parts are built in their order, the sizes come from area and shift, the placement gets one place for each block, everything else starts empty
#define ROW "005066e0"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static void *g_region, *g_map; static long g_block[14];
class CWorldMap;
class CMainGameComponent;
class CWorld;
class C2DBoxI;
class CCharString;
namespace std { template <class, class> struct pair; }
namespace std { template <class> struct _Select1st; }
namespace std { template <class> struct less; }
namespace std { template <class> class allocator; }
namespace std { template <class, class, class, class, class> class _Rb_tree; }
class CBaseIntelligentPointer;
class CRegion;
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class vector; }
class CMapInfo;
class C3DVector;
class CDrawMapInfo;
class CAFile;
template <class> class CCountedPointer;
namespace std { template <class, class, class> class set; }
class C2DCoordI;
class CMap;
class CASuspendableProcess;
namespace NThingMap { class CThingMapManager; }
class CBaseClassNonCopyable;
class CWorldMap { public: CWorldMap(CMainGameComponent const & a0, CWorld & a1, C2DBoxI const & a2, unsigned long a3); public: virtual long DrawGetFrame() const; public: virtual bool DrawFindLastUnblockedThemePositionAndReportCollision(C3DVector const & a0, C3DVector const & a1, C3DVector & a2) const; public: virtual bool DrawFindLastUnblockedGroundPositionAndReportCollision(C3DVector const & a0, C3DVector const & a1, C3DVector & a2) const; public: virtual long DrawGetMyPlayerMapNumber() const; public: virtual C3DVector DrawConvertWorldMapCoordsToLocalCoords(long a0, C3DVector const & a1) const; public: virtual float DrawGetSizeZAt(C3DVector const & a0, float a1) const; public: virtual bool DrawIsPosInMap(C3DVector const & a0) const; public: virtual long DrawGetGranularity() const; public: virtual C2DBoxI DrawGetDimensions() const; public: virtual CDrawMapInfo DrawGetMapInfo(long a0) const; public: virtual long DrawGetNoMaps() const; protected: virtual long AllocateNewMap(); protected: virtual void LoadScriptBrushesFromFile(long a0, CCountedPointer<CAFile> a1); public: virtual void HeightAreaChanged(C2DBoxI const * a0); public: virtual void Update(); public: virtual std::set<CCharString, std::less<CCharString>, std::allocator<CCharString> > GetLoadableSections() const; public: virtual bool IsPosChangeable(C2DCoordI const & a0) const; public: virtual bool IsMapChangeable(long a0) const; public: virtual C2DCoordI GetMapPos(long a0) const; public: virtual void PostRegionLoad(long a0); public: virtual void GetAllLoadedMapsInArea(C2DBoxI const & a0, std::vector<unsigned long, std::allocator<unsigned long> > & a1) const; public: virtual void GetAllMapsInArea(C2DBoxI const & a0, std::vector<unsigned long, std::allocator<unsigned long> > & a1) const; public: virtual CMap const & PeekMap(long a0) const; public: virtual CMap & GetMap(long a0); public: virtual long GetMapNumberAt(C2DCoordI const & a0) const; public: virtual long GetMapNumberAt(C3DVector const & a0) const; public: virtual CMap const & PeekMapAt(C2DCoordI const & a0) const; public: virtual CMap & GetMapAt(C2DCoordI const & a0); public: virtual C2DBoxI const & GetDimensions() const; public: virtual long GetGranularity() const; public: virtual bool IsMapUsed(long a0) const; public: virtual bool IsMapLoaded(long a0) const; public: virtual void ForceUnload(long a0); public: virtual void ForceLoad(long a0); public: virtual void PostLoadTopology(long a0); public: virtual void LoadTopologyFromFile(long a0, CCountedPointer<CAFile> a1, CASuspendableProcess & a2); public: virtual void RemoveLevel(long a0); public: virtual void SaveToFile(CAFile & a0); public: virtual void LoadFromFile(CAFile & a0, long a1); public: virtual void DeleteAllRegions(); public: virtual void DeleteAllLevels(); public: virtual ~CWorldMap();  friend int __cdecl ::main(); };
class C2DBoxI { public: long v; };
class CCharString { public: ~CCharString();  friend int __cdecl ::main(); };
namespace std { template<> struct less<CCharString> { }; }
namespace std { template<> class _Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, long> > > { public: ~_Rb_tree();  friend int __cdecl ::main(); }; }
class CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); public: CBaseIntelligentPointer();  friend int __cdecl ::main(); };
class CRegion { public: CRegion(CRegion const & a0); public: ~CRegion(); public: CRegion();  friend int __cdecl ::main(); };
namespace std { template<> class vector<unsigned short, std::allocator<unsigned short> > { public: void _M_fill_insert(unsigned short * a0, unsigned int a1, unsigned short const & a2);  friend int __cdecl ::main(); }; }
namespace std { template<> class vector<CMapInfo, std::allocator<CMapInfo> > { public: vector(unsigned int a0);  friend int __cdecl ::main(); }; }
class C3DVector { public: long v; };
class CDrawMapInfo { public: long v; };
template<> class CCountedPointer<CAFile> { };
namespace std { template<> class set<CCharString, std::less<CCharString>, std::allocator<CCharString> > { }; }
class C2DCoordI { public: long v; };
namespace NThingMap { class CThingMapManager { public: CThingMapManager();  friend int __cdecl ::main(); }; }
class CBaseClassNonCopyable { protected: CBaseClassNonCopyable();  friend int __cdecl ::main(); };
void __cdecl operator delete(void * a0) { }
std::_Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long> >, std::less<CCharString>, std::allocator<std::pair<CCharString const, long> > >::~_Rb_tree() { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Did('i', (long)this); }
CRegion::CRegion(CRegion const & a0) { Did('C', (long)this, (long)&a0 - (long)g_region); }
CRegion::~CRegion() { Did('~', (long)this - (long)g_region); }
CCharString::~CCharString() { }
CRegion::CRegion() { g_region = this; Did('R'); }
void std::vector<unsigned short, std::allocator<unsigned short> >::_M_fill_insert(unsigned short * a0, unsigned int a1, unsigned short const & a2) { Did('f', (long)this, (long)a0, a1, a2); }
std::vector<CMapInfo, std::allocator<CMapInfo> >::vector(unsigned int a0) { Did('M', (long)this, a0); }
long CWorldMap::DrawGetFrame() const { return (long)0; }
bool CWorldMap::DrawFindLastUnblockedThemePositionAndReportCollision(C3DVector const & a0, C3DVector const & a1, C3DVector & a2) const { return (bool)0; }
bool CWorldMap::DrawFindLastUnblockedGroundPositionAndReportCollision(C3DVector const & a0, C3DVector const & a1, C3DVector & a2) const { return (bool)0; }
long CWorldMap::DrawGetMyPlayerMapNumber() const { return (long)0; }
C3DVector CWorldMap::DrawConvertWorldMapCoordsToLocalCoords(long a0, C3DVector const & a1) const { return *(C3DVector*)0; }
float CWorldMap::DrawGetSizeZAt(C3DVector const & a0, float a1) const { return (float)0; }
bool CWorldMap::DrawIsPosInMap(C3DVector const & a0) const { return (bool)0; }
long CWorldMap::DrawGetGranularity() const { return (long)0; }
C2DBoxI CWorldMap::DrawGetDimensions() const { return *(C2DBoxI*)0; }
CDrawMapInfo CWorldMap::DrawGetMapInfo(long a0) const { return *(CDrawMapInfo*)0; }
long CWorldMap::DrawGetNoMaps() const { return (long)0; }
long CWorldMap::AllocateNewMap() { return (long)0; }
void CWorldMap::LoadScriptBrushesFromFile(long a0, CCountedPointer<CAFile> a1) { }
void CWorldMap::HeightAreaChanged(C2DBoxI const * a0) { }
void CWorldMap::Update() { }
std::set<CCharString, std::less<CCharString>, std::allocator<CCharString> > CWorldMap::GetLoadableSections() const { return *(std::set<CCharString, std::less<CCharString>, std::allocator<CCharString> >*)0; }
bool CWorldMap::IsPosChangeable(C2DCoordI const & a0) const { return (bool)0; }
bool CWorldMap::IsMapChangeable(long a0) const { return (bool)0; }
C2DCoordI CWorldMap::GetMapPos(long a0) const { return *(C2DCoordI*)0; }
void CWorldMap::PostRegionLoad(long a0) { }
void CWorldMap::GetAllLoadedMapsInArea(C2DBoxI const & a0, std::vector<unsigned long, std::allocator<unsigned long> > & a1) const { }
void CWorldMap::GetAllMapsInArea(C2DBoxI const & a0, std::vector<unsigned long, std::allocator<unsigned long> > & a1) const { }
CMap const & CWorldMap::PeekMap(long a0) const { return *(CMap*)0; }
CMap & CWorldMap::GetMap(long a0) { return *(CMap*)0; }
long CWorldMap::GetMapNumberAt(C2DCoordI const & a0) const { return (long)0; }
long CWorldMap::GetMapNumberAt(C3DVector const & a0) const { return (long)0; }
CMap const & CWorldMap::PeekMapAt(C2DCoordI const & a0) const { return *(CMap*)0; }
CMap & CWorldMap::GetMapAt(C2DCoordI const & a0) { return *(CMap*)0; }
C2DBoxI const & CWorldMap::GetDimensions() const { return *(C2DBoxI*)0; }
long CWorldMap::GetGranularity() const { return (long)0; }
bool CWorldMap::IsMapUsed(long a0) const { return (bool)0; }
bool CWorldMap::IsMapLoaded(long a0) const { return (bool)0; }
void CWorldMap::ForceUnload(long a0) { }
void CWorldMap::ForceLoad(long a0) { }
void CWorldMap::PostLoadTopology(long a0) { }
void CWorldMap::LoadTopologyFromFile(long a0, CCountedPointer<CAFile> a1, CASuspendableProcess & a2) { }
void CWorldMap::RemoveLevel(long a0) { }
void CWorldMap::SaveToFile(CAFile & a0) { }
void CWorldMap::LoadFromFile(CAFile & a0, long a1) { }
void CWorldMap::DeleteAllRegions() { }
void CWorldMap::DeleteAllLevels() { }
NThingMap::CThingMapManager::CThingMapManager() { Did('T', (long)this); }
void * __cdecl operator new(unsigned int a0) { Did('+', a0); return g_block; }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Did('n', (long)this); }
CWorldMap::~CWorldMap() { }
int main()
{
    static long m[0x100 / 4]; static const long area[4] = { 32, 64, 32 + 40, 64 + 24 }; memset(m, 0x55, sizeof m); long p = (long)m; int o; g_map = m;
    CWorldMap* map = new (m) CWorldMap(*(CMainGameComponent*)0x111, *(CWorld*)0x222, *(C2DBoxI*)area, 3); CHECK((void*)map == m); long* v = m;
    WAS 'n', p); WAS 'M', p + 0x20, 1); WAS 'R'); WAS 'C', v[0x2c / 4], 0); WAS '~', 0); WAS 'i', p + 0xc4); WAS 'i', p + 0xcc); WAS 'f', p + 0x6c, 0, 15, 0); WAS '+', 0x38); WAS 'T', (long)g_block); END;
    CHECK(v[2] == 0x222 && v[3] == 0x111 && v[4] == (long)g_block); long* head = (long*)v[5]; CHECK(*(char*)head == 0 && head[1] == 0 && head[2] == (long)head && head[3] == (long)head && v[6] == 0);
    CHECK(v[0x30 / 4] == v[0x2c / 4] + 0x58 && v[0x34 / 4] == v[0x30 / 4]); for (o = 0x38; o < 0x4c; o += 4) CHECK(W(m, o) == 0); CHECK(((char*)m)[0x4c] == 1 && v[0x50 / 4] == 8 && v[0x54 / 4] == 3 && v[0x58 / 4] == 5 && !memcmp(m + 0x5c / 4, area, 16));
    for (o = 0x6c; o < 0x78; o += 4) CHECK(W(m, o) == 0); char* info = (char*)v[0x78 / 4]; CHECK(v[0x7c / 4] == (long)info + 52 && v[0x80 / 4] == (long)info + 52); for (o = 0; o < 4; ++o) CHECK(info[13 * o] == 0);
    for (o = 0x84; o < 0xa8; o += 4) CHECK(W(m, o) == 0); CHECK(v[0xa8 / 4] == 0x55555500 && v[0xac / 4] == 1); for (o = 0xb0; o < 0xc4; o += 4) CHECK(W(m, o) == 0); CHECK(v[0xc4 / 4] != 0x55555555 && v[0xc4 / 4] == v[0xcc / 4] && v[0xc8 / 4] == 0x55555555 && v[0xd4 / 4] == 0x55550000 && v[0xd8 / 4] == 0x55555555 && v[0] != 0x55555555 && v[1] != 0x55555555 && v[0] != v[1]);
    if (g_bad) { printf("005066e0 FAIL\n"); return 1; }
    printf("005066e0_TEST PASS\n");
    return 0;
}
