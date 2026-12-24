// C3DAnimFileMovementVectorChunk::C3DAnimFileMovementVectorChunk() -- base CChunkedFileSuperChunk("MVEC") then this class's vtable
// Leaf: ??0C3DAnimFileMovementVectorChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAE2A0, oracle length 23 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x129e7a4 ; mov esi,ecx ; call CChunkedFileSuperChunk::CChunkedFileSuperChunk ; mov dword ptr [esi],offset C3DAnimFileMovementVectorChunk::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor that passes the constant 19523492 (0x129e7a4) to the base constructor @ 0x00AA8360
// (an identifier/type code of this class in the base's scheme) and installs this class's vtable
// (0x0129E83C, named through rtti-vtables.tsv). One of 11 bodies of this shape.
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

class C3DAnimFileMovementVectorChunk : public CChunkedFileSuperChunk { public:
    virtual ~C3DAnimFileMovementVectorChunk();                                                 // slot 0  0x00AAEEB0
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AAEE90
    virtual const CCharString GetChunkInfo() const;                                            // slot 2  0x00AAE0F0
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AAE2C0
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AAE130
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AAE400
public:
    
    C3DAnimFileMovementVectorChunk();
};

C3DAnimFileMovementVectorChunk::C3DAnimFileMovementVectorChunk()
    : CChunkedFileSuperChunk("MVEC")
{
}