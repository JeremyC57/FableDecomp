// C3DMeshFileEngineMaterialChunk::C3DMeshFileEngineMaterialChunk() -- base chunk "EMTL", MaterialIndex 0, default Name, every map index/flag zero, four false flags
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Leaf: ??0C3DMeshFileEngineMaterialChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC56F0, length 80 bytes.
// Callees: 0x00AA8360 CChunkedFileSuperChunk ctor, 0x0099E4B0 CCharString::CCharString()
// Name fix (PLAN3 N4_FIX1, S2_E2X follow-on): vftable slot 2 is the self of 0x00AC51D0, which S2_E2X respelt to the two-PDB
//   ?GetChunkInfo@C3DMeshFileEngineMaterialChunk@@UBE?BVCCharString@@XZ (const CCharString); this model's slot-2 base and override
//   take the same return type, so the vftable no longer names the removed ?AV spelling.
//
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// CChunkedFileSuperChunk base is 0x34 bytes; in retail TLC it is 0x2c (every derived member sits 8 bytes
// lower, and the vtable slots are the same).  The bytes decide, so this file models the retail layout
// with the PDB member names and says so here instead of including the disagreeing header.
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
    virtual const CCharString GetChunkInfo() const;              // slot 2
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

class CIVCountedPointeeBase;
class C3DMeshFileEngineMaterialChunk : public CChunkedFileSuperChunk { public:
    long                   MaterialIndex;            // +0x2c (PDB +0x34)
    CCharString            Name;                     // +0x30 (PDB +0x38)
    CIVCountedPointeeBase* MapFilenames;             // +0x34 CIVCountedPointer<CMapFilenames>
    unsigned long          DiffuseMapBankIndex;      // +0x38
    unsigned long          BumpMapBankIndex;         // +0x3c
    unsigned long          ReflectionMapBankIndex;   // +0x40
    unsigned long          IlluminationMapBankIndex; // +0x44
    unsigned long          MapFlags;                 // +0x48
    unsigned long          SelfIllumination;         // +0x4c
    bool                   TwoSided;                 // +0x50
    bool                   Transparent;              // +0x51
    bool                   BooleanAlpha;             // +0x52
    bool                   DegenerateTriangles;      // +0x53   sizeof == 0x54
    C3DMeshFileEngineMaterialChunk();
    CCharString GetName() const { return Name; }
    virtual const CCharString GetChunkInfo() const;
};

C3DMeshFileEngineMaterialChunk::C3DMeshFileEngineMaterialChunk()
    : CChunkedFileSuperChunk("EMTL"), MaterialIndex(0), MapFilenames(0), DiffuseMapBankIndex(0), BumpMapBankIndex(0),
      ReflectionMapBankIndex(0), IlluminationMapBankIndex(0), MapFlags(0), SelfIllumination(0),
      TwoSided(false), Transparent(false), BooleanAlpha(false), DegenerateTriangles(false)
{
}