// CStreamingFontDataBank::NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data) -- grow the font table to cover the new entry, create a streaming font entry for font data types 0..2, then let the bank file record it
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5F430, 213 bytes, `ret 0Ch` (protected virtual).
// Callees: STLport vector<CStreamingFontDataBankEntry*>::_M_insert_overflow @ 0x00A5F8E0, operator new @ 0x00BFEA1A,
//   CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, CBankFile::NotifyEntryAdded @ 0x009CBC20.
// Shape: the CShaderDataBank::NotifyEntryAdded twin (0x00A623D0) with the 0x18-byte entry constructor inlined (base ctor,
//   vtable 0x0129D5B4, zeroed CCountedPointer<CFontBank>, then bank/index/type). Retail Fonts +0x178 (base 0x164 + StateBlock).
// Leaf: ?NotifyEntryAdded@CStreamingFontDataBank@@MAEXKKABV?$CArray@D@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming (naming wave 24): ~CBaseClassNonCopyable 0x0099A300 is protected virtual (Ego_r.pdb / FableWin.pdb ??1CBaseClassNonCopyable@@MAE@XZ, engine/CBaseClassNonCopyable.h).
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
class CStreamingFontDataBank;
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // the growth path stays a call, its body visible in this TU as in retail
#include "engine/CArray.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
struct CBaseClassNonCopyable : CBaseClass {
    protected: CBaseClassNonCopyable(); public:                                 // 0x0099A2F0
    protected:
    virtual ~CBaseClassNonCopyable();                        // 0x0099A300
    public:
};
#include "engine/CCountedPointer.h"
class CFontBank;
class CStreamingFontDataBankEntry : public CBaseClassNonCopyable {   // vtable 0x0129D5B4, 0x18 bytes
public:
    CCountedPointer<CFontBank> Font;                        // +0x04
    CStreamingFontDataBank*    Bank;                        // +0x0c
    unsigned long              Index;                       // +0x10
    unsigned long              DataType;                    // +0x14
    CStreamingFontDataBankEntry(CStreamingFontDataBank* bank, unsigned long index, unsigned long type)
        : Bank(bank), Index(index), DataType(type) { }
    virtual bool IsLoaded() const;                          // slot 1 (0x00A5F220)
};
class CBankFile {
protected:
    virtual void NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data);   // 0x009CBC20
    unsigned char _body[0x174];
};
class CStreamingFontDataBank : public CBankFile {
protected:
    CArray<CStreamingFontDataBankEntry*> Fonts;             // +0x178
    virtual void NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data);
};
void CStreamingFontDataBank::NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data)
{
    while (index >= Fonts.size())
        Fonts.push_back(0);
    CStreamingFontDataBankEntry* entry = 0;
    if (type == 0 || type == 1 || type == 2)
        entry = new CStreamingFontDataBankEntry(this, index, type);
    Fonts[index] = entry;
    CBankFile::NotifyEntryAdded(type, index, data);
}