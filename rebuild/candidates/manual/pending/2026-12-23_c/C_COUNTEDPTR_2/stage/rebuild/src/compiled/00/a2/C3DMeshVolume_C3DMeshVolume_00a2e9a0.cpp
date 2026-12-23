// C3DMeshVolume::C3DMeshVolume(const C3DMeshFileVolumeChunk&, CMovableResourceMemoryPool*) -- copies the chunk's volume name and builds a new containment volume from the chunk's planes
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2E9A0, length 126 bytes.
// Leaf: ??0C3DMeshVolume@@QAE@ABUC3DMeshFileVolumeChunk@@PAVCMovableResourceMemoryPool@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Callees: 0x0099E4B0 CCharString(), 0x0099EFB0 CCharString::operator=, 0x00BFEA1A operator new(0x10),
// 0x00A752D0 CContainmentVolume() (propagated label C3DGroup2), 0x00A31640 CCountedPointer<T>::Reset(T*),
// 0x00A755C0 CContainmentVolume::Initialise(const CPlane*, unsigned long, CMovableResourceMemoryPool*).
// Layout: C3DMeshVolume (PDB, 12 bytes; landed default ctor 0x00A0A3D0): Name +0, ConvexVolume +4
// (CCountedPointer<CContainmentVolume>: object +4, count block +8). The volume chunk keeps its name at +0x2c
// and its planes (retail three-pointer CArray of 16-byte CPlane) at +0x30.
// Shape: member constructors (the string's out-of-line default ctor, the counted pointer's inline zeroing),
// then body assignments; the counted pointer is addressed once (`lea esi,[edi+4]`) and reused for Reset and
// the object fetch. The plane data goes through the CArray GetData() idiom (`Size() > 0 ? first : this`, `ja`).
class CCharString { public:
    char* m_pString;
    CCharString();                                       // 0x0099E4B0
    const CCharString& operator=(const CCharString& other);    // 0x0099EFB0
};

class CPlane { public: float A, B, C, D; };                     // 16 bytes
// LF3 link-first (2026-12-19, kit LF3_DDFIX_1): CContainmentVolume from the shared header (the polymorphic retail class, ctor 0x00A752D0,
//   Initialise 0x00A755C0), so this unit's pick-any CCountedPointer<CContainmentVolume>::DeleteData copy deletes through vtable slot 0 as
//   retail 0x00A110D0 does (was a local non-polymorphic 0x10-byte model whose copy differed).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the release copy equals the landed row (CContainmentVolume 0x00824390)
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#include "engine/CContainmentVolume.h"

#include "engine/CCountedPointer.h"

template<class T> class CArray { public:                        // retail CArray<T>: begin/end/capacity
    T* m_begin; T* m_end; T* m_capacity;
    unsigned long Size() const { return (unsigned long)(m_end - m_begin); }
    const T* GetData() const { return Size() > 0 ? m_begin : (const T*)this; }
};

struct C3DMeshFileVolumeChunk {
    unsigned char  _pad00[0x2c];
    CCharString    Name;                                 // +0x2c
    CArray<CPlane> Planes;                               // +0x30
};

class C3DMeshVolume { public:
    CCharString                         Name;            // +0x00
    CCountedPointer<CContainmentVolume> ConvexVolume;    // +0x04
    C3DMeshVolume(const C3DMeshFileVolumeChunk& chunk, CMovableResourceMemoryPool* pool);
};

C3DMeshVolume::C3DMeshVolume(const C3DMeshFileVolumeChunk& chunk, CMovableResourceMemoryPool* pool)
{
    Name = chunk.Name;
    ConvexVolume.Reset(new CContainmentVolume);
    ConvexVolume->Initialise(chunk.Planes.GetData(), chunk.Planes.Size(), pool);
}