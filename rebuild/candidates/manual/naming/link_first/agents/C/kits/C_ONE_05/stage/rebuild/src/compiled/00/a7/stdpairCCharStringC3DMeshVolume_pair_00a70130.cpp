// std::_Destroy<pair<CCharString, C3DMeshVolume> >(pair<CCharString, C3DMeshVolume>* __pointer) -- the inlined implicit ~pair: destroy a named mesh volume entry: release the volume's counted convex volume, destroy its name, then the key string
// Leaf: ??$_Destroy@U?$pair@VCCharString@@VC3DMeshVolume@@@std@@@std@@YIXPAU?$pair@VCCharString@@VC3DMeshVolume@@@0@@Z
// Name: descriptive (no PDB name set lists this instance): it stands among the sort functions of the same pair; 0x00A6F390 with the same bytes is the destructor itself.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A70130, length 72 bytes, `jmp` tail. 0x00A6F390 is called from the
// introsort partition 0x00A71910 (a sort temporary of a vector<pair<CCharString,C3DMeshVolume>>); 0x00A70130 is the same
// destructor emitted in another TU (no references). The manifest label names the right element type.
// Layout: Ego_r.pdb C3DMeshVolume (0xc) = CCharString Name +0, CCountedPointer<CContainmentVolume> ConvexVolume +4; the pair
// is 0x10 (key +0, volume +4).
// Callees: CCPPointerInfo::DeleteFunc through the block (Data in ecx), operator delete @ 0x00BFE9BC (the block),
// CCharString::~CCharString @ 0x0099EAE0 (x2, the key is the tail jmp).
// Shape: the implicit pair destructor emitted through a qualified explicit destructor call; the inlined ~C3DMeshVolume keeps
// `&second` in esi (`lea esi,[edi+4]` scheduled between the Info test and its je) and ~CCountedPointer re-reads Info.
void __cdecl operator delete(void* p);                       // 0x00BFE9BC

class CCharString {
public:
    void* PStringData;
    ~CCharString();                                          // 0x0099EAE0
};

#include "engine/CCountedPointer.h"

class CContainmentVolume;
class C3DMeshVolume { public:                                       // 0xc bytes
    CCharString                         Name;                // +0x00
    CCountedPointer<CContainmentVolume> ConvexVolume;        // +0x04
};

namespace std {
template<class T1, class T2> struct pair {
    T1 first;
    T2 second;
};
}

typedef std::pair<CCharString, C3DMeshVolume> TNamedMeshVolume;

namespace std {
// STLport 4.6 stl/_construct.h
template <class _Tp> inline void __fastcall _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template void __fastcall _Destroy<TNamedMeshVolume>(TNamedMeshVolume*);
}
