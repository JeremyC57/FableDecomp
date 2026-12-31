// CDriverRecordMap::CreateEntry(const unsigned long* number) -- allocates a driver record for the number (a failed allocation raises the "EMEM" warning of PKCAutoMap.h line 40), adds it to the list and returns it.
// Leaf: ?CreateEntry@CDriverRecordMap@@QAEPAUSDriverRecord@@PBK@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C31560, oracle length 249 bytes. Built under /EHsc.
// Retail bytes:  ... push 30h ; mov edi,ecx ; call operator new ; add esp,4 ; mov [esp+8],eax ; test eax,eax ; mov dword ptr [esp+14h],0 ; je null ; mov ecx,[esp+1Ch] ; mov edx,[ecx] ; push edx ; mov ecx,eax ; call CEntry::CEntry ; mov esi,eax ; jmp got ; null: xor esi,esi ; got: test esi,esi ; mov dword ptr [esp+14h],-1 ; jne reg ; mov edx,[g_pchNil] ; mov [esp+8],edx ; mov edx,offset "d:\dev\audio\ver_fable_1.5_b\libpk\PKCAutoMap.h" ; lea ecx,[esp+8] ; mov dword ptr [esp+14h],1 ; call Append ; ... mov edx,28h ; ... call AppendNumber ; ... call Append ("EMEM") ; ... call Append ("\n") ; mov eax,[g_pfnAssertHook] ; test eax,eax ; je skip ; mov ecx,[esp+8] ; call eax ; skip: lea ecx,[esp+8] ; mov dword ptr [esp+14h],-1 ; call ~CString ; lea ecx,[esp+1Ch] ; call CTrace::CTrace ; reg: mov eax,[edi] ; push esi ; mov ecx,edi ; call [eax+24h] ; ... mov eax,esi ; ... ret 4
// Descriptive names (libpk has no PDB or RTTI): the record has the size and the fields of SDriverRecord, its constructor is 0x00C3BAA0. Caller: 0x00C313C0.
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_SSAMPLEHEADER_FORMAT
#define FABLE_RETAIL_BANK_PLAY_FIELDS_PASS33
#define FABLE_RETAIL_CBANKRECORDS_SERIALISE
#define FABLE_RETAIL_PKSERIALISECPARSER_READER_PASS23
#define FABLE_RETAIL_PKSERIALISECPARSER_TRANSFER
#define FABLE_RETAIL_SDRIVERRECORD_NAME
#define FABLE_RETAIL_CEVENTRECORD_ARRAY
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ULONG
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_SDRIVERRECORD_NUMBER_CTOR
#define FABLE_RETAIL_CDRIVERRECORDMAP
void* __cdecl operator new(unsigned int size);
#include "libpk/CBankProcessor.h"

SDriverRecord* CDriverRecordMap::CreateEntry(const unsigned long* number)
{
    SDriverRecord* record = new SDriverRecord(*number);
    if (!record) {
        {
            CString line;
            line << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoMap.h" << "(" << 40L << ") : " << "EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
    Add(record);
    return record;
}
