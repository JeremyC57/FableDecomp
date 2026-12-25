// private: void * __thiscall CBankFileEntryUpdateData::`scalar deleting dtor'(unsigned int)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D3100.
void __cdecl operator delete[](void* block);                 // 0x00BFEB1C (MSVCR71 ??_V thunk)

class CCharString;

template <class T, int N> class CSmallVector {              // Ego_r.pdb CSmallVector<CCharString,8>: Start +0, Size (schar) +4
public:
    CSmallVector() : Start(0), Size(0) { }
    ~CSmallVector() { Clear(); }
protected:
    void Clear();                                            // 0x009D2110 ?Clear@?$CSmallVector@VCCharString@@$07@@IAEXXZ
    T*          Start;                                       // +0x00
    signed char Size;                                        // +0x04
};

class CBankFileEntryUpdateData {
private:
    CBankFileEntryUpdateData();                              // 0x009CC6A0
    ~CBankFileEntryUpdateData() { ClearInfo(); }
public:
    friend void DestroyOne(CBankFileEntryUpdateData* data);
    void ClearInfo()                                         // inline in retail here; its own function is 0x009CBEE0
    {
        if (InfoBuffer) {
            delete[] InfoBuffer;
            InfoBuffer = 0;
        }
        InfoSize = 0;
    }
    unsigned long                 StateBlockCRC;             // +0x00
    unsigned long                 InfoSize;                  // +0x04
    char*                         InfoBuffer;                // +0x08
    CSmallVector<CCharString, 8>  Filenames;                 // +0x0c
    bool                          RequiresUpdate;            // +0x14
    bool                          Exists;                    // +0x15
};

// The delete-expression emits the compiler's scalar deleting destructor.
void DestroyOne(CBankFileEntryUpdateData* data) { delete data; }
