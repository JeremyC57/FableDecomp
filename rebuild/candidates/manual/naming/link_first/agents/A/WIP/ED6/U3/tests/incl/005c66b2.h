extern "C" void* __fastcall EmptyText(void* s) { *(void**)s = 0; return s; }       // only for the constants of the unnamed namespace
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@EmptyText@4")
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@XZ=@EmptyText@4")
namespace { const CWideString NEWLINE; const CCharString AUGMENTATIONS_LEFT_DESCRIPTION_STRING_M, AUGMENTATIONS_LEFT_DESCRIPTION_STRING_R, AUGMENTATIONS_MENU_ENTRY_NAME, AUG_DESCRIPTION_STRING; }
extern "C" bool __fastcall Alive(const void* p); template<class T> bool __fastcall IS_THING_ALIVE(const T& p) { return Alive(&p); }
//S template<class T> class CIntelligentPointer; class CThing; template<class T> bool __fastcall IS_THING_ALIVE(const T&); template<> bool __fastcall IS_THING_ALIVE(const CIntelligentPointer<CThing>& p) { int at = (char*)&p - (char*)g_raw; CHECK(at == 0x134 || at == 0x141); return (at == 0x134 ? g_melee : g_ranged) != 0; }|||extern "C" bool __fastcall Alive(const void* p) { int at = (char*)p - (char*)g_raw; CHECK(at == 0x134 || at == 0x141); return (at == 0x134 ? g_melee : g_ranged) != 0; }
