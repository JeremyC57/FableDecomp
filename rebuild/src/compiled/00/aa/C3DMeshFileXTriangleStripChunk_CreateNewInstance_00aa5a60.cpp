// C3DMeshFileXTriangleStripChunk::CreateNewInstance() const -- Construct a new chunk and pass it through the original initialization hook.
// Leaf: ?CreateNewInstance@C3DMeshFileXTriangleStripChunk@@UBEPAVCChunkedFileChunk@@XZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Identity: own vtable129e380 slot9 and exact PDB const virtual method. Literal XTST, protected base constructor00aa7590 and virtual InitNewInstance slot10.
// Layout: shared flattened headers aliased; real CBaseClassNonCopyable/Chunk/SuperChunk bases and original named arrays restored. Base16 or44, final28 or56. UnusedSlot names represent untouched virtual slots, not recovered names.
#define CChunkedFileSuperChunk CChunkedFileSuperChunk_HeaderLayout
#include "engine/CChunkedFileSuperChunk.h"
#undef CChunkedFileSuperChunk
#define CChunkedFileChunk CChunkedFileChunk_HeaderLayout
#include "engine/CChunkedFileChunk.h"
#undef CChunkedFileChunk
#define C3DMeshFileXTriangleStripChunk C3DMeshFileXTriangleStripChunk_HeaderLayout
#include "engine/C3DMeshFileXTriangleStripChunk.h"
#undef C3DMeshFileXTriangleStripChunk
#include <new>
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CCharString;
class CChunkedFileChunk;
class CChunkedFileLoader;
class CChunkedFileSaver;
class CChunkedFileSuperChunk;
class CDataInputStream;
class CDataOutputStream;
class CBaseClassNonCopyable:public CBaseClass{
protected:
    virtual ~CBaseClassNonCopyable();                                                             // slot 0  0x0099A470
private:};
class CChunkedFileSuperChunk;class CChunkedFileChunk:public CBaseClassNonCopyable{public:char ChunkType[5];CChunkedFileSuperChunk* Parent;
public:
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
    virtual CChunkedFileChunk *InitNewInstance(CChunkedFileChunk * p) const {return p;}  // slot 10  0x00AA7690
protected:CChunkedFileChunk(const char*);
};
class CCPPointerInfo;template<class T>class CCountedPointer{public:T* Data;CCPPointerInfo* Info;};
#include "engine/CArray.h"
class CChunkedFileSuperChunk:public CChunkedFileChunk{
public:
    virtual ~CChunkedFileSuperChunk();                                                         // slot 0  0x00AA9600
    virtual int IsSuperChunk() const;                                                          // slot 3  0x00AA76A0
    virtual const CChunkedFileSuperChunk *GetAsSuperChunk() const;                             // slot 5  0x00AA76C0
    virtual CChunkedFileSuperChunk *GetAsSuperChunk();                                         // slot 6  0x00AA76B0
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AA8830
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AA78C0
    virtual CChunkedFileChunk *CreateNewInstance() const = 0;                                  // slot 9
protected:
    virtual CChunkedFileChunk *InitNewInstance(CChunkedFileChunk *) const;                     // slot 10  0x00AA8460
private:public:CArray<CCountedPointer<CChunkedFileChunk> > SubChunks,RegisteredSubChunkTypes;unsigned long CurrentChunkIndex;protected:CChunkedFileSuperChunk(const char*);};
class C3DTriangle2;
class C3DMeshFileXTriangleStripChunk:public CChunkedFileChunk{public:CArray<unsigned short> StripVertices;C3DMeshFileXTriangleStripChunk():CChunkedFileChunk("XTST"){}
public:
    // slot 0: the implicit destructor, 0x00AA72A0
    virtual const CCharString GetChunkDescription() const;                                     // slot 1  0x00AA7280
    virtual void ReadFromFile(CDataInputStream &, unsigned long, CChunkedFileLoader &);        // slot 7  0x00AA6960
    virtual void WriteToFile(CDataOutputStream &, CChunkedFileSaver &) const;                  // slot 8  0x00AA5930
    virtual CChunkedFileChunk *CreateNewInstance() const;                                      // slot 9  0x00AA5A60
public:};
namespace {
// Fidelity: scaffolding, not retail. The compiler sees the destructor's body here before it writes the deleting destructor (slot 0) out, and
// then expands it there, as retail does. Internal to this TU, never called.
void DestroyOne(C3DMeshFileXTriangleStripChunk* p) { p->C3DMeshFileXTriangleStripChunk::~C3DMeshFileXTriangleStripChunk(); }
}
CChunkedFileChunk* C3DMeshFileXTriangleStripChunk::CreateNewInstance()const{return InitNewInstance(new C3DMeshFileXTriangleStripChunk);}