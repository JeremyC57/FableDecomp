namespace row_object { static int g_surfaces; static void* g_surface[4]; }
extern "C" void __fastcall RowSurfaceEnded(void* self) { if (row_object::g_surfaces < 4) row_object::g_surface[row_object::g_surfaces] = self; ++row_object::g_surfaces; if (row_object::g_base_ended) row_object::g_surfaces = 99; }   // CSurface::Uninitialise 0x009F2E20, before the base class ends
extern "C" void __fastcall RowSurfaceSlot(void*) { }                 // slot 0 of CSurface, where an object only declares it
extern "C" void* __fastcall RowConstructor(void* self);
#pragma comment(linker, "/alternatename:?Uninitialise@CSurface@@QAEXXZ=@RowSurfaceEnded@4")
#pragma comment(linker, "/alternatename:?v00@CSurface@@UAEXXZ=@RowSurfaceSlot@4")
#pragma comment(linker, "/alternatename:@RowConstructor@4=??0CRenderTarget@@QAE@XZ")
namespace row_object {
static bool RowIsRight()
{
    for (int i = 0; i < 4; ++i) {
        unsigned char memory[0x30]; memset(memory, 0xCD, sizeof memory); void** words = (void**)memory; g_base_made = 0;
        if (RowConstructor(memory) != memory || g_base_made != 1 || words[2] || words[3] || words[6] || words[7]) return Wrong("the constructor", i);
        if (words[1] != words[5] || words[4] != (void*)0xCDCDCDCD || words[8] != (void*)0xCDCDCDCD || words[9] != (void*)0xCDCDCDCD) return Wrong("the constructor wrote other places", i);
        g_surfaces = g_base_ended = g_freed = 0; g_last_freed = 0;
        if (EndBySlotZero(memory, i) != memory) return Wrong("slot 0 does not return the object", i);
        if (g_surfaces != 2 || g_surface[0] != memory + 0x14 || g_surface[1] != memory + 4) return Wrong("the two surfaces were not given back, the second first", i);
        if (g_base_ended != 1) return Wrong("the base class was not ended once", i);
        if (g_freed != (i & 1) || (g_freed && g_last_freed != memory)) return Wrong("the wrong memory was given back", i);
        RowConstructor(memory); g_surfaces = g_base_ended = g_freed = 0;                                                         // one surface, by its own table
        if (EndBySlotZero(memory + 4, i) != memory + 4 || g_surfaces != 1 || g_surface[0] != memory + 4 || g_base_ended || g_freed != (i & 1) || (g_freed && g_last_freed != memory + 4)) return Wrong("the end of one surface", i);
    }
    return true;
}
}
