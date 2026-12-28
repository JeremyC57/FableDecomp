// CBankFile::InternalWriteEntryList(CDataOutputStream& stream) -- write the entry list: count the written entries per data type (and the furthest data end), write the per-type counts, then one record per written entry (index, type, size, offset, state CRC, symbol, checksum, filenames, info bytes); record the information size and file size, return the entry count
// Leaf: ?InternalWriteEntryList@CBankFile@@QAEKAAVCDataOutputStream@@@Z
// Naming wave 26 (c693 queue): Ego_r.pdb + FableWin.pdb ?InternalWriteEntryList@CBankFile@@QAEKAAVCDataOutputStream@@@Z (the spelling chunk
//   693's CBankFile::WriteRecoveryFile 0x009CDF50 binds); the local layout model was named CBankFile_Retail.
// Retail 0x009CDA70, 1248 bytes, `ret 4`.
// Callees: CDataOutputStream::WriteULONG 0x00993EA0, WritePresizedString 0x00995A80, the stream's virtual slots 2 (+0x08,
//   GetPosition) and 4 (+0x10, Write(data, size)); CPackedUIntArray::operator[] 0x00A629F0; map<unsigned long, unsigned
//   long> insert_unique 0x00431363 / operator[] 0x00553E60 / _M_erase 0x0042FE07; malloc 0x00BFEA0E, free 0x00BFEA14;
//   CCharString(const char*, long) 0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0 ("(Unknown)" 0x0129A03C).
// Layout: the landed retail CBankFile model (0x009D1320 / 0x009CCCD0): Symbols +0x08, Checksums +0x14, RuntimeData +0x20,
//   UpdateData +0x2c, PackedDataOffset +0x38, PackedDataSize +0x48, PackedDataType +0x58; FileInformationSize +0xa4 and
//   FileSize +0xa8 (Ego_r.pdb +0xb4 / +0xb8 less the four 4-byte-short CArrays); CBankFileEntryUpdateData as 0x009D1320.
// NF61 (round 7, q10552): the local map<unsigned long, unsigned long> model (CULongMap / SULongNode / SInsertResult and its same-TU
//   operator[] stand-in) is replaced by the stlport/fable_map.h map (typedef kept as CULongMap): insert binds NF58's _Rb_tree
//   insert_unique 0x00431363, operator[] the 4-argument map spelling (NF61 0x00553E60), the destructor expands one level of _M_erase and calls the tree's 0x0042FE07
//   for the rest. The other local models (CBankFile, CCharString, CDataOutputStream, CPackedUIntArray,
//   CBankFileEntryUpdateData) are unchanged; their move onto engine/CBankFile.h is separate work.
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E
extern "C" void __cdecl free(void* p);                // 0x00BFEA14
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
extern "C" void* __cdecl memset(void* dest, int value, unsigned int bytes);
#pragma intrinsic(memcpy, memset)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_SIZE_OWNER_PASS26    // _M_erase and clear copies as 0x0042FE07 / 0x00430046
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_DTOR_SIZE_OWNER    // ~_Rb_tree copy as 0x004301F3
// The copies of the map<unsigned long, unsigned long> chain get the size code of their homes (0x00431363, 0x004313E9, 0x00431471, 0x004292C0, 0x004294E2) and operator[] the text of 0x00553E60:
// Inline-budget: FABLE_RETAIL_STLP_TREE_ULONG_ULONG_INSERT_SIZE_OWNER + FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27 (shared headers: allocate and _Construct forced inline) -- without them the _M_create_node copy differs from its home 0x00431471
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_INSERT_SIZE_OWNER
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "stlport/fable_map.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);  // 0x0099EBF0
    CCharString(const CCharString& other);             // 0x0099EC30
    ~CCharString();                                    // 0x0099EAE0
};
class CDataOutputStream { public:
    virtual void v00();
    virtual void v01();
    virtual unsigned long GetPosition();               // slot 2 (+0x08)
    virtual void v03();
    virtual void Write(const void* data, long size);   // slot 4 (+0x10)
    void WritePresizedString(const CCharString& s);    // 0x00995A80
public:
    void WriteULONG(unsigned long);   // 0x00993EA0
};
struct CByteVector {                                   // CArray<char> (STLport vector, 12 bytes)
    char* _M_start;
    char* _M_finish;
    char* _M_end_of_storage;
    FABLE_FORCEINLINE CByteVector(unsigned long n, char value) : _M_start(0), _M_finish(0), _M_end_of_storage(0)
    {
        _M_start = n != 0 ? (char*)malloc(n) : 0;
        _M_end_of_storage = _M_start + n;
        char* first = _M_start;
        memset(first, value, n);
        _M_finish = first + n;
    }
    ~CByteVector() { if (_M_start) free(_M_start); }
    long GetCount() const { return _M_finish - _M_start; }
    char* GetData() { return _M_finish - _M_start != 0 ? _M_start : (char*)this; }
};
class CBankFileEntryUpdateData { public:
    unsigned long StateBlockCRC;                       // +0x00
    unsigned long InfoSize;                            // +0x04
    char*         InfoBuffer;                          // +0x08
    CCharString*  Filenames_Start;                     // +0x0c CSmallVector<CCharString,8>
    signed char   Filenames_Size;                      // +0x10
    unsigned char _pad11[3];
    bool          RequiresUpdate;                      // +0x14
    bool          Exists;                              // +0x15
    void ReadInfo(unsigned long start, void* data, unsigned long size) const
    {
        __int64 end = (__int64)(start + size);
        if (end >= 0 && end <= 0x7fffffff)
            memcpy(data, InfoBuffer + start, size);
    }
};
struct CRuntimeData {
    unsigned long DataOffset;
    unsigned long DataSize;
    unsigned char DataType;
    bool          Valid;
    unsigned char _pad[2];
};
struct CPackedUIntArray {
    unsigned long  m_bitsPerValue;
    unsigned long* m_pData;
    unsigned long  m_count;
    unsigned long  m_capacity;
    unsigned long operator[](unsigned long index) const;   // 0x00A629F0
    bool IsPacked() const { return m_pData != 0; }
};
template <class T> class CArray { public:
    T* m_pFirst;
    T* m_pLast;
    T* m_pEnd;
    T* begin() const { return m_pFirst; }
    T* end() const { return m_pLast; }
    unsigned long size() const { return end() - begin(); }
    bool empty() const { return m_pFirst == m_pLast; }
    T& operator[](unsigned long index) const { return *(begin() + index); }
};
typedef std::map<unsigned long, unsigned long> CULongMap;   // STLport 4.6 map<unsigned long, unsigned long> (stlport/fable_map.h)
template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
class CBankFile { public:          // the landed retail CBankFile model (local: engine/CBankFile.h migration pending)
    unsigned long             Size;                 // +0x04
    CArray<CCharString>       Symbols;              // +0x08
    CArray<unsigned long>     Checksums;            // +0x14
    CArray<CRuntimeData>      RuntimeData;          // +0x20
    CArray<CBankFileEntryUpdateData*> UpdateData;   // +0x2c
    CPackedUIntArray          PackedDataOffset;     // +0x38
    CPackedUIntArray          PackedDataSize;       // +0x48
    CPackedUIntArray          PackedDataType;       // +0x58
    CPackedUIntArray          PackedValid;          // +0x68
    unsigned char             _pad78[0xa4 - 0x78];
    unsigned long             FileInformationSize;  // +0xa4
    unsigned long             FileSize;             // +0xa8
    virtual void s00();
    unsigned long GetEntryDataOffset(unsigned long index) const
    {
        if (PackedDataOffset.IsPacked())
            return PackedDataOffset[index - 1];
        return RuntimeData[index].DataOffset;
    }
    unsigned long GetEntryDataSize(unsigned long index) const
    {
        if (PackedDataSize.IsPacked())
            return PackedDataSize[index - 1];
        return RuntimeData[index].DataSize;
    }
    unsigned long GetEntryDataType(unsigned long index) const
    {
        if (PackedDataType.IsPacked())
            return PackedDataType[index - 1];
        return RuntimeData[index].DataType;
    }
    CCharString GetEntrySymbol(unsigned long index) const
    {
        if (Symbols.empty())
            return CCharString("(Unknown)", -1);
        return Symbols[index];
    }
    unsigned long InternalWriteEntryList(CDataOutputStream& stream);
};

