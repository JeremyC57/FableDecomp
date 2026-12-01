// Leaf: ?DtorMsgEventList_B@@YIXPAUMsgEventList@@@Z
struct MsgEventList { void* p0; };

/* helper at 0xc0be20, called this-in-ecx */
void __fastcall MsgEventList_SubDtor(MsgEventList* self);

// wfb1 (2026-12-01): Fable.exe's import directory names the IAT slot 0x01440030 MSVCR71 _strlwr (T3 nf415; the HEAD row called it
// through a typed-in slot address as a "free function pointer"). Called through its dllimport declaration, as the landed sibling
// 0x00C0C910 CString::MakeUpper calls _strupr (IAT 0x0144002C).
extern "C" __declspec(dllimport) char* __cdecl _strlwr(char* text);   // IAT 0x01440030

void __fastcall DtorMsgEventList_B(MsgEventList* self)
{
    MsgEventList_SubDtor(self);
    _strlwr((char*)self->p0);
}
