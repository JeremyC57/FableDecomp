// CBankFile::InternalWriteEntryList(CDataOutputStream& stream) -- write the entry list: count the written entries per data type (and the furthest data end), write the per-type counts, then one record per written entry (index, type, size, offset, state CRC, symbol, checksum, filenames, info bytes); record the information size and file size, return the entry count
// Leaf: ?InternalWriteEntryList@CBankFile@@QAEKAAVCDataOutputStream@@@Z
// Naming wave 26 (c693 queue): Ego_r.pdb + FableWin.pdb ?InternalWriteEntryList@CBankFile@@QAEKAAVCDataOutputStream@@@Z (the spelling chunk
//   693's CBankFile::WriteRecoveryFile 0x009CDF50 binds); the local layout model was named CBankFile_Retail.
// Retail 0x009CDA70, 1248 bytes, `ret 4`.
// Callees: CDataOutputStream::WriteULONG 0x00993EA0, WritePresizedString 0x00995A80, the stream's virtual slots 2 (+0x08,
//   GetPosition) and 4 (+0x10, Write(data, size)); CPackedUIntArray::operator[] 0x00A629F0; map<unsigned long, unsigned
//   long> insert_unique 0x00431363 / operator[] 0x00553E60 / _M_erase 0x0042FE07; malloc 0x00BFEA0E, free 0x00BFEA14;
//   CCharString(const char*, long) 0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0 ("(Unknown)" 0x0129A03C).
// Layout: the shared engine/CBankFile.h, engine/CBankFileEntryUpdateData.h, engine/CPackedUIntArray.h, engine/CArray.h, engine/CDataOutputStream.h.
// The info buffer is a CArray<char>: its fill is STLport's memset overload for char (FABLE_RETAIL_STLP_FILL_CHAR), as at 0x009CDDEF.
#define FABLE_RETAIL_STLP_FILL_CHAR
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
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_TREE_ULONG_ULONG_INSERT_SIZE_OWNER
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYDATA_INLINE
#define FABLE_RETAIL_CBANKFILE_WRITEFILEINFORMATION
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_READINFO
#define FABLE_RETAIL_CDISKFILEWIN32
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CDataOutputStream.h"
#include "engine/CArray.h"
#include "engine/CPackedUIntArray.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CBankFile.h"
typedef std::map<unsigned long, unsigned long> CULongMap;   // STLport 4.6 map<unsigned long, unsigned long> (stlport/fable_map.h)
template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }

// 0x009CBE90; retail expands it here.
inline void CBankFileEntryUpdateData::ReadInfo(unsigned long offset, void* buffer, unsigned long size) const
{
    __int64 end = (__int64)(offset + size);
    if (end >= 0 && end <= 0x7fffffff)
        memcpy(buffer, InfoBuffer + offset, size);
}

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
                stream.WriteULONG(update->Filenames.Size);
                for (unsigned long j = 0; j < (unsigned long)update->Filenames.Size; ++j)
                    stream.WritePresizedString(update->Filenames.Start[j]);
                unsigned long infoSize = update->InfoSize;
                CArray<char> info(infoSize, 0);
                update->ReadInfo(0, info.GetAsCArray(), infoSize);
                stream.WriteULONG(infoSize);
                stream.Write(info.GetAsCArray(), infoSize);
            }
        }
    }
    FileInformationSize = stream.GetPosition() - dataEnd;
    FileSize = Max(FileSize, stream.GetPosition());
    return count;
}