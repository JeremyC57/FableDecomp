// Behaviour test for 0x00BF38F0 CEngineLandscapePatch::Clear(), linked with the row object.
#include <cstdio>
#include <cstring>
static char g_log[64]; static unsigned char g_patch[0x48]; static long g_renderer[0x6c0 / 4], g_manager; static unsigned short g_ids;
static void Log(const char* what, char name) { char t[8]; std::sprintf(t, "%s%c ", what, name); std::strcat(g_log, t); }
struct SOwned { virtual void* Delete(unsigned flags) { Log(flags == 1 ? "D" : "?", Name); return this; } char Name; };   // slot 0: the scalar deleting destructor
struct SMesh : SOwned { long Rest[13]; SMesh* Next; };                        // Next +0x3C
class CLandscapeLayerMesh { public: void DeleteForegroundVertexBuffer(); };
void CLandscapeLayerMesh::DeleteForegroundVertexBuffer() { Log("V", ((SMesh*)this)->Name); }                                                // stubs: 0x00BFDD40,
class CEngineLandscapeMemoryManager { public: void FreeVirtual(void* data); };
void CEngineLandscapeMemoryManager::FreeVirtual(void* data) { Log("F", this == (void*)&g_manager && data == &g_ids ? '+' : '?'); }          // 0x00BD9B90,
template <class T> class CCountedPointer;
class CBankFileAsyncData { public: static void __fastcall DiscardAsyncData(CCountedPointer<CBankFileAsyncData>& data); };
void __fastcall CBankFileAsyncData::DiscardAsyncData(CCountedPointer<CBankFileAsyncData>& data) { Log("A", (void*)&data == g_patch + 0x40 ? '+' : '?'); }   // 0x009D68A0
class CEngineLandscapeRenderer; namespace NEngineInternal { CEngineLandscapeRenderer* GPLandscapeRenderer = (CEngineLandscapeRenderer*)g_renderer; }
class CEngineLandscapePatch { public: void Clear(); };                        // the row
static bool Run(SMesh* mesh, bool ids, SOwned* water, unsigned char flags, const char* log, unsigned char after)
{
    unsigned char want[0x48]; std::memset(g_patch, 0x55, sizeof g_patch); *(void**)(g_patch + 8) = mesh; *(void**)(g_patch + 0xc) = ids ? &g_ids : 0; *(void**)(g_patch + 0x14) = water; g_patch[0x3c] = flags;
    std::memcpy(want, g_patch, sizeof want); *(long*)(want + 8) = *(long*)(want + 0xc) = *(long*)(want + 0x14) = 0; want[0x3c] = after; g_log[0] = 0;
    ((CEngineLandscapePatch*)g_patch)->Clear();
    return std::strcmp(g_log, log) == 0 && std::memcmp(g_patch, want, sizeof want) == 0;
}

int main()
{
    SMesh a, b, c; a.Name = 'a'; b.Name = 'b'; c.Name = 'c'; a.Next = &b; b.Next = &c; c.Next = 0; SOwned water; water.Name = 'w'; g_renderer[0x6b0 / 4] = (long)&g_manager;
    bool ok = (char*)&a.Next - (char*)&a == 0x3c;
    ok &= Run(&a, true, &water, 0xff, "Va Vb Vc Da F+ A+ Dw ", 0xf8);
    ok &= Run(&b, false, 0, 0xfd, "Db A+ ", 0xf8);                            // the bit for the vertex buffers is clear: they are left alone
    ok &= Run(0, true, 0, 0xff, "F+ A+ ", 0xf8);
    ok &= Run(0, false, &water, 0xfd, "A+ Dw ", 0xfd);                        // nothing to delete: the bits stay
    std::printf(ok ? "00bf38f0_TEST PASS\n" : "00bf38f0_TEST FAIL\n");
    return ok ? 0 : 1;
}
