// GFSerialiseMultiMapBinaryIn(CMemoryDataInputStream& stream, multimap<CCharString, long>& out) -- clear the multimap, read the count, then read each string key and long value and insert the pair
// Leaf: ??$GFSerialiseMultiMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00463732, length 233 bytes (__fastcall stream, out).
// Identity: the catalog label GFSerialiseMapBinaryIn<pair<long,long>, CCharString> is propagated; this is the MULTIMAP reader.
// Callees: multimap::clear 0x0043027A, multimap::insert 0x004636CF (returns a 4-byte iterator with user ctors).
// Shape (family recipe): `#pragma optimize("y", off)` + `("s", on)` gives retail's frame-pointer size TU; the key and value traits are
//   empty objects declared at function scope; an out-of-line traits call gets a same-TU noinline stand-in under auto_inline(off)
//   (it only reads the stream and writes through `out`) so VC7.1 homes the empty traits object in a live slot as retail does.
// Model: CMemoryDataInputStream from engine/CMemoryDataInputStream.h with a methods-only reader adapter (the inline Read:
//   64-bit range check, memcpy from the chunk, else ReadWithSrcChunkOverflow 0x00993CA0).
// Shape: the string traits calls the stream's slot 6 ReadNullTerminatedString (0x00995D30) DIRECTLY through a vtable view
//   (an inline wrapper re-addresses the string temporary with an extra `lea`); CCharString ctor 0x0099E4B0, dtor 0x0099EAE0,
//   operator= 0x0099EFB0; the long traits 0x0040FE60 is out of line (stand-in).
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#include "engine/CMemoryDataInputStream.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

class CCharStringData;
class CCharString { public:
    CCharStringData* PStringData;
    CCharString();                                          // 0x0099E4B0
    CCharString(const CCharString& other);                  // 0x0099EC30
    ~CCharString();                                         // 0x0099EAE0
    const CCharString& operator=(const CCharString& other);       // 0x0099EFB0
};

// Virtual-slot view of the stream's vptr (the shared header flattens it to a data word): slot 6 is
// CMemoryDataInputStream::ReadNullTerminatedString (0x00995D30), returning the string by hidden pointer.
struct CDataInputStreamVirtuals {
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2();
    virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual CCharString ReadNullTerminatedString();
};

class CDataInputStream { friend struct CMemoryDataInputStreamReader;
    void ReadWithSrcChunkOverflow(unsigned char* buffer, long size);   // 0x00993CA0 (private: Ego_r ?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z)
};
struct CMemoryDataInputStreamReader : CMemoryDataInputStream {
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 newPosition) { return newPosition >= 0 && newPosition <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* buffer, long size)
    {
        __int64 newPosition = (__int64)(unsigned long)(position + size);
        if (!IsValidPosition(newPosition))
            return;
        if (chunkLength >= size) {
            memcpy(buffer, (const void*)chunkBase, size);
            chunkBase += size;
            chunkLength -= size;
            position += size;
        }
        else
            ((CDataInputStream*)this)->ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
};
namespace std {
template <class _Tp> class allocator;
template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair() : first(T1()), second(T2()) { }
    pair(const T1& a, const T2& b) : first(a), second(b) { }
};
template <class T> struct less { };
struct _Rb_tree_iterator {
    void* _M_node;
    _Rb_tree_iterator() { }
    _Rb_tree_iterator(const _Rb_tree_iterator& other) : _M_node(other._M_node) { }
};
template <class K, class V, class C, class _Alloc = allocator<pair<const K, V> > > class multimap {
public:
    typedef pair<const K, V> value_type;
    void*         _M_header;
    unsigned long _M_node_count;
    C             _M_key_compare;
    void clear();                                           // 0x0043027A
    _Rb_tree_iterator insert(const value_type& value);   // 0x004636CF
};
}
template <class T> struct CPersistTraits {
    T DefaultVal;
    CPersistTraits() : DefaultVal() { }
    void TransferBinaryIn(CMemoryDataInputStreamReader& stream, T* out) const;
};
template <> FABLE_FORCEINLINE void CPersistTraits<CCharString>::TransferBinaryIn(CMemoryDataInputStreamReader& stream, CCharString* out) const
{
    *out = reinterpret_cast<CDataInputStreamVirtuals&>(stream).ReadNullTerminatedString();
}
template <> struct CPersistTraits<long> {
    CPersistTraits() { }
    void TransferBinaryIn(CMemoryDataInputStream& stream, long& out);   // 0x0040FE60
};
// The body of the home 0x0040FE60 (speed mode), kept visible and out of line: the empty traits object and the out slot do not escape.
#pragma optimize("ty", on)
inline __declspec(noinline) void CPersistTraits<long>::TransferBinaryIn(CMemoryDataInputStream& stream, long& out)
{
    long tval;
    static_cast<CMemoryDataInputStreamReader&>(stream).Read(&tval, sizeof(long));
    out = tval;
}
#pragma optimize("", on)
#pragma optimize("y", off)
#pragma optimize("s", on)
FABLE_FORCEINLINE void ReadCount(CMemoryDataInputStreamReader& stream, long* out)
{
    long value;
    stream.Read(&value, sizeof(value));
    *out = value;
}
template <class V, class K, class C>
void __fastcall GFSerialiseMultiMapBinaryIn(CMemoryDataInputStream& input, std::multimap<K, V, C>& out)
{
    CMemoryDataInputStreamReader& stream = static_cast<CMemoryDataInputStreamReader&>(input);
    CPersistTraits<K> keyTraits;
    CPersistTraits<V> valueTraits;
    out.clear();
    long count;
    ReadCount(stream, &count);
    for (; count > 0; --count) {
        std::pair<K, V> value;
        keyTraits.TransferBinaryIn(stream, &value.first);
        valueTraits.TransferBinaryIn(stream, value.second);
        out.insert(typename std::multimap<K, V, C>::value_type(value.first, value.second));
    }
}
template void __fastcall GFSerialiseMultiMapBinaryIn<long, CCharString, std::less<CCharString> >(
    CMemoryDataInputStream& stream, std::multimap<CCharString, long, std::less<CCharString> >& out);