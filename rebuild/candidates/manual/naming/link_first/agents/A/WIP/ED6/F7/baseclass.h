extern "C" void* __fastcall RowBaseMade(void* self) { ++row_object::g_base_made; return self; }              // CBaseClass::CBaseClass 0x0099A2D0
extern "C" void __fastcall RowBaseEnded(void*) { ++row_object::g_base_ended; }                                // CBaseClass::~CBaseClass 0x0099A2E0
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@RowBaseMade@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@RowBaseEnded@4")
