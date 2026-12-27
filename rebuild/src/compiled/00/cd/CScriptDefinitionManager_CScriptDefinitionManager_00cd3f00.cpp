// CScriptDefinitionManager::CScriptDefinitionManager() -- the definition manager of the script definitions: compiled file "script.bin" and an empty error callback
// Leaf: ??0CScriptDefinitionManager@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CD3F00, length 55 bytes.
// Retail bytes: push ecx ; push esi ; mov esi,ecx ; push offset L"script.bin" ; lea ecx,[esp+8] ; call CWideString::CWideString ; push offset callback ;
//               lea eax,[esp+8] ; push eax ; mov ecx,esi ; call CDefinitionManager::CDefinitionManager ; lea ecx,[esp+4] ; call CWideString::~CWideString ;
//               mov dword ptr [esi],offset vftable(0x012C2648) ; mov eax,esi ; pop esi ; pop ecx ; ret
// Callees: CWideString::CWideString 0x0099B6B0, CDefinitionManager::CDefinitionManager 0x009B0470, CWideString::~CWideString 0x0099B510. The callback is
//   ErrorCallback 0x00CD3EE0, an empty function; the text at 0x012C2654 is L"script.bin". The table 0x012C2648 has three slots and no RTTI.
// One file: the destructor 0x00CD3EC0, ErrorCallback 0x00CD3EE0, this constructor and the deleting destructor 0x00CD4330 (which has the destructor
//   expanded) belong to one class; the three others are thin rows of this file. VC7.1 writes the class table and the deleting destructor here.
// Shape: the file name comes from an inline helper that returns the CWideString by value, so it is built in the one-word
//   frame before the callback is pushed (a bare temporary pushes the last argument first); it dies right after the base constructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_CTOR
#include "fable_string.h"
#include "engine/CScriptDefinitionManager.h"

void __fastcall ResetGlobalScriptDef();                     // 0x00CBEEB0

CScriptDefinitionManager::~CScriptDefinitionManager()       // 0x00CD3EC0
{
    ResetGlobalScriptDef();
}

void __fastcall CScriptDefinitionManager::ErrorCallback(const CCharString&)   // 0x00CD3EE0
{
}

static inline CWideString ScriptDefinitionFileName() { return CWideString(L"script.bin"); }

CScriptDefinitionManager::CScriptDefinitionManager()
    : CDefinitionManager(ScriptDefinitionFileName(), &ErrorCallback)
{
}
