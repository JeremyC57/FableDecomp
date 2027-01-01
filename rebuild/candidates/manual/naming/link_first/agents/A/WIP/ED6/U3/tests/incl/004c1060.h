extern "C" void* __fastcall Place(void* result, const CThing* thing, float interpolate);
namespace { C3DVector __fastcall GetRenderPositionForThing(const CThing& thing, float interpolate) { C3DVector v; Place(&v, &thing, interpolate); return v; } }
extern "C" void __fastcall SortPrimary(void* first, void* last, int first_kind);
inline int WhichEnd(CSortPrimaryMeshesFirst) { return 1; } inline int WhichEnd(CSortPrimaryMeshesLast) { return -1; }
namespace std { template<class I, class C> void __fastcall sort(I first, I last, C c) { SortPrimary(first, last, WhichEnd(c)); } }
//S class CSortPrimaryMeshesFirst { char A; }; class CSortPrimaryMeshesLast { char A; }; namespace std { template<class I, class C> void __fastcall sort(I first, I last, C c); template<> void __fastcall sort(Info* first, Info* last, CSortPrimaryMeshesFirst) { Sort(first, last, 1); } template<> void __fastcall sort(Info* first, Info* last, CSortPrimaryMeshesLast) { Sort(first, last, -1); } }|||extern "C" void __fastcall SortPrimary(void* first, void* last, int kind) { Sort((Info*)first, (Info*)last, kind); }
