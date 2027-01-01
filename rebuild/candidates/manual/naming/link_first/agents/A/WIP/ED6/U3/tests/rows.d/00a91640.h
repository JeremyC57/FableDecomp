//T C3DPrimitive2::InitialiseFromMeshFileData: vector<C3DVertex2>::erase(first, last) and the growth of a vector of C3DVector, called by themselves
//P heap growwords
// the row's object names these as well; no path of this test reaches them
namespace N3DPrimitive { class CAnimatedBlock; class CStaticBlock; class CTriangleList; } class C3DClothPrimitive; class C3DGroup2; class C3DVector; template<class T> class CCountedPointer; template<class T> class CIVCountedPointer; static void Unused() { CHECK(!"reached"); exit(2); }
template<class T> void __fastcall GFExplicitNew(T*, unsigned long) { Unused(); } template void __fastcall GFExplicitNew(N3DPrimitive::CAnimatedBlock*, unsigned long); template void __fastcall GFExplicitNew(N3DPrimitive::CStaticBlock*, unsigned long);
namespace std { struct random_access_iterator_tag; struct __false_type; template<class I, class O, class D> O __fastcall __copy(I, I, O to, const random_access_iterator_tag&, D*) { Unused(); return to; } template<class I> void __fastcall __destroy_aux(I, I, const __false_type&) { Unused(); } template<class I, class N, class T> I __fastcall uninitialized_fill_n(I to, N, const T&) { Unused(); return to; }
template CIVCountedPointer<N3DPrimitive::CTriangleList>* __fastcall __copy(CIVCountedPointer<N3DPrimitive::CTriangleList>*, CIVCountedPointer<N3DPrimitive::CTriangleList>*, CIVCountedPointer<N3DPrimitive::CTriangleList>*, const random_access_iterator_tag&, int*); template C3DVector* __fastcall __copy(C3DVector*, C3DVector*, C3DVector*, const random_access_iterator_tag&, int*);
template void __fastcall __destroy_aux(CCountedPointer<C3DClothPrimitive>*, CCountedPointer<C3DClothPrimitive>*, const __false_type&); template void __fastcall __destroy_aux(CCountedPointer<C3DGroup2>*, CCountedPointer<C3DGroup2>*, const __false_type&); template void __fastcall __destroy_aux(CIVCountedPointer<N3DPrimitive::CTriangleList>*, CIVCountedPointer<N3DPrimitive::CTriangleList>*, const __false_type&); template C3DVector* __fastcall uninitialized_fill_n(C3DVector*, unsigned int, const C3DVector&); }
//D ??$GFExplicitNew@VCAnimatedBlock@N3DPrimitive@@@@YIXPAVCAnimatedBlock@N3DPrimitive@@K@Z
//D ??$GFExplicitNew@VCStaticBlock@N3DPrimitive@@@@YIXPAVCStaticBlock@N3DPrimitive@@K@Z
//D ??$__copy@PAV?$CIVCountedPointer@VCTriangleList@N3DPrimitive@@@@PAV1@H@std@@YIPAV?$CIVCountedPointer@VCTriangleList@N3DPrimitive@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
//D ??$__copy@PAVC3DVector@@PAV1@H@std@@YIPAVC3DVector@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
//D ??$__destroy_aux@PAV?$CCountedPointer@VC3DClothPrimitive@@@@@std@@YIXPAV?$CCountedPointer@VC3DClothPrimitive@@@@0ABU__false_type@0@@Z
//D ??$__destroy_aux@PAV?$CCountedPointer@VC3DGroup2@@@@@std@@YIXPAV?$CCountedPointer@VC3DGroup2@@@@0ABU__false_type@0@@Z
//D ??$__destroy_aux@PAV?$CIVCountedPointer@VCTriangleList@N3DPrimitive@@@@@std@@YIXPAV?$CIVCountedPointer@VCTriangleList@N3DPrimitive@@@@0ABU__false_type@0@@Z
//D ??$uninitialized_fill_n@PAVC3DVector@@IV1@@std@@YIPAVC3DVector@@PAV1@IABV1@@Z
struct Vertex { int At[8]; }; extern "C" Vertex* __fastcall Erase(Vec* self, void*, Vertex* first, Vertex* last); extern "C" void __fastcall GrowVectors(Vec*, void*, void*, const void*, const void*, unsigned int, bool);
//X 00a96a90 Erase 16
//X 0066e370 GrowVectors 28
int main()
{
    GrowthOf<3>(GrowVectors);
    for (int turn = 0; turn < 8000; ++turn) {
        int size = Random(20), from = Random(size + 1), n = Random(size - from + 1), i; Vertex c[21], was[21]; for (i = 0; i < 21 * 8; ++i) was[0].At[i] = c[0].At[i] = Random(1 << 20); Vec v = { (char*)c, (char*)(c + size), (char*)(c + 20) };
        CHECK(Erase(&v, 0, c + from, c + from + n) == c + from && v.First == (char*)c && v.Last == (char*)(c + size - n) && v.End == (char*)(c + 20)); for (i = 0; i < size - n; ++i) CHECK(!memcmp(c + i, was + (i < from ? i : i + n), sizeof(Vertex))); for (i = size - n; i < 21; ++i) CHECK(!memcmp(c + i, was + i, sizeof(Vertex))); if (g_fails > 10) break;
    }
