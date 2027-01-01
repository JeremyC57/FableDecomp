namespace row_object { static const void* g_copied; }
extern "C" void* __fastcall RowBaseCopied(void* self, int, const void* other) { ++row_object::g_base_made; row_object::g_copied = other; return self; }   // 0x0099A390
extern "C" void __fastcall RowBaseEnded(void*) { ++row_object::g_base_ended; }                                                                          // CBaseObject::~CBaseObject 0x0099A430
extern "C" void __fastcall RowHandleEnded(void** self) { row_object::GiveBack(self + 2); RowBaseEnded(self); }                                            // ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0
extern "C" void __cdecl RowSlotNotUsed() { printf("row object: a slot that the test never calls\n"); exit(1); }
#pragma comment(linker, "/alternatename:??0CBaseObject@@IAE@ABV0@@Z=@RowBaseCopied@12")
#pragma comment(linker, "/alternatename:??1CBaseObject@@MAE@XZ=@RowBaseEnded@4")
#pragma comment(linker, "/alternatename:??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ=@RowHandleEnded@4")
#pragma comment(linker, "/alternatename:?Validate@CBaseObject@@UBEXXZ=_RowSlotNotUsed")
@@SLOTS@@
extern "C" void* __fastcall RowConstructor(void* self, int, const void* other);
#pragma comment(linker, "/alternatename:@RowConstructor@12=??0CScriptGameResourceObjectScriptedThingBase@@QAE@ABV0@@Z")
namespace row_object {
static bool RowIsRight()
{
    for (int i = 0; i < 16; ++i) {
        unsigned char memory[0x20]; void* other[4]; void** words = (void**)memory; Block block = { i, DeleteData, &block };
        for (int k = 0; k < 2; ++k) {                                // without and with a count block
            memset(memory, 0xCD, sizeof memory); memset(other, 0xAB, sizeof other); other[2] = &other; other[3] = k ? &block : 0; g_base_made = 0;
            if (RowConstructor(memory, 0, other) != memory || g_base_made != 1 || g_copied != other || words[2] != other[2] || words[3] != other[3] || block.RefCount != (unsigned long)(i + k)) return Wrong("the copy constructor", i);
            for (int j = 4; j < 0x20; ++j) if (memory[j] != 0xCD && !(j >= 8 && j < 0x10)) return Wrong("the copy constructor wrote too much", i);
        }
        if (!EndIsRight(memory, words + 2, i & 3, i >> 2, i)) return false;
    }
    return true;
}
}
