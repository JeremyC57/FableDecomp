#ifndef FABLE_ENGINE_CBANKFILEENTRYUPDATEDATA_H
#define FABLE_ENGINE_CBANKFILEENTRYUPDATEDATA_H
// CBankFileEntryUpdateData (new, chunk 849, row 0x009CF3A0 CBankFile::WriteSymbolHeaderFile): Ego_r.pdb layout (struct_layouts_egor.tsv,
// 32 bytes): StateBlockCRC +0, InfoSize +4, InfoBuffer +8, Filenames +0xC (CSmallVector<CCharString,8>, 8 bytes, no shared header:
// opaque), RequiresUpdate +0x14 (retail `mov cl,[edx+14h]` at 0x009CF53B), Exists +0x15, StateBlock +0x18
// (CCountedPointer<CBankStateBlock>). Private with CBankFile as friend (Ego_r: CBankFile reads RequiresUpdate).
#include "engine/CCountedPointer.h"
class CBankStateBlock;
#ifdef FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
// Retail opt-in (wf18, row 0x009CE5E0 CBankFile::AddEntryMultipleFiles): the retail (TLC) record is 0x18 bytes -- `operator new(18h)`
// at 0x009CE7D9 and the landed dtor 0x009CC6C0 -- so the Ego_r StateBlock member (+0x18) is absent. Filenames is typed as the Ego_r
// CSmallVector<CCharString,8> (Start +0 T*, Size +4 signed char; no shared header, minimal model). Adds the private inline ctor
// (Ego_r ??0CBankFileEntryUpdateData@@AAE@XZ, retail out-of-line copy 0x009CC6A0, expanded in place by that row), Equals 0x009CC750
// and SetFilenames 0x009CC840 (Ego_r private ABE / AAE).
#include "engine/CArray.h"
#include "fable_string.h"
#ifndef FABLE_CSMALLVECTOR_MINIMAL
#define FABLE_CSMALLVECTOR_MINIMAL
template <class T, int N> class CSmallVector {
public:
    CSmallVector() : Start(0), Size(0) { }
#ifdef FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26
    explicit CSmallVector(unsigned long count): Start(0), Size(0) { Allocate(count); }
    ~CSmallVector() { Clear(); }
#ifdef FABLE_RETAIL_BANKFILE_FILENAME_COPY_SITE_PASS26
    const CSmallVector& operator=(const CSmallVector& other) {
        if(&other!=this) {
            // Inline-budget: native 009D01F2 calls the copy after the identity check.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            Copy(other);
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
        return *this;
    }
#else
    const CSmallVector& operator=(const CSmallVector& other) { if(this!=&other) Copy(other); return *this; }
#endif
    T& operator[](unsigned long index) { return Start[index]; }
    bool empty() const { return Size==0; }
protected:
    void Allocate(unsigned long);
    void Copy(const CSmallVector&);
    void Clear() { if(Start) delete[] Start; Start=0; Size=0; }
public:
#endif
#if defined(FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_CLEARINFO) && !defined(FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26)
    ~CSmallVector() { Clear(); }
protected:
    void Clear();                                                   // 0x009D2110, called out of line
public:
#endif
    T* Start;                                                       // +0x00
    signed char Size;                                               // +0x04
};
#endif
#endif
class CBankFileEntryUpdateData {
    friend class CBankFile;
private:
    unsigned long StateBlockCRC;                                    // +0x00
    unsigned long InfoSize;                                         // +0x04
    char* InfoBuffer;                                               // +0x08
#ifdef FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
    CSmallVector<CCharString,8> Filenames;                          // +0x0C
#else
    unsigned char Filenames[0x8];                                   // +0x0C CSmallVector<CCharString,8>
#endif
#ifdef FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_READINFO
    // NF76 opt-in (row 0x00B41FA0 CEngineWorldMap::LoadWaterData): FableWin.pdb ?GetInfoSize@CBankFileEntryUpdateData@@QBEKXZ (inline in
    // retail: `mov esi,[ebx+4]`, 0x00B41FC8) and Ego_r.pdb / FableWin.pdb ?ReadInfo@CBankFileEntryUpdateData@@QBEXKPAXK@Z (out of line
    // at 0x009CBE90). No layout change.
public:
    unsigned long GetInfoSize() const { return InfoSize; }
    void ReadInfo(unsigned long offset, void* buffer, unsigned long size) const;   // 0x009CBE90
private:
#endif
#ifdef FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26
private:
    void SetStateBlockCRC(unsigned long value) { StateBlockCRC=value; }
    void SetInfo(const CArray<char>& info) {
        if(InfoBuffer){ delete[] InfoBuffer; InfoBuffer=0; }
        InfoSize=0;
        InfoSize=info.size();
        if(InfoSize) {
            InfoBuffer=new char[InfoSize];
            memcpy(InfoBuffer,info.GetAsCArray(),InfoSize);
        }
    }
#endif
#ifdef FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
public:
    unsigned long GetFileCount() const { return Filenames.Size; }
    const CCharString& GetFilename(unsigned long index) const { return Filenames.Start[index]; }
private:
#endif
#ifdef FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_CLEARINFO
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
    bool Exists;                                                    // +0x15
#ifdef FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
    CBankFileEntryUpdateData() : StateBlockCRC(0), InfoSize(0), InfoBuffer(0), RequiresUpdate(false), Exists(true) { }   // 0x009CC6A0
    bool Equals(const CArray<CCharString>& filenames, CCountedPointer<CBankStateBlock> stateBlock) const;   // 0x009CC750
    void SetFilenames(const CArray<CCharString>& filenames);                                               // 0x009CC840
#else
    CCountedPointer<CBankStateBlock> StateBlock;                    // +0x18
#endif
};
#endif
