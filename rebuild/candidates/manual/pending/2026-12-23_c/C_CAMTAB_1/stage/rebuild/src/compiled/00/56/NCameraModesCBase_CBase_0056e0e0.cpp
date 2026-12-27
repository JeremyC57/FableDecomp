// NCameraModes::CBase::~CBase() -- camera-mode root destructor: own vtable, then the members in reverse: GoTo's two attractor lists, the SubComponents vector of counted pointers, the camera-mode def pointer release, LookAt's two attractor lists
// Leaf: ??1CBase@NCameraModes@@UAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Count->Info are the header CCountedPointer's (same offsets).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056E0E0, length 101 bytes (+11 int3 padding).
// Label correction: catalogued as CTCActionUseBed::~CTCActionUseBed (propagated); the only caller is the deleting destructor
// 0x0056E1F0, slot 0 of vtable 0x0124DD74 = NCameraModes::CBase (rtti-vtables.tsv), and the vtable stored here is that one.
// Callees: list<pair<C3DVector,float>>::~list @ 0x0056CF20 (x4; catalog label "CGuiControlTreePane::SortTreeRecursively" is a
// byte-twin), _Destroy_range<CCountedPointer<NCameraModes::CSubComponentBase>> @ 0x0056DBF0 (landed; `__fastcall` first/last,
// the iterator tag by reference at `lea [esp+7]`), free @ 0x00BFEA14.
// Shape: no base destructor (root class). The inline CDefPointer dtor keeps its zero store inside the null test and calls the
// def's inline ReleaseTemporary() (`dec [ecx+4] ; jne` with no reload; writing the decrement in the dtor itself re-reads the
// pointer); the vector dtor loads finish into edx before start into ecx.
// Layout: Ego_r.pdb NCameraModes::CBase (PDB 0xC8, retail 0xA4: STLport lists are 4 bytes, vectors 12): LookAt
// (CPhysicsState, 0x30 retail) +0x10 with Attractors +0x34 / IncidentalAttractors +0x38, CameraManager +0x40,
// PCameraModeDef +0x44, SubComponents +0x48, GoTo +0x54 (lists +0x78/+0x7C), CameraFOV +0x84 .. ViewOccluded +0xA0.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "engine/NCameraModes_CBase.h"

NCameraModes::CBase::~CBase()
{
}
