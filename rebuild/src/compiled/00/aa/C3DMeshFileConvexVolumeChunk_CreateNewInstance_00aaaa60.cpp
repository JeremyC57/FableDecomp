// C3DMeshFileConvexVolumeChunkFactory::CreateNewInstance() -- registers `new C3DMeshFileConvexVolumeChunk` (inline ctor, 0x3c bytes) through factory slot 10
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAAA60, length 91 bytes.
// Callees: 0x00BFEA1A operator new, 0x00AA8360 CChunkedFileSuperChunk ctor, 0x0099E4B0 CCharString ctor, vslot +0x28
//
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// CChunkedFileSuperChunk base is 0x34 bytes; in retail TLC it is 0x2c (every derived member sits 8 bytes
// lower, and the vtable slots are the same).  The bytes decide, so this file models the retail layout
// with the PDB member names and says so here instead of including the disagreeing header.
// Leaf: ?CreateNewInstance@C3DMeshFileConvexVolumeChunkFactory@@QAEPAVCChunkedFileSuperChunk@@XZ
// Slot respell (NF548, 2026-11-30; F544-13, R522-7 qualifier respell): the row-local GetChunkInfo (base slot 2 and the C3DMeshFileConvexVolumeChunk
//   override) returns `const CCharString`, as engine/CChunkedFileChunk.h and engine/C3DMeshFileConvexVolumeChunk.h declare it, so the emitted vftable's slot 2
//   names the Ego_r.pdb / FableWin.pdb ?GetChunkInfo@C3DMeshFileConvexVolumeChunk@@UBE?BVCCharString@@XZ the definer row defines (was ?AV). Nothing else changes.
class CCharString { public:
    CCharString();                                      // 0x0099E4B0 default
    CCharString(const char* text, long length);         // 0x0099EBF0 (-1 = strlen)
    CCharString(const CCharString& other);              // 0x0099EC30 copy
    ~CCharString();                                     // 0x0099EAE0
    void* m_pStringData;                                // CCharStringData*
};
CCharString __fastcall operator+(const CCharString& left, const CCharString& right);   // 0x0099F570
CCharString __fastcall operator+(const char* left, const CCharString& right);          // 0x0099F690
CCharString __fastcall GFIntToCharString(long value);                                  // 0x0099F830

class CMatrix3x4 { public: float m_row[3][4]; };               // 48 bytes, copied with rep movsd
#include "engine/C3DVector.h"

class CChunkedFileSaver;
class CDataOutputStream { public:
    void WriteULong(unsigned long value);               // 0x00993EA0
    void WriteLong(long value);                         // 0x00993EB0
    void WriteFloat(float value);                       // 0x00993EE0
    void WriteBool(bool value);                         // 0x00993E30
    void WriteMatrix3x4(const CMatrix3x4& m);           // 0x00994070
    void WriteNullTerminatedString(const CCharString& s); // 0x00995AE0
};

// CChunkedFileChunk (0x10) -> CChunkedFileSuperChunk -> CChunkedFileSuperChunk (0x2c in retail).
class CChunkedFileSuperChunk { public:      // RTTI direct base of the mesh/anim chunks (was the invented CChunkedFileSuperChunk)
    virtual ~CChunkedFileSuperChunk();                                 // slot 0 (scalar deleting dtor)
    virtual void v1();
    virtual const CCharString GetChunkInfo() const;                    // slot 2
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void WriteToFile(CDataOutputStream& out, CChunkedFileSaver& saver) const;  // slot 8, 0x00AA78C0
    protected:
    CChunkedFileSuperChunk(const char* chunkType);                     // 0x00AA8360 (Ego_r / FableWin protected IAE)
    public:
    unsigned char _base_body[0x28];                              // +0x04 .. +0x2b (chunk type, parent, child list)
};

// The chunk factory that owns CreateNewInstance(): a `new T` registered through virtual slot 10.
struct CChunkedFileChunkFactory {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual CChunkedFileSuperChunk* RegisterNewChunk(CChunkedFileSuperChunk* chunk);   // slot 10 (+0x28)
};
// ------------------------------------------------------------------------------------------------

#include "engine/CArray.h"

struct C3DVector4 { float X, Y, Z, W; };
class C3DMeshFileConvexVolumeChunk : public CChunkedFileSuperChunk { public:
    CCharString        Name;     // +0x2c
    CArray<C3DVector4> Planes;   // +0x30 .. +0x3b   sizeof == 0x3c
    C3DMeshFileConvexVolumeChunk() : CChunkedFileSuperChunk("HCVL") {}
    const CCharString GetChunkInfo() const;
};

struct C3DMeshFileConvexVolumeChunkFactory : CChunkedFileChunkFactory {
    CChunkedFileSuperChunk* CreateNewInstance();
};
CChunkedFileSuperChunk* C3DMeshFileConvexVolumeChunkFactory::CreateNewInstance()
{
    return RegisterNewChunk(new C3DMeshFileConvexVolumeChunk);
}