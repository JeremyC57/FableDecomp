// Behaviour test for 0x00B2C4E0: CEngineSurfaceCompositionManager::AddCustomMorphTexture(CTexture& texture, const CCharString& name) -- opens the bank of custom textures for update, adds an entry for the name when there is none, and writes the texture into it with sides that are powers of two within the limits
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define private private: friend struct Access; private
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICDATABANK_ORIGINAL_METHODS_PASS22
#define FABLE_RETAIL_CGRAPHICDATABANK_GETPTEXTUREMANAGER_INLINE
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_ADDCUSTOMMORPHTEXTURE
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_GETGRAPHICBANK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILE_ENTRIES
#define FABLE_RETAIL_CBANKFILE_EDITOR_ENTRY_UPDATE
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CGRAPHICBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_GFGETTOPBIT_FORCEINLINE
#define FABLE_RETAIL_GFGETNEXTPOWEROFTWO_FORCEINLINE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CGRAPHICDATABANK_DELAYS_PASS23
#define FABLE_RETAIL_CTEXTURE_EXTENTS_INLINE
#define FABLE_RETAIL_CTEXTURE_GENERATEMIPMAPS
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CSURFACE_COPYFROMSURFACE
#include "engine/CEngineSurfaceCompositionManager.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGraphicBankStateBlock.h"
#include "engine/C2DExtentsI.h"
#include "engine/GFGetNextPowerOfTwo.h"
#include "engine/CTexture.h"
#include "engine/CSurface.h"
#include "engine/CDateAndTime.h"
#undef private
namespace NEngineInternal { extern CEngineResourceManager* GPResourceManager; }

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
static char g_want[4096]; static void Want(const char* what, int offset) { if (offset < 0) strcat(g_want, what); else sprintf(g_want + strlen(g_want), "%s%x ", what, offset); }   // the expected notes
static void CheckWant(int line) { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", line, g_log, g_want); } g_log[0] = g_want[0] = 0; }
struct Case { long width, height, format, min, max, wide, high; unsigned long size, found; };
static const Case* g_case; static bool g_added; static unsigned long g_create; static int g_surfaces;         // surfaces that still need Uninitialise; the stand-in of GetSurfaceLevel makes two
 static const void* g_state; static const void* g_texture;
static long Width() { return g_case->width; } static long Height() { return g_case->height; } static long Format() { return g_case->format; } static long Wide() { return g_case->wide; } static long High() { return g_case->high; }
static unsigned long Found() { return !g_added ? 0 : g_case->found ? g_case->found : 9; }
// Stand-ins.
static const char* g_text;
CCharString::CCharString(const char* text, long) : PStringData(0) { g_text = text; }
CCharString::~CCharString() { }
void CBankFile::AddEntry(const CCharString& symbol, unsigned long type, const CCharString& file, CCountedPointer<CBankStateBlock> state) { CHECK((char*)this == g_obj + 0x6A4 && (void*)&symbol == g_blob + 0x390 && type == 0 && g_text != 0 && g_text[0] == 0 && *(const void**)&state == g_state && **(long**)((void**)&state + 1) == 2); g_added = true; strcat(g_log, "Entry "); }
void CBankFile::BeginUpdateEntries() { CHECK((char*)this == g_obj + 0x6A4); strcat(g_log, "Begin "); }
void CSurface::CopyFromSurface(const C2DBoxI* to, const CSurface& source, const C2DBoxI* from, unsigned long filter) { CHECK(to == 0 && from == 0 && filter == 0xFFFFFFFF && At<int>(this, 4) == 1 && At<int>((void*)&source, 4) == 2); strcat(g_log, "Copy "); }
unsigned long CGraphicBankStateBlock::CreateCRC() { Log("CGraphicBankStateBlock::CreateCRC", this); return 0; }
void CBankFile::EndUpdateEntries() { CHECK((char*)this == g_obj + 0x6A4); strcat(g_log, "End "); }
unsigned long CBankFile::FindIndexBySymbol(const CCharString& symbol) const { CHECK((char*)this == g_obj + 0x6A4 && (void*)&symbol == g_blob + 0x390); strcat(g_log, "Find "); return Found(); }
extern const CD3DFormatInfo GD3DFormats[] = { { (_D3DFORMAT)0, PF_TYPE_RGBA, 24, 0 }, { (_D3DFORMAT)0, PF_TYPE_RGBA, 32, 8 }, { (_D3DFORMAT)0, PF_TYPE_RGBA, 16, 1 } };      // no alpha, 8 bits, 1 bit
CEngineResourceManager* NEngineInternal::GPResourceManager;
void CTexture::GenerateMipmaps(unsigned long filter, unsigned long levels) { CHECK(this == g_texture && filter == 5 && levels == 0); strcat(g_log, "Mipmaps "); }
void CGraphicBankStateBlock::GetDefault(CBankStateBlock& block) { CHECK(&block == this); g_state = this; for (int k = 4; k < 0x3C; k += 4) CHECK(At<int>(this, k) == -1); strcat(g_log, "Default "); }
C2DExtentsI CTexture::GetDimensions(unsigned long level) const { CHECK((void*)this == g_blob + 0x380 && level == 0); return C2DExtentsI(Width(), Height()); }
CPixelFormat CTexture::GetPixelFormat() const { CHECK((void*)this == g_blob + 0x380); CPixelFormat format; *(long*)&format = Format(); return format; }
CSurface CTexture::GetSurfaceLevel(long level) const { CHECK(level == 0 && ((void*)this == g_blob + 0x380 || this == g_texture)); strcat(g_log, "Level "); g_surfaces += 2; CSurface surface; At<int>(&surface, 4) = this == g_texture ? 1 : 2; return surface; }
bool CTexture::Initialise(const C2DExtentsI& size, long levels, const CPixelFormat& format, unsigned long usage, ESurfacePool pool, bool a, bool b) { CHECK(size.X == Wide() && size.Y == High() && levels == -1 && *(const long*)&format == (Format() ? 21 : 20) && usage == 0 && pool == SURFACE_POOL_MANAGED && !a && !b && At<int>(this, 0) == 0 && At<int>(this, 4) == 0); g_texture = this; strcat(g_log, "Texture "); return true; }
void CGraphicBankStateBlock::Set(CBankStateBlock const *) { Log("CGraphicBankStateBlock::Set", this); }
void CGraphicDataBank::SetTextureManager(const CCountedPointer<CTextureManager>& manager) { CHECK((char*)this == g_obj + 0x6A4 && *(void* const*)&manager == g_blob + 0x300 && **(long* const*)((void* const*)&manager + 1) == 2); strcat(g_log, "Manager "); }
void CSurface::Uninitialise() { --g_surfaces; }
void CTexture::Uninitialise() { CHECK(this == g_texture); }
void CEngineSurfaceCompositionManager::WriteTextureToBank(CTexture& texture, CGraphicDataBank& bank, unsigned long index, bool alpha) { CHECK((char*)this == g_obj && &texture == g_texture && (char*)&bank == g_obj + 0x6A4 && index == Found() && alpha == (Format() != 0)); strcat(g_log, "Write "); }

// The bank of custom textures as the function uses it: slots 3, 4 and 5 of its class table.
class Bank {
public:
    virtual void Slot0() { CHECK(false); } virtual void Slot1() { CHECK(false); } virtual void Slot2() { CHECK(false); }
    virtual bool OpenFileReadOnly(void* name, unsigned long flags) { CHECK(name == g_obj + 0x9B8 && flags == 0x48); strcat(g_log, "ReadOnly "); return true; }
    virtual void OpenFileReadWrite(void* name, unsigned long create, unsigned long flags) { CHECK(name == g_obj + 0x9B8 && create == g_create && flags == 0x1000); strcat(g_log, "ReadWrite "); }
    virtual void Close() { CHECK((char*)this == g_obj + 0x6A4); strcat(g_log, "Close "); }
};
static void Test()
{
    static const Case cases[] = { { 100, 33, 0, 32, 1024, 128, 64, 5, 7 }, { 128, 64, 1, 32, 1024, 128, 64, 0, 0 }, { 1, 0, 2, 32, 1024, 32, 32, 5, 0 }, { 2049, 1025, 0, 32, 1024, 1024, 1024, 5, 7 }, { 65537, 257, 1, 16, 1 << 20, 131072, 512, 1, 7 } };
    static double memory[0x10E0 / 8]; static void* manager[0x960 / 4]; for (int i = 0; i < 5; ++i) {
        const Case& c = cases[i]; char* own = (char*)memory; memset(own, 0, sizeof memory); new (own + 0x6A4) Bank; g_obj = own; g_log[0] = 0; g_case = &c; g_create = c.size == 0; g_added = c.found != 0;
        At<unsigned long>(own, 0x6A8) = c.size; At<long>(own, 0xFB0) = 20; At<long>(own, 0xFB4) = 21; At<long>(own, 0x10C8) = c.max; At<long>(own, 0x10CC) = c.min;
        NEngineInternal::GPResourceManager = (CEngineResourceManager*)manager; At<void*>(manager, 0x954) = g_blob; At<void*>(g_blob, 0x280) = g_blob + 0x300; long* held = (long*)Info(1); At<void*>(g_blob, 0x284) = held;
        unsigned long index = ((CEngineSurfaceCompositionManager*)own)->AddCustomMorphTexture(*(CTexture*)(g_blob + 0x380), *(const CCharString*)(g_blob + 0x390)); CHECK(index == (0x80000000 | (c.found ? c.found : 9)) && held[0] == 1);
        Want(c.found ? "Close ReadWrite Begin Find " : "Close ReadWrite Begin Find Default Entry ", -1); if (!c.found) Want("Find delete delete ", -1); Want("Texture Level Level Copy Mipmaps Write End Close ReadOnly Manager ", -1); CheckWant(__LINE__); CHECK(g_surfaces == 0);
    }
}

int main()
{
    Test();
    printf(g_fails ? "00b2c4e0_TEST FAIL\n" : "00b2c4e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
