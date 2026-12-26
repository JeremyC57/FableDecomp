// CBankFileEntryUpdateData::Equals(const CArray<CCharString>& filenames, CCountedPointer<CBankStateBlock> stateBlock) const -- the update record still matches when the state block's CRC and every source filename are unchanged
// Leaf: ?Equals@CBankFileEntryUpdateData@@ABE_NABV?$CArray@VCCharString@@@@V?$CCountedPointer@VCBankStateBlock@@@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC750, length 235 bytes (+5 int3), ret 0xc. Ego_r.pdb
// ?Equals@CBankFileEntryUpdateData@@ABE_NABV?$CArray@VCCharString@@@@V?$CCountedPointer@VCBankStateBlock@@@@@Z (private
// there; public here).
// Callees: the state block's virtual slot 2 (+0x08, CreateCRC), strcmp @ 0x00BFEBA8, operator delete @ 0x00BFE9BC (the by-value
// counted pointer's count block, released on each of the three exits). "" @ 0x0129AAF4 for empty strings.
// Shape: CCharString's inline c_str() tests the null block first (`if (p == 0) return ""; return p->Text;`, retail's
//   `test ; jne` to the load); the loop names `const CCharString& mine = Filenames[i]` before the strcmp (its element
//   address is formed before the argument's c_str, as retail); the small vector's count is a signed char (`movsx`); the loop
// bound (the array's size) is re-evaluated after each strcmp; the argument's destructor releases the count block without
// zeroing (no reload: the block pointer is read once).
// Layout = Ego_r.pdb CBankFileEntryUpdateData: StateBlockCRC +0, Filenames +0xc (CSmallVector<CCharString,8>: Start +0,
// Size +4 schar).
extern "C" int __cdecl _stricmp(const char* a, const char* b); // 0x00BFEBA8 MSVCR71 _stricmp (import thunk)
void __cdecl operator delete(void* p);             // 0x00BFE9BC

class CCharStringData { public: const char* Text; };
class CCharString {
protected:
    static const char NullChar;                        // 0x0129AAF4
public:
    CCharStringData* PStringData;
    const char* c_str() const { if (PStringData == 0) return &NullChar; return PStringData->Text; }
};
#include "engine/CArray.h"
template <class T, int N> class CSmallVector { public:
    T* Start;                                      // +0
    signed char Size;                              // +4
    long size() const { return Size; }
    const T& operator[](unsigned long index) const { return Start[index]; }
};
#include "engine/CCountedPointer.h"
class CBankStateBlock {
public:
    virtual void v00(); virtual void v01();
    virtual unsigned long CreateCRC();             // slot 2 (+0x08): Ego_r / FableWin ?CreateCRC@<derived>@@UAEKXZ, engine/CBankStateBlock.h (NF33; was GetCRC() const)
};

class CBankFileEntryUpdateData {
public:
    unsigned long StateBlockCRC;                   // +0x00
    unsigned long InfoSize;                        // +0x04
    char* InfoBuffer;                              // +0x08
    CSmallVector<CCharString, 8> Filenames;        // +0x0c
    bool RequiresUpdate;                           // +0x14
    bool Exists;                                   // +0x15
    private:
    bool Equals(const CArray<CCharString>& filenames, CCountedPointer<CBankStateBlock> stateBlock) const;
    public:
};

bool CBankFileEntryUpdateData::Equals(const CArray<CCharString>& filenames, CCountedPointer<CBankStateBlock> stateBlock) const
{
    unsigned long crc = StateBlockCRC;
    if (crc != stateBlock->CreateCRC())
        return false;
    if (Filenames.size() != filenames.size())
        return false;
    for (unsigned long i = 0; i < (unsigned long)filenames.size(); ++i) {
        const CCharString& mine = Filenames[i];
        if (_stricmp(mine.c_str(), filenames[i].c_str()) != 0)
            return false;
    }
    return true;
}