// C3DMeshFileDummyObjectChunk::CreateNewInstance() const: hands `new C3DMeshFileDummyObjectChunk` (constructor 0x00AA9E10, 0x84 bytes) to InitNewInstance (slot 10)
// Leaf: ?CreateNewInstance@C3DMeshFileDummyObjectChunk@@UBEPAVCChunkedFileChunk@@XZ
// Name: Ego_r.pdb and FableWin.pdb; slot 9 of the class table 0x0129E5F4.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAA0C0, 64 bytes.
// Layout: retail's CChunkedFileSuperChunk base has 0x2c bytes, 8 fewer than in Ego_r.pdb. The class stands here with the PDB's member names, as in 0x00AA9E10.
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#include "engine/CChunkedFileChunk.h"
#include "engine/CChunkedFileSuperChunk.h"
class CCharString;
class CChunkedFileChunk;
class CChunkedFileLoader;
class CChunkedFileSaver;
class CDataInputStream;
class CDataOutputStream;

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

// The chunk factory that owns CreateNewInstance(): a `new T` registered through virtual slot 10.
struct CChunkedFileChunkFactory {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
    virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
    virtual CChunkedFileSuperChunk* RegisterNewChunk(CChunkedFileSuperChunk* chunk);   // slot 10 (+0x28)
};
// ------------------------------------------------------------------------------------------------

class C3DMeshFileHelperPointChunk : public CChunkedFileSuperChunk {
public:
    // slot 0: the implicit destructor, 0x00AAB150
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AAB130
    virtual const CCharString GetChunkInfo() const;                                            // slot 2  0x00AA96B0
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AA9BA0
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AA98B0
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AA9DA0
private: public:
    C3DVector   Position;      // +0x2c (PDB +0x34)
    long        SubMeshIndex;  // +0x38 (PDB +0x40)
    long        BoneIndex;     // +0x3c (PDB +0x44)
    CCharString Name;          // +0x40 (PDB +0x48)   sizeof == 0x44
    C3DMeshFileHelperPointChunk();
protected:
    // used by the derived dummy-object chunk, which passes its own chunk type
    C3DMeshFileHelperPointChunk(const char* chunkType)
        : CChunkedFileSuperChunk(chunkType), SubMeshIndex(-1), BoneIndex(-1) {}
};

class C3DMeshFileDummyObjectChunk : public C3DMeshFileHelperPointChunk {
public:
    // slot 0: the implicit destructor, 0x00AAB1A0
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AAB180
    virtual const CCharString GetChunkInfo() const;                                            // slot 2  0x00AA9910
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AA9E60
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AA9A70
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AAA0C0
private: public:
    C3DVector   Direction;       // +0x44 (PDB +0x4c)
    CMatrix3x4  Transform;       // +0x50 (PDB +0x58)  left uninitialised by the constructor
    bool        UseLocalOrigin;  // +0x80 (PDB +0x88)  sizeof == 0x84
    C3DMeshFileDummyObjectChunk();
    
};

CChunkedFileChunk* C3DMeshFileDummyObjectChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFileDummyObjectChunk);
}