unsigned long CBankFile::InternalWriteEntryList(CDataOutputStream& stream)
{
    unsigned long dataEnd = stream.GetPosition();
    unsigned long count = 0;
    unsigned long maxIndex = 0;
    CULongMap typeCounts;
    for (unsigned long i = 0; i < UpdateData.size(); ++i) {
        if (RuntimeData[i].Valid && RuntimeData[i].DataOffset != 0 && !UpdateData[i]->RequiresUpdate) {
            ++count;
            unsigned long type = GetEntryDataType(i);
            typeCounts.insert(CULongMap::value_type(type, 0));
            ++typeCounts[type];
            unsigned long end = GetEntryDataOffset(i) + GetEntryDataSize(i);
            dataEnd = Max(dataEnd, end);
            if (maxIndex < i)
                maxIndex = i;
        }
    }
    stream.WriteULONG(typeCounts.size());
    for (CULongMap::iterator it = typeCounts.begin(); it != typeCounts.end(); ++it) {
        stream.WriteULONG((*it).first);
        stream.WriteULONG((*it).second);
    }
    for (unsigned long i = 0; i < UpdateData.size(); ++i) {
        if (RuntimeData[i].Valid && RuntimeData[i].DataOffset != 0) {
            CBankFileEntryUpdateData* update = UpdateData[i];
            if (!update->RequiresUpdate) {
                stream.WriteULONG(42);
                stream.WriteULONG(i);
                stream.WriteULONG(GetEntryDataType(i));
                stream.WriteULONG(GetEntryDataSize(i));
                stream.WriteULONG(GetEntryDataOffset(i));
                stream.WriteULONG(update->StateBlockCRC);
                stream.WritePresizedString(GetEntrySymbol(i));
                stream.WriteULONG(Checksums[i]);
                stream.WriteULONG(update->Filenames_Size);
                for (unsigned long j = 0; j < (unsigned long)update->Filenames_Size; ++j)
                    stream.WritePresizedString(update->Filenames_Start[j]);
                unsigned long infoSize = update->InfoSize;
                CByteVector info(infoSize, 0);
                update->ReadInfo(0, info.GetData(), infoSize);
                stream.WriteULONG(infoSize);
                stream.Write(info.GetData(), infoSize);
            }
        }
    }
    FileInformationSize = stream.GetPosition() - dataEnd;
    FileSize = Max(FileSize, stream.GetPosition());
    return count;
}