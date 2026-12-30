// Behaviour test for 0x00B21A00: CSplinePosParamData(spline) -- the spline is kept and one word 0 is made for each of its points
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Point { float X, Y, Z; }; struct Points { Point* First; Point* Last; Point* End; };
struct Spline { Points Control; float Tension; bool Connected; char Rest[3]; };
static void Make(Points& points, int count, int room, float value) { points.First = count + room ? (Point*)malloc((count + room) * sizeof(Point)) : 0; points.Last = points.First + count; points.End = points.Last + room; for (int i = 0; i < count; ++i) { points.First[i].X = value + i; points.First[i].Y = value + i + 0.25f; points.First[i].Z = value + i + 0.5f; } }
static bool Holds(const Points& points, int count, float value) { if (points.Last - points.First != count) return false; for (int i = 0; i < count; ++i) if (points.First[i].X != value + i || points.First[i].Y != value + i + 0.25f || points.First[i].Z != value + i + 0.5f) return false; return true; }
struct Words { unsigned long* First; unsigned long* Last; unsigned long* End; };
extern "C" void __fastcall ResizeWords(Words* self, void*, unsigned int count, const unsigned long* value) { CHECK(self->First == 0 && self->Last == 0 && self->End == 0 && *value == 0); if (count > 16) { CHECK(count == 170000000); self->First = 0; self->Last = self->First + count; return; } static unsigned long store[16]; self->First = store; self->Last = self->End = store + count; Log("words"); }
#pragma comment(linker, "/alternatename:?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z=@ResizeWords@16")

extern "C" void* __fastcall Function(void* self, void*, const Spline* spline);
#pragma comment(linker, "/alternatename:@Function@12=??0CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z")

// Named by other functions of the object, never called here.
extern "C" void Unexpected() { printf("unexpected call\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAE@I@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadBinary@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAEXAAVCDataInputStream@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadBinary@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXAAVCDataInputStream@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteEBOOL@CDataOutputStream@@QAEX_N@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteFloat@CDataOutputStream@@QAEXM@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Read3DVector@CDataInputStream@@QAE?AVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@VC3DVector@@@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@VC3DVector@@@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?WriteSLONG@CDataOutputStream@@QAEXJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@J@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@J@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@_N@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@_N@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferIn@?$CPersistContext_TransferableComponent@M@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferOut@?$CPersistContext_TransferableComponent@M@@EAEXAAVCPersistContext@@AAVCCharString@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferObjectLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableComponentGenericType@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?TransferObjectSaveText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableComponentGenericType@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?Write3DVector@CDataOutputStream@@QAEXABVC3DVector@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?CheckCRC@CPersistContext@@IAEXPBD@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?DatabaseSerialise@CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@3@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?DatabaseSerialise@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXAAVCPersistContext@@ABVCEmitterDatabaseSerialiseInfo@3@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??H@YI?AVCCharString@@ABV0@0@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GFIntToCharString@@YI?AVCCharString@@J@Z=_Unexpected")
class C3DVector { public: float X, Y, Z; };
namespace std { template<class T> class allocator; template<class T, class A> class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned int count, I first, I last); };
template<> template<> C3DVector* vector<C3DVector, allocator<C3DVector> >::_M_allocate_and_copy<const C3DVector*>(unsigned int count, const C3DVector* first, const C3DVector* last) { C3DVector* place = count ? (C3DVector*)malloc(count * sizeof(C3DVector)) : 0; if (first != last) memcpy(place, first, (char*)last - (char*)first); return place; } }
namespace std { template<class I, class S, class T> I __fastcall uninitialized_fill_n(I first, S count, const T& value); template<> C3DVector* __fastcall uninitialized_fill_n<C3DVector*, unsigned int, C3DVector>(C3DVector*, unsigned int, const C3DVector&) { Unexpected(); return 0; } }
int main()
{
    for (int count = 0; count < 12; ++count) {
        static char data[0x20]; Spline spline; Make(spline.Control, count, 2, 5); memset(data, 0x5A, sizeof data); CHECK(Function(data, 0, &spline) == data); EXPECT("words ");
        CHECK(At<const Spline*>(data, 4) == &spline && At<Words>(data, 0xC).Last - At<Words>(data, 0xC).First == count); CHECK(At<long>(data, 0) == 0x5A5A5A5A && At<long>(data, 8) == 0x5A5A5A5A && At<long>(data, 0x18) == 0x5A5A5A5A);
    }
    { static char data[0x20]; Spline spline; spline.Control.First = (Point*)0x100; spline.Control.Last = spline.Control.First + 170000000; CHECK(Function(data, 0, &spline) == data && At<Words>(data, 0xC).Last - At<Words>(data, 0xC).First == 170000000); }        // only the count is looked at
    printf(g_fails ? "00b21a00_TEST FAIL\n" : "00b21a00_TEST PASS\n");
    return g_fails ? 1 : 0;
}
