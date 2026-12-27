// Behaviour test for 0x00709B10 CEnginePrimitiveMorphedAnimatingMesh::~CEnginePrimitiveMorphedAnimatingMesh(). It links the row's own object; the members' destructors are stand-ins.
// Expected from Fable.exe: the set of names at +0xa8 is emptied when it has nodes, and its header is freed; the decals +0x9c, the morphs +0x90, the definition +0x80 (one reference given
// back, deleted when it was the last), the animation +0x6c, the orientation +0x38 and the position +0x1c follow in this order.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY           // _M_erase of set<CCharString> stays a call: 0x004ABA70
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CEngineTextureMorph.h"
#include "engine/CEngineTextureDecal.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
struct __declspec(novtable) C3DPositionInterpolator : CBaseClass {       // +0x1c, 0x1c bytes
    unsigned char _data[0x18];
};
struct __declspec(novtable) C3DOrientationInterpolator : CBaseClass {    // +0x38, 0x34 bytes
    unsigned char _data[0x30];
};
class C3DAnimationInterpolator { public:               // +0x6c, 0x14 bytes
    unsigned char _data[0x10];                  // +0x04 (NF311: the vptr is +0x00)
    virtual ~C3DAnimationInterpolator();        // 0x004C2E90 (UAE, Ego_r.pdb + FableWin.pdb)
};
struct CCountedDef {
    virtual void v00();
    virtual void Destroy();                     // slot 1 (+0x04)
    long RefCount;                              // +0x04
    void ReleaseTemporary() { if (--RefCount == 0) Destroy(); }
};
struct CDefPointer {
    CCountedDef* Data;
    ~CDefPointer()
    {
        if (Data) {
            Data->ReleaseTemporary();
            Data = 0;
        }
    }
};
struct CEnginePrimitiveAnimatingMesh {
    unsigned char _pad00[0x1c];
    C3DPositionInterpolator PositionInterpolator;       // +0x1c
    C3DOrientationInterpolator OrientationInterpolator; // +0x38
    C3DAnimationInterpolator AnimationInterpolator;     // +0x6c
    CDefPointer PDef;                                   // +0x80
    unsigned char _pad84[0x90 - 0x84];
};
struct CEnginePrimitiveMorphedAnimatingMesh : CEnginePrimitiveAnimatingMesh {
    std::vector<CEngineTextureMorph> TextureMorphs;                  // +0x90
    std::vector<CEngineTextureDecal> TextureDecals;                  // +0x9c, Ego_r.pdb; ~vector 0x007099E0
    std::set<CCharString> HiddenMaterialNames;          // +0xa8, 12 bytes (Ego_r.pdb); _M_erase 0x004ABA70
    ~CEnginePrimitiveMorphedAnimatingMesh();
};
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
// True while the block is allocated: the process heap knows a freed block no more.
extern "C" __declspec(dllimport) int __stdcall HeapValidate(void* heap, unsigned long flags, const void* block);
static bool Allocated(void* block) { return HeapValidate((void*)_get_heap_handle(), 0, block) != 0; }
static unsigned char g_mesh[0xb0]; static char g_log[256];
static void Log(const char* what, const void* where) { sprintf(g_log + strlen(g_log), "%s%x ", what, (unsigned)((const char*)where - (char*)g_mesh)); }
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { Log("base", this); }
C3DAnimationInterpolator::~C3DAnimationInterpolator() { Log("animation", this); }
template<> std::vector<CEngineTextureMorph>::~vector() { Log("morphs", this); }
template<> std::vector<CEngineTextureDecal>::~vector() { Log("decals", this); }
template<> void std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCharString>, std::allocator<CCharString> >::_M_erase(std::_Rb_tree_node<CCharString>* root)
{
    CHECK((void*)root == (void*)0x1234 && Allocated(_M_header._M_data)); Log("erase", this);
}
static CCountedDef* g_released; void CCountedDef::v00() { }
void CCountedDef::Destroy() { g_released = this; strcat(g_log, "definition "); }
static const char* Run(unsigned long names, bool hasDefinition, long references)
{
    CCountedDef def; def.RefCount = references; memset(g_log, 0, sizeof g_log); g_released = 0;
    std::_Rb_tree_node_base* header = (std::_Rb_tree_node_base*)malloc(sizeof(std::_Rb_tree_node<CCharString>)); header->_M_parent = (std::_Rb_tree_node_base*)0x1234;
    At<void*>(g_mesh, 0xa8) = header; At<unsigned long>(g_mesh, 0xac) = names; At<CCountedDef*>(g_mesh, 0x80) = hasDefinition ? &def : 0;
    ((CEnginePrimitiveMorphedAnimatingMesh*)g_mesh)->~CEnginePrimitiveMorphedAnimatingMesh();
    CHECK(!Allocated(header) && At<unsigned long>(g_mesh, 0xac) == 0 && At<void*>(g_mesh, 0x80) == 0);
    CHECK(def.RefCount == references - (hasDefinition ? 1 : 0) && (g_released != 0) == (hasDefinition && references == 1) && (g_released == 0 || g_released == &def));
    if (g_fails) printf("log %s\n", g_log);
    return g_log;
}
int main()
{
    CHECK(strcmp(Run(3, true, 1), "erasea8 decals9c morphs90 definition animation6c base38 base1c ") == 0);
    CHECK(strcmp(Run(0, true, 2), "decals9c morphs90 animation6c base38 base1c ") == 0);
    CHECK(strcmp(Run(1, false, 0), "erasea8 decals9c morphs90 animation6c base38 base1c ") == 0);
    At<void*>(g_mesh, 0xa8) = 0; At<unsigned long>(g_mesh, 0xac) = 0; memset(g_log, 0, sizeof g_log);                    // no header: nothing to free
    ((CEnginePrimitiveMorphedAnimatingMesh*)g_mesh)->~CEnginePrimitiveMorphedAnimatingMesh();
    CHECK(strcmp(g_log, "decals9c morphs90 animation6c base38 base1c ") == 0);
    if (g_fails) return 1;
    printf("00709b10_TEST PASS\n");
    return 0;
}
