// C3DMeshFileMaterialExtChunk::C3DMeshFileMaterialExtChunk() -- base CChunkedFileChunk("MTLE") then this class's vtable
// Leaf: ??0C3DMeshFileMaterialExtChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC02B0, oracle length 23 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x129edcc ; mov esi,ecx ; call CChunkedFileChunk::CChunkedFileChunk ; mov dword ptr [esi],offset C3DMeshFileMaterialExtChunk::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor that passes the constant 19525068 (0x129edcc) to the base constructor @ 0x00AA7590
// (an identifier/type code of this class in the base's scheme) and installs this class's vtable
// (0x0129EE90, named through rtti-vtables.tsv). One of 11 bodies of this shape.
class CCharString;
class CChunkedFileChunk;
class CChunkedFileLoader;
class CChunkedFileSaver;
class CChunkedFileSuperChunk;
class CDataInputStream;
class CDataOutputStream;
class CChunkedFileChunk { public:
    virtual ~CChunkedFileChunk();                                                                 // slot 0  0x00AA8D50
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
protected:
    CChunkedFileChunk(const char* type);           // 0x00AA7590 (Ego_r / FableWin protected ??0CChunkedFileChunk@@IAE@PBD@Z)
};

class C3DMeshFileMaterialExtChunk : public CChunkedFileChunk { public:
    // slot 0: the implicit destructor, 0x00AC1940
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AC1920
    virtual const CCharString GetChunkInfo() const;                                            // slot 2  0x00ABFD70
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AC02D0
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00ABFDE0
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AC03B0
public:
    
    C3DMeshFileMaterialExtChunk();
};

C3DMeshFileMaterialExtChunk::C3DMeshFileMaterialExtChunk()
    : CChunkedFileChunk("MTLE")
{
}