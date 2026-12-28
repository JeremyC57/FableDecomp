// Behaviour test for 0x00BCD660, CEngineInternalPrimitiveWeaponTrail::Update(primitive, flags). It links the row's object.
// The values of the primitive are taken over, and its list of trail entries is laid out in two rows of points and one of times, whatever was there before.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@UpdateTrail@16=?Update@CEngineInternalPrimitiveWeaponTrail@@UAEXABVCEnginePrimitive@@K@Z")
#pragma comment(linker, "/alternatename:?SetFadeDistanceWithGamePrimitiveDefaults@CEngineInternalPrimitiveBase@@IAEXM@Z=@SetFade@12")
#pragma comment(linker, "/alternatename:?resize@?$vector@MV?$allocator@M@std@@@std@@QAEXIABM@Z=@ResizeTimes@16")
#pragma comment(linker, "/alternatename:??4?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEAAV01@ABV01@@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Point { float X, Y, Z; };
struct Node { Node *Next, *Previous; Point Top, Bottom; float Time; };
struct Primitive { long Head[3]; Node* Trail; unsigned long GraphicIndex, GraphicFrame, TrailType; float SkipPoints, FadeStart; unsigned char Alpha; float CurrentTime, FallOffTime; };
struct Points { Point *First, *Last, *End; };
struct Internal {
    long Before[3]; unsigned long Flags; long Base[14];
    unsigned long TrailType, GraphicIndex, GraphicFrame; unsigned char Alpha; float SkipPoints;
    struct { Points *First, *Last, *End; } Trail; struct { float *First, *Last, *End; } Times;
    float CurrentTime, FallOffTime;
};
extern "C" void __fastcall UpdateTrail(Internal* internal, int, const Primitive* primitive, unsigned long flags);

static Internal* g_internal;
static int g_fades, g_bad;
extern "C" void __fastcall SetFade(Internal* internal, int, float distance) { if (internal != g_internal || distance != 12.5f) g_bad = 1; ++g_fades; }

// 0x00442770, the resize of a vector of 4-byte values
struct Floats { float *First, *Last, *End; };
extern "C" void __fastcall ResizeTimes(Floats* times, int, unsigned n, const float* x)
{
    if ((void*)times != &g_internal->Times || *x != 0.0f) g_bad = 1;
    unsigned size = times->Last - times->First;
    if (n > (unsigned)(times->End - times->First)) { times->First = (float*)std::realloc(times->First, n * sizeof(float)); times->End = times->First + n; }
    while (size < n) times->First[size++] = *x;
    times->Last = times->First + n;
}
class C3DVector; template<class T> class CArray;
namespace std {   // std::fill for the rows, 0x00BCD8F0: both rows are made behind the old end, so there is nothing to fill
template<class I, class V> void __fastcall fill(I first, I last, const V& x);
template<> void __fastcall fill(CArray<C3DVector>* first, CArray<C3DVector>* last, const CArray<C3DVector>&) { if (first != last) g_bad = 1; }
}

static bool Run(Internal* in, int n, unsigned long flags)
{
    Node nodes[7], end; Primitive p;
    std::memset(&p, 0xCD, sizeof p); std::memset(&end, 0xCD, sizeof end);
    p.Trail = &end; p.GraphicIndex = 11; p.GraphicFrame = 12 + n; p.TrailType = 2; p.SkipPoints = 0.5f; p.FadeStart = 12.5f; p.Alpha = 200; p.CurrentTime = 3.5f; p.FallOffTime = 4.5f;
    Node* last = &end;
    for (int i = 0; i < n; ++i) {
        Point top = { 1.0f + i, 2.0f + i, 3.0f + i }, bottom = { -1.0f - i, -2.0f - i, -3.0f - i };
        nodes[i].Top = top; nodes[i].Bottom = bottom; nodes[i].Time = 10.0f * i; nodes[i].Previous = last; last->Next = &nodes[i]; last = &nodes[i];
    }
    last->Next = &end; end.Previous = last;
    g_internal = in; g_fades = 0;
    UpdateTrail(in, 0, &p, flags);
    if (g_bad || g_fades != 1 || in->Flags != flags || in->TrailType != 2 || in->GraphicIndex != 11 || in->GraphicFrame != 12u + n || in->Alpha != 200 || in->SkipPoints != 0.5f || in->CurrentTime != 3.5f || in->FallOffTime != 4.5f) return false;
    if (in->Trail.Last - in->Trail.First != 2 || in->Times.Last - in->Times.First != n) return false;
    for (int row = 0; row < 2; ++row) {
        if (in->Trail.First[row].Last - in->Trail.First[row].First != n) return false;
        for (int i = 0; i < n; ++i) if (std::memcmp(&in->Trail.First[row].First[i], row ? &nodes[i].Bottom : &nodes[i].Top, sizeof(Point))) return false;
    }
    for (int i = 0; i < n; ++i) if (in->Times.First[i] != 10.0f * i) return false;
    for (int i = 0; i < 18; ++i) if (i != 3 && ((unsigned long*)in)[i] != 0xABABABAB) return false;                   // the rest of the base is not touched
    return true;
}

int main()
{
    static const int counts[] = { 3, 7, 7, 1, 0, 5, 0 };                                                                // growing, the same, shrinking, none
    Internal in;
    std::memset(&in, 0xAB, sizeof in); std::memset(&in.Trail, 0, sizeof in.Trail); std::memset(&in.Times, 0, sizeof in.Times);
    for (int i = 0; i < 7; ++i) if (!Run(&in, counts[i], 100 + i)) { std::printf("00bcd660_TEST FAIL step %d\n", i); return 1; }
    std::free(in.Trail.First[0].First); std::free(in.Trail.First[1].First); std::free(in.Trail.First); std::free(in.Times.First);
    std::printf("00bcd660_TEST PASS\n");
    return 0;
}
