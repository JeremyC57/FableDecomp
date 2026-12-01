// Leaf: @DtorMsgEventList_C@4
struct MsgEventList { void* p; };

extern "C" void __fastcall BaseDtor_C0BE20(MsgEventList* self);

// wfb1 (2026-12-01): the indirect call goes through IAT slot 0x014401B8, which Fable.exe's import directory names MSVCR71.dll!_strrev
// (not free: the catalog label misread it, T3 nf415). Declared as the import, so VC7.1 emits `call [__imp___strrev]` (the landed
// CString::MakeUpper 0x00C0C910 form for _strupr); the stand-in model and self are unchanged (the MFC-style CString::MakeReverse port is T3 nf415's).
extern "C" __declspec(dllimport) char* __cdecl _strrev(char* text);   // IAT 0x014401B8

extern "C" void __fastcall DtorMsgEventList_C(MsgEventList* self)
{
    BaseDtor_C0BE20(self);
    _strrev((char*)self->p);
}
