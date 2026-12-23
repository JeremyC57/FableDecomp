// Leaf: ??_GC3DMeshFileUniqueVerticesChunk@@UAEPAXI@Z
// C3DMeshFileUniqueVerticesChunk::`scalar deleting destructor'(unsigned int) -- free the unique-vertex array, ~CChunkedFileChunk, optional delete
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABECF0, length 54 bytes.
// Callees: free @ 0x00BFEA14 (__cdecl, result dropped), CChunkedFileChunk::~CChunkedFileChunk
// @ 0x00AA75C0 (stores vtable 0x0129E474 then tail-jumps to ~CBaseClass), operator delete
// @ 0x00BFE9BC when bit 0 of the flag is set. Vtable 0x0129EC6C C3DMeshFileUniqueVerticesChunk
// (rtti-vtables.tsv); the manifest's "CAInputProcess" label is propagated.
// Shape: this class's vtable, then the UniqueVerticesList member (engine header: CArray<unsigned
// long> at +0x10, retail 12 bytes: data pointer first) is destroyed by its inline destructor
// `if (m_pData) free(m_pData)`, the chunk base destructor, the deleting tail. The vtable (and this
// `??_G`) is emitted because the TU constructs the object (MakeOne).
extern "C" void __cdecl free(void* block);      // 0x00BFEA14

struct CArrayULong {
    unsigned long* m_pData;                     // +0x00
    long m_count;                               // +0x04
    long m_capacity;                            // +0x08
    ~CArrayULong()
    {
        if (m_pData != 0)
            free(m_pData);
    }
};

class CCharString;
class CChunkedFileChunk;
class CChunkedFileLoader;
class CChunkedFileSaver;
class CChunkedFileSuperChunk;
class CDataInputStream;
class CDataOutputStream;
class CChunkedFileChunk { public:
    // +0x04..+0x0f chunk header state
    virtual ~CChunkedFileChunk();
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AA75D0
    virtual const CCharString GetChunkInfo() const;                                            // slot 2  0x00AA75F0
    virtual int IsSuperChunk() const;                                                          // slot 3  0x00AA7620
    virtual int IsUnknownType() const;                                                         // slot 4  0x00AA7610
    virtual CChunkedFileSuperChunk *GetAsSuperChunk();                                         // slot 6  0x00AA7630
    virtual const CChunkedFileSuperChunk *GetAsSuperChunk() const;                             // slot 5  0x00AA7640
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &) = 0;    // slot 7
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const = 0;              // slot 8
    virtual CChunkedFileChunk *CreateNewInstance() const = 0;                                  // slot 9
protected:
    virtual CChunkedFileChunk *InitNewInstance(CChunkedFileChunk *) const;                     // slot 10  0x00AA7690
public:
    
    unsigned char _pad[0xc];                    // +0x04..+0x0f chunk header state
    
};

class C3DMeshFileUniqueVerticesChunk : public CChunkedFileChunk { public:
    CArrayULong UniqueVerticesList;             // +0x10
public:
    // +0x10
    virtual ~C3DMeshFileUniqueVerticesChunk() {}
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00ABEAB0
    virtual const CCharString GetChunkInfo() const;                                            // slot 2  0x00AB9FA0
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00ABCAF0
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00ABC040
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00ABC5F0
};

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new C3DMeshFileUniqueVerticesChunk;
}
}