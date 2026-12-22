// CBankFile::WritePadding(unsigned long count) -- make the bank file writable (reopen once), then write `count` zero bytes at the current position
// Leaf: ?WritePadding@CBankFile_Retail@@QAEXK@Z (Ego_r.pdb `?WritePadding@CBankFile@@AAEXK@Z`, private; the landed caller 0x009CD330 calls it WriteZeros)
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CCB20, 156 bytes, __fastcall, ret 4.
// The catalog label (CBankFile::MakeWritable) names the inlined first half: the body of the landed
// CBankFile::MakeWritable() 0x009CBF90 is repeated here verbatim, followed by the zero fill. Callers:
// 0x009CCD9C, 0x009CE57F, 0x009CE960 and the write helper 0x009CD330 (its padding argument).
// Callees: CDiskFile virtual slots 7 (GetPosition), 2 (Close), 1 (Open), 5 (Seek), 4 (Write, +0x10);
// the byte-vector fill constructor 0x009D2A40 (labelled Vector_InitFill), free 0x00BFEA14.
// Layout: the retail CBankFile layout of the landed rows (engine/CBankFile.h is the PDB layout, 0x10 higher
// from +0x38 on): BankFile_Data +0x7C, Filename +0x84 (CWideString), WrittenToFile +0x8E.
// Shape: MakeWritable() inlined; the zero buffer is a local byte vector built by the out-of-line fill
// constructor (n, const value&, const allocator&) whose value and allocator temporaries are both homed
// in the dead `count` argument slot (`lea ecx,[esp+18h] ; push ecx ; lea edx,[esp+1Ch] ; push edx` both
// address it, the zero byte is stored after the pushes); its data pointer is the inline "first, or the
// array's own address when empty" accessor; the vector's inline destructor frees the storage.
// The two temporaries share the dead slot only with a same-TU noinline stand-in for the fill constructor (the
// const-ref taker; extern, VC7.1 gives them their own frame words, 26 lines), and the file pointer is a named local
// read before the accessor (retail loads it into ecx above the empty test).
// B_VECFILL_1 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x009D2A40 is called under the home row's own name.
#include <stdlib.h>

class CWideString;

struct CDiskFileCalls {
    virtual void v00();
    virtual void Open(const CWideString& filename, unsigned long mode, unsigned long share);   // slot 1 (+0x04)
    virtual void Close();                                                                       // slot 2 (+0x08)
    virtual void v03();
    virtual void Write(const void* data, unsigned long size, unsigned long flags);              // slot 4 (+0x10)
    virtual void Seek(unsigned long position);                                                  // slot 5 (+0x14)
    virtual void v06();
    virtual unsigned long GetPosition();                                                        // slot 7 (+0x1c)
};

#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE
#include "stlport/fable_containers.h"
struct CByteArray : public std::vector<unsigned char> {      // CArray<unsigned char>
    CByteArray(unsigned long count, unsigned char value) : std::vector<unsigned char>(count, value) { }
    unsigned char* GetData() { return size() != 0 ? _M_start : reinterpret_cast<unsigned char*>(this); }
};
struct CBankFile_Retail {                        // the retail layout; engine/CBankFile.h (PDB) disagrees with the bytes
    void*                     __vftable;            // +0x00
    unsigned long             Size;                 // +0x04
    unsigned char             _arrays[0x70];        // +0x08 Symbols .. PackedValid
    unsigned long             OpenFlags;            // +0x78
    CDiskFileCalls*           BankFile_Data;        // +0x7c CCountedPointer<CDiskFileWin32>::Data
    void*                     BankFile_Info;        // +0x80
    void*                     Filename_PStringData; // +0x84 CWideString
    void*                     BankHandle_PStringData; // +0x88 CCharString
    bool                      RetailMode;           // +0x8c
    bool                      ReadOnly;             // +0x8d
    bool                      WrittenToFile;        // +0x8e
    bool                      Solid;                // +0x8f
    void MakeWritable()                             // 0x009CBF90 (landed)
    {
        if (!WrittenToFile) {
            unsigned long position = BankFile_Data->GetPosition();
            BankFile_Data->Close();
            BankFile_Data->Open(*(const CWideString*)&Filename_PStringData, 2, 4);
            BankFile_Data->Seek(position);
            WrittenToFile = true;
        }
    }
    void WritePadding(unsigned long count);
};

void CBankFile_Retail::WritePadding(unsigned long count)
{
    MakeWritable();
    if (count) {
        CByteArray zeros(count, 0);
        CDiskFileCalls* file = BankFile_Data;
        file->Write(zeros.GetData(), count, 0);
    }
}
