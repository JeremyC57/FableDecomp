// CActivateQuestDef::Transfer(CPersistContext&) -- persist ScriptName (a def-string table position) and LoadResources
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B5740, length 124 bytes (virtual, `ret 4`).
// Callees: CPersistContext::CheckCRC @ 0x00404500 (x2, the empty key "" @ 0x0122D70E), CDefString::
// TransferBinaryIn(CDataInputStream&) @ 0x0044FC00, CDataOutputStream::WriteSLONG @ 0x00993EB0
// (manifest "WriteCBYTE"; it receives the whole dword), CPersistTraits<bool>::TransferBinaryIn @ 0x00403EB0,
// CDataOutputStream::WriteEBOOL @ 0x00993E30.
//
// Shape: two inline CPersistContext::Transfer<T> calls of the landed CReadableDef::Transfer (0x007E81B0)
// template -- each member address formed before its CRC call (ebx = &ScriptName, then `add edi,2Ch` for
// LoadResources), the mode switch (`sub eax,2 ; je ; dec eax ; jne`) with the save arm inline. The def string's
// traits forward to the string's own load (on the member, the load stream pushed) and save (its table position
// as a dword); the bool load uses the empty traits temporary in the dead argument slot. `this` is the PDB header
// layout (ScriptName_TablePos +0x28, LoadResources +0x2c).
// Leaf: ?Transfer@CActivateQuestDef@@UAEXAAVCPersistContext@@@Z
// Name: slot 18 of the class table 0x0123C7F4; Ego_r.pdb 0x007B5950, FableWin.pdb 0x026E56B0.
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CACTIVATEQUESTDEF
#define FABLE_RETAIL_CACTIVATEQUESTDEF_RTTI_DECLS
#define FABLE_RETAIL_CACTIVATEQUESTDEF_ALLOC
#define FABLE_RETAIL_CACTIVATEQUESTDEF_CTOR_DECL
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "fable_string.h"
#include "engine/CActivateQuestDef.h"
#include "engine/CDefString.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"

template<class T> struct CPersistTraits;
template<> struct CPersistTraits<bool> {
    CPersistTraits() {}
    void TransferBinaryIn(CMemoryDataInputStream& stream, bool& value);   // 0x00403EB0
    static void TransferBinaryOut(CDataOutputStream* stream, const bool& value) { stream->WriteEBOOL(value); }
};
template<> struct CPersistTraits<CDefString> {
    CPersistTraits() {}
    void TransferBinaryIn(CMemoryDataInputStream& stream, CDefString& value) { value.TransferBinaryIn(stream); }
    static void TransferBinaryOut(CDataOutputStream* stream, const CDefString& value) { value.TransferBinaryOut(*stream); }
};

class CPersistContext { public:
    unsigned char           _pad00[0x18];
    long                    m_mode;                     // +0x18 (2 = load, 3 = save)
    unsigned char           _pad1c[0x08];
    CMemoryDataInputStream* m_pLoadStream;              // +0x24
    CDataOutputStream*      m_pSaveStream;              // +0x28
    protected: void CheckCRC(const char* name); public:                    // 0x00404500
    template<class T> void Transfer(const char* name, T& value)
    {
        CheckCRC(name);
        switch (m_mode) {
        case 2:
            CPersistTraits<T>().TransferBinaryIn(*m_pLoadStream, value);
            break;
        case 3:
            CPersistTraits<T>::TransferBinaryOut(m_pSaveStream, value);
            break;
        }
    }
};

void CActivateQuestDef::Transfer(CPersistContext& context)
{
    context.Transfer("", ScriptName);
    context.Transfer("", LoadResources);
}
