// CShaderDataBank::NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data) -- grow the shader table to cover the new entry, create the entry for vertex/pixel shader types, then let the bank file record it
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A623D0, 174 bytes, `ret 0Ch` (protected virtual, PDB
//   `?NotifyEntryAdded@CShaderDataBank@@MAEXKKABV?$CArray@D@@@Z`).
// Leaf: ?NotifyEntryAdded@CShaderDataBank@@MAEXKKABV?$CArray@D@@@Z
// Callees: STLport vector<CShaderBankEntry*>::_M_insert_overflow @ 0x00A62740 (manifest "StdVector_InsertN_Shader"),
//   operator new @ 0x00BFEA1A, CShaderBankEntry::CShaderBankEntry(unsigned long type, unsigned long index,
//   CShaderDataBank* bank) @ 0x00A62120 (0x24 bytes in retail), CBankFile::NotifyEntryAdded @ 0x009CBC20
//   (qualified, non-virtual base call).
// Shape: `while (index >= Shaders.size()) Shaders.push_back(0);` with STLport's push_back inlined: the null
//   value is a conversion temporary bound to `const T&`, homed once in the dead `index` argument slot (index
//   itself lives in ebx), stored in place as an immediate when there is room (`add [esi+4],edi` with the
//   element size hoisted into edi), else handed with the `__true_type` tag to _M_insert_overflow. Only shader
//   types 0 and 1 get an entry; anything else stores a null pointer (the `xor eax,eax` before the type test).
// Retail layout: Shaders +0x110 (CBankFile base 0x110 bytes; engine/CShaderDataBank.h carries the PDB +0x174,
//   so a local model is used, as in the landed CShaderDataBank::CloseShaders 0x00A62050).
class CShaderDataBank;

#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE   // the growth path stays a call, its body visible in this TU as in retail
#include "engine/CArray.h"

class CShaderBankEntry {
public:
    CShaderBankEntry(unsigned long type, unsigned long index, CShaderDataBank* bank);   // 0x00A62120
    unsigned char _body[0x24];
};

class CBankFile {
protected:
    virtual void NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data);   // 0x009CBC20
    unsigned char _body[0x10c];
};

class CShaderDataBank : public CBankFile {
protected:
    CArray<CShaderBankEntry*> Shaders;                      // +0x110
    virtual void NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data);
};

void CShaderDataBank::NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& data)
{
    while (index >= Shaders.size())
        Shaders.push_back(0);
    CShaderBankEntry* entry = 0;
    if (type == 0 || type == 1)
        entry = new CShaderBankEntry(type, index, this);
    Shaders[index] = entry;
    CBankFile::NotifyEntryAdded(type, index, data);
}