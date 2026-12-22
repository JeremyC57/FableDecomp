// CPairVectorWithFlag::CPairVectorWithFlag(const CPairVectorWithFlag&) -- copy constructor: copies the 8-byte-element vector and the flag byte at +0xD
// Leaf: ??0CPairVectorWithFlag@@QAE@ABU0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CD2B0, 27 bytes. Callees: the vector copy constructor 0x004CC290
// (Vector_CopyFrom: allocates (n*8) bytes and copies the pairs). Unreferenced in the image (recovered from
// a mis-cut catalog row); the default constructor is 0x004CD2A0.
// Shape: `push edi(other) ; mov esi,ecx ; call vector(const vector&)` then the byte copy and `mov eax,esi`;
// the +0xC byte is not copied, so the copy constructor is user-written.
// B_STRONG_20 (2026-12-22): the vector is the shared std::vector of CThing::Components' element; 0x004CC290 is called under the home row's own name. The row's class name is still descriptive.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
class CTCBase;
typedef std::vector<std::pair<ETCInterfaceType, CTCBase*> > CPairVector;   // CThing::Components in both PDBs; copy constructor 0x004CC290
struct CPairVectorWithFlag {
    CPairVector   m_vector;           // +0x00
    unsigned char m_unused0C;         // +0x0C (left uninitialised by both constructors)
    bool          m_flag;             // +0x0D
    CPairVectorWithFlag(const CPairVectorWithFlag& other);
};

CPairVectorWithFlag::CPairVectorWithFlag(const CPairVectorWithFlag& other)
    : m_vector(other.m_vector), m_flag(other.m_flag)
{
}
