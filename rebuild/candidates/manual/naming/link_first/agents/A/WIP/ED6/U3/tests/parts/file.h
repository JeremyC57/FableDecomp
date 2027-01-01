// CDiskFileWin32: 24 bytes of which +0xC is the length and +0x18 the name; the class table of the row's object is not used by these calls
static int g_files; static const void* g_file_name; static long g_length;
extern "C" void* __fastcall FileOpen(char* self, void*, const Str* name, int access, unsigned long flags) { CHECK(access == 1 && flags == 2); ++g_files; g_file_name = name->Text; At<long>(self, 0xC) = g_length; StrCopy((Str*)(self + 0x18), 0, name); return self; }
extern "C" void __fastcall FileClose(char*) { --g_files; }
extern "C" void __fastcall BaseEnd(void*) { }
//A 0099ad80 FileOpen 20
//A 0099a920 FileClose 4
//A 0099a300 BaseEnd 4
