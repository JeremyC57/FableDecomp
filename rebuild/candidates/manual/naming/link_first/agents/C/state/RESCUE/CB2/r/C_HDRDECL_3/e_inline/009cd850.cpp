// CBankFile::CloseEntries() -- release everything an open bank holds: delete every update-data entry and free the update/runtime/symbol arrays, drop the bank file counted pointer, empty the symbol, old-symbol and filename trees and the CRC vector map, free the four packed arrays and zero the size
// Leaf: ?CloseEntries@CBankFile@@AAEXXZ
// Naming (NF538, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ?CloseEntries@CBankFile@@AAEXXZ (private), the spelling the landed ~CBankFile 0x009CE180 binds here (and
//   0x009D1090 OpenFileReadOnly declares it at this address); engine/CBankFile.h declares no CloseEntries, so the row-local model is respelled
//   (NF533-1). Was the made-up ?InternalClose@CBankFile@@QAEXXZ; the body is unchanged.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CD850, length 538 bytes (+ int3 padding), plain `ret`.
// Label correction: catalogued as "CDefStringTable::Destructor" (propagated); the body works on the retail CBankFile
//   layout (+0x2c UpdateData .. +0xc4 FilenameIndices), it is called first by CBankFile::~CBankFile (0x009CE180) and
//   CBankFile::Close (0x009CE360, PDB ?Close@CBankFile@@UAEXXZ) is a bare `jmp` to it. Name: the PDB one (NF538).
// Callees: operator delete[] @ 0x00BFEB1C, CSmallVector<CCharString,8>::Clear @ 0x009D2110 (the entry's
//          filenames), operator delete @ 0x00BFE9BC, memmove @ 0x00BFEAE6, free @ 0x00BFEA14,
//          CArray<CCharString> storage release @ 0x009D3FB0 (the out-of-line ~CArray body), STLport tree _M_erase
//          @ 0x00579435, CPackedUIntArray storage release @ 0x00A629D0 (the out-of-line ~CPackedUIntArray body).
// Layout: the retail CBankFile of the landed CBankFile::CBankFile 0x009CD480 / ClearEntries 0x009CCC00 (12-byte
//   CArrays and trees; engine/CBankFile.h carries the PDB's 16-byte containers).
// Shape: each CArray release is the landed ~CArray<CCharString> 0x009D3FB0 DeallocateMemory (capacity test, clear(),
//   then swap with an empty array, whose storage is freed); pointer elements copy through STLport's
//   __copy_trivial (memmove), 12-byte elements through the counted copy loop; the tree clears and the CRC vector-map
//   clear are the landed ClearEntries forms; the counted pointer's ReleaseData re-reads its info member after the decrement.
#include "fable_compiler.h"
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_CLEARINFO
#include "engine/CArray.h"
#include "engine/CBankFileEntryUpdateData.h"
template<class T> FABLE_FORCEINLINE void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        CArray<T> empty;
        this->swap(empty);
    }
}
template <> void CArray<CCharString>::DeallocateMemory();    // 0x009D3FB0 (out of line: the strings are destroyed)
struct CRuntimeData { unsigned long Offset, Size, Type; };  // 12 bytes
struct SKeyPair { unsigned long Key; unsigned long Value; };

struct CPackedUIntArray {
    unsigned long* PackedInts; unsigned long Size; unsigned char Bits; unsigned long Bias;
    void Clear();                                 // 0x00A629D0; NF299: PDB name, was DeallocateMemory
};

class CDiskFileWin32;

struct CSymbolTree {
    struct Node { unsigned char Color; Node* Parent; Node* Left; Node* Right; };
    Node* Head; unsigned long Count; unsigned char Comparator;
    void Erase(Node* node);                                  // 0x00579435
    void Clear()
    {
        if (Count) {
            Erase(Head->Parent);
            Head->Left = Head; Head->Parent = 0; Head->Right = Head; Count = 0;
        }
    }
};
struct CCRCMap {
    SKeyPair* Start; SKeyPair* Finish; SKeyPair* End;
    unsigned char Comparator; bool Dirty;
    void Clear()
    {
        SKeyPair* to = Start;
        SKeyPair* from = Finish;
        for (long n = Finish - from; n > 0; --n, ++from, ++to)
            *to = *from;
        Finish = to;
    }
};

class CBankFile {
public:
    virtual ~CBankFile();
    unsigned long                       Size;                // +0x04
    CArray<CCharString>                 Symbols;             // +0x08
    CArray<unsigned long>               Checksums;           // +0x14
    CArray<CRuntimeData>                RuntimeData;         // +0x20
    CArray<CBankFileEntryUpdateData*>   UpdateData;          // +0x2c
    CPackedUIntArray                    PackedDataOffset;    // +0x38
    CPackedUIntArray                    PackedDataSize;      // +0x48
    CPackedUIntArray                    PackedDataType;      // +0x58
    CPackedUIntArray                    PackedValid;         // +0x68
    unsigned long                       OpenFlags;           // +0x78
    CCountedPointer<CDiskFileWin32>     BankFile;            // +0x7c
    unsigned char                       _pad84[0xac - 0x84];
    CSymbolTree                         SymbolIndices;       // +0xac
    CSymbolTree                         OldSymbolIndices;    // +0xb8
    CSymbolTree                         FilenameIndices;     // +0xc4
    CCRCMap                             SymbolCRCIndices;    // +0xd0
private:
    void CloseEntries();
};

void CBankFile::CloseEntries()
{
    for (CArray<CBankFileEntryUpdateData*>::iterator it = UpdateData.begin(); it != UpdateData.end(); ++it) {
        CBankFileEntryUpdateData* entry = *it;
        if (entry)
            delete entry;
    }
    UpdateData.DeallocateMemory();
    RuntimeData.DeallocateMemory();
    Symbols.DeallocateMemory();
    BankFile.ReleaseData();
    SymbolIndices.Clear();
    SymbolCRCIndices.Clear();
    OldSymbolIndices.Clear();
    FilenameIndices.Clear();
    PackedDataOffset.Clear();
    PackedDataSize.Clear();
    PackedDataType.Clear();
    PackedValid.Clear();
    Size = 0;
}