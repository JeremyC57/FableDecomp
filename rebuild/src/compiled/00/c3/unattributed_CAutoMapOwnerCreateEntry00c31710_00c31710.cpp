// Leaf: ?CreateEntry@CAutoMapOwner_00c31710@@QAEPAUCEntry_00c31710@@PAX@Z
// Flags: /O2 /Oy /W3 /EHsc
// CAutoMapOwner_00c31710::CreateEntry(key) -- EH-framed factory (the manifest's "CControllerDisconnect_Constructor" is propagated): a 12-byte entry is allocated (null-checked `new`, state 0 frees it if the constructor @ 0x00C3B670 throws) from the key; a failed allocation raises the "EMEM" warning (PKCAutoMap.h line 40: an MFC-style string in a nested block handed to the log sink at 0x0143BB2C, then the empty trace temporary @ 0x00C16750 in the dead argument slot; state 1); the entry is registered through the owner's slot-9 virtual and returned
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C31710, oracle length 248 bytes. Built under /EHsc.
// Retail bytes:  ... push 0Ch ; mov edi,ecx ; call operator new ; add esp,4 ; mov [esp+8],eax ; test eax,eax ; mov dword ptr [esp+14h],0 ; je null ; mov ecx,[esp+1Ch] ; push ecx ; mov ecx,eax ; call CEntry::CEntry ; mov esi,eax ; jmp got ; null: xor esi,esi ; got: test esi,esi ; mov dword ptr [esp+14h],-1 ; jne reg ; mov edx,[g_pchNil] ; mov [esp+8],edx ; mov edx,offset "d:\dev\audio\ver_fable_1.5_b\libpk\PKCAutoMap.h" ; lea ecx,[esp+8] ; mov dword ptr [esp+14h],1 ; call Append ; ... mov edx,28h ; ... call AppendNumber ; ... call Append ("EMEM") ; ... call Append ("\n") ; mov eax,[g_pfnAssertHook] ; test eax,eax ; je skip ; mov ecx,[esp+8] ; call eax ; skip: lea ecx,[esp+8] ; mov dword ptr [esp+14h],-1 ; call ~CString ; lea ecx,[esp+1Ch] ; call CTrace::CTrace ; reg: mov eax,[edi] ; push esi ; mov ecx,edi ; call [eax+24h] ; ... mov eax,esi ; ... ret 4
// The classes are named by address.
// The entry is a CEventRecord (libpk/CBankProcessor.h).
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#define FABLE_RETAIL_CEVENTRECORD_ARRAY
#define FABLE_RETAIL_CEVENTRECORD_NAME_CTOR_ONE
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
void* __cdecl operator new(unsigned int size);
#include "libpk/CBankProcessor.h"

struct CEntry_00c31710;                    // the name of the entry in the own symbol: a CEventRecord
struct CAutoMapOwner_00c31710 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void Register(CEventRecord* entry);   // slot 9
    CEntry_00c31710* CreateEntry(void* key);
};

CEntry_00c31710* CAutoMapOwner_00c31710::CreateEntry(void* key)
{
    CEventRecord* entry = new CEventRecord(*static_cast<const CString*>(key));
    if (!entry) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoMap.h" << "(" << 40L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    Register(entry);
    return reinterpret_cast<CEntry_00c31710*>(entry);
}
