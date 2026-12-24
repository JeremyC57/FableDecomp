// C3DAnimFileHelpersChunk::C3DAnimFileHelpersChunk() -- base CChunkedFileSuperChunk("HLPR") then this class's vtable
// Leaf: ??0C3DAnimFileHelpersChunk@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AAE090, oracle length 23 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x129dfcc ; mov esi,ecx ; call CChunkedFileSuperChunk::CChunkedFileSuperChunk ; mov dword ptr [esi],offset C3DAnimFileHelpersChunk::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor that passes the constant 19521484 (0x129dfcc) to the base constructor @ 0x00AA8360
// (an identifier/type code of this class in the base's scheme) and installs this class's vtable
// (0x0129E7C0, named through rtti-vtables.tsv). One of 11 bodies of this shape.
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#include "engine/CChunkedFileChunk.h"
#include "engine/CChunkedFileSuperChunk.h"
class CCharString;
class CChunkedFileChunk;

class C3DAnimFileHelpersChunk : public CChunkedFileSuperChunk { public:
    virtual ~C3DAnimFileHelpersChunk();                                                        // slot 0  0x00AAEE70
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AAEA90
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AAE0B0
public:
    
    C3DAnimFileHelpersChunk();
};

C3DAnimFileHelpersChunk::C3DAnimFileHelpersChunk()
    : CChunkedFileSuperChunk("HLPR")
{
}