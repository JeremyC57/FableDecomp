import re,glob
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_g/rebuild/'; R=S+'/lanes/CB2/r/C_HDRDECL_3/'
t=open(G+'include/engine/CBankFileEntryUpdateData.h').read()
def rep(t,a,b): assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
t=rep(t,'''public:
#endif
    T* Start;                                                       // +0x00
''','''public:
#endif
#if defined(FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_CLEARINFO) && !defined(FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26)
    ~CSmallVector() { Clear(); }
protected:
    void Clear();                                                   // 0x009D2110, called out of line
public:
#endif
    T* Start;                                                       // +0x00
''')
t=rep(t,'''    bool RequiresUpdate;                                            // +0x14
''','''#ifdef FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_CLEARINFO
    // Opt-in (row 0x009CD3C0 CBankFile::DeleteEntry; needs FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL): the inline ClearInfo and the private
    // inline destructor, Ego_r.pdb / FableWin.pdb ?ClearInfo@CBankFileEntryUpdateData@@QAEXXZ and ??1CBankFileEntryUpdateData@@AAE@XZ. Retail
    // expands both where it deletes a record; the copies out of line are 0x009CBEE0 and 0x009CC6C0. No layout change.
public:
    void ClearInfo()
    {
        if (InfoBuffer) {
            delete[] InfoBuffer;
            InfoBuffer = 0;
        }
        InfoSize = 0;
    }
private:
    ~CBankFileEntryUpdateData() { ClearInfo(); }
#endif
    bool RequiresUpdate;                                            // +0x14
''')
open(R+'inc/engine/CBankFileEntryUpdateData.h','w').write(t)
s=open(glob.glob(G+'src/compiled/00/9c/*_009cd3c0.cpp')[0]).read()
i=s.index('struct CFilenameVector {'); j=s.index('#include "engine/CArray.h"')
s=s[:i]+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_CLEARINFO
#include "engine/CBankFileEntryUpdateData.h"
'''+s[j:]
open(R+'e/009cd3c0.cpp','w').write(s)
U='''// Unit: %s
//   No code of its own: the source of 0x009CD3C0 is included below.
#include "../src/compiled/00/9c/CBankFile_DeleteEntry_009cd3c0.cpp"
'''
W=lambda a,x,u: open(R+'e/%s.cpp'%a,'w').write(x+U%u)
W('009cbee0','''// CBankFileEntryUpdateData::ClearInfo() -- free the info buffer and set its size to zero
// Leaf: ?ClearInfo@CBankFileEntryUpdateData@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CBEE0, 35 bytes (+ int3 padding).
// Callee: operator delete[] @ 0x00BFEB1C.
// Name: Ego_r.pdb 0x00B19C00 ?ClearInfo@CBankFileEntryUpdateData@@QAEXXZ, directly behind ReadInfo 0x00B19BC0 as here behind 0x009CBE90;
//   it frees InfoBuffer (+8) and clears InfoSize (+4), the members of that class.
''','ClearInfo is inline in the class (engine/CBankFileEntryUpdateData.h); retail expands it in the destructor and keeps this copy.')
W('009cc6c0','''// CBankFileEntryUpdateData::~CBankFileEntryUpdateData() -- bank-entry update record dtor: ClearInfo (free the info buffer, zero its size), then ~Filenames
// Leaf: ??1CBankFileEntryUpdateData@@AAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CC6C0 (ctor 0x009CC6A0 adjacent).
// Identity: Ego_r.pdb ??1CBankFileEntryUpdateData@@AAE@XZ (private); the retail record has no StateBlock member.
// Callees: ClearInfo 0x009CBEE0 inlined (delete[] InfoBuffer), CSmallVector<CCharString,8>::Clear 0x009D2110 through ~CSmallVector.
''','the destructor is inline in the class (engine/CBankFileEntryUpdateData.h); retail expands it where CBankFile deletes a record and keeps this copy.')
W('009d3100','''// CBankFileEntryUpdateData::`scalar deleting destructor'(unsigned int) -- the destructor, expanded, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCBankFileEntryUpdateData@@AAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D3100, 63 bytes, thiscall, `ret 4`.
// Callees: operator delete[] 0x00BFEB1C, CSmallVector<CCharString,8>::Clear 0x009D2110, operator delete 0x00BFE9BC.
// Name: FableWin.pdb ??_GCBankFileEntryUpdateData@@AAEPAXI@Z (one PDB); the body is that of ~CBankFileEntryUpdateData 0x009CC6C0.
''','the compiler makes this function where CBankFile deletes a record; nothing calls it, retail expands it there.')
s=open(glob.glob(G+'src/compiled/00/9c/*_009cd850.cpp')[0]).read()
i=s.index('#include "fable_compiler.h"'); j=s.index('struct CRuntimeData { unsigned long Offset')
s=s[:i]+'''#include "fable_compiler.h"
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
'''+s[j:]
s=s.replace('    void Clear() { Finish = CopyRange(Finish, Finish, Start); }','''    void Clear()
    {
        SKeyPair* to = Start;
        SKeyPair* from = Finish;
        for (long n = Finish - from; n > 0; --n, ++from, ++to)
            *to = *from;
        Finish = to;
    }''').replace('''    for (CBankFileEntryUpdateData** it = UpdateData.first; it != UpdateData.last; ++it) {''','''    for (CArray<CBankFileEntryUpdateData*>::iterator it = UpdateData.begin(); it != UpdateData.end(); ++it) {''')
i=s.index('class CCPPointerInfo { public:'); j=s.index('struct CSymbolTree {'); s=s[:i]+'class CDiskFileWin32;\n\n'+s[j:]
s=s.replace('    CDiskFilePointer                    BankFile;            // +0x7c','    CCountedPointer<CDiskFileWin32>     BankFile;            // +0x7c').replace('BankFile.Reset();','BankFile.ReleaseData();')
s=rep(s,'''erase as
//   `last = copy(last, last, first)`, detach through Exchange, free); pointer elements copy through STLport's
//   __copy_trivial (memmove), 12-byte elements through the counted copy loop; the tree clears and the CRC vector-map
//   clear are the landed ClearEntries forms; the counted pointer reset re-reads its info member after the decrement.''','''clear(),
//   then swap with an empty array, whose storage is freed); pointer elements copy through STLport's
//   __copy_trivial (memmove), 12-byte elements through the counted copy loop; the tree clears and the CRC vector-map
//   clear are the landed ClearEntries forms; the counted pointer's ReleaseData re-reads its info member after the decrement.''')
s=rep(s,'CSmallVector<CCharString,8>::~CSmallVector @ 0x009D2110','CSmallVector<CCharString,8>::Clear @ 0x009D2110')
open(R+'e/009cd850.cpp','w').write(s)
