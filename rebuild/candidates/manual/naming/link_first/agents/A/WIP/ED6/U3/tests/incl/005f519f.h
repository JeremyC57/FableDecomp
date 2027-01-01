extern "C" void* __fastcall EmptyText(void* s) { *(void**)s = 0; return s; }       // only for the constants of the unnamed namespace
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@EmptyText@4")
namespace { CCharString TITLE_NAME; }
//S extern "C" { Str g_title = { "title" }; }|||static Str& g_title = *(Str*)&::TITLE_NAME;
