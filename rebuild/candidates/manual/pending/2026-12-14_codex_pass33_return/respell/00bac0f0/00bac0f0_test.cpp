#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <string.h>
struct SortSpies;
#define private private: friend struct SortSpies; private
#define FABLE_RETAIL_REPEATED_ZSPRITE_SORT_LIST_PASS32
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_ENDTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_SURFACEUSE
#define FABLE_RETAIL_CMATRIX3X4_TRANSPOSE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_TYPED_PASS26
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_TYPED_PASS26
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#include "engine/CEngineLightingManager.h"
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"
#include "engine/C3DVector.h"
#include "engine/CMatrix3x4.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CGPUScratchBufferTextureManager.h"

#undef private
template <class T> union Storage { double alignment; unsigned char bytes[sizeof(T)]; };
typedef CEngineInternalPrimitiveRepeatedZSprite Sprite;
typedef CEnginePrimitiveManagerRepeatedZSprites Manager;
static Storage<Manager> manager_bytes;
static Storage<Sprite> sprites[4];
static Storage<CEngineResourceManager> resources;
static Storage<CEngineLightingManager> lighting;
static int mesh_keys[2], surfaces[2];
static Sprite* entries[4];
static Sprite* rendered[4];
static int count, seen, phase, failures, cases;

namespace NEngineInternal {
    CEngineResourceManager* GPResourceManager = reinterpret_cast<CEngineResourceManager*>(resources.bytes);
    CEngineLightingManager* GPLightingManager = reinterpret_cast<CEngineLightingManager*>(lighting.bytes);
}
static Manager& subject() { return *reinterpret_cast<Manager*>(manager_bytes.bytes); }
static void check(bool ok) { if (!ok) ++failures; }
#ifndef FABLE_TEST_WITH_SCRATCH
inline CTexture* CGPUScratchBufferTextureManager::StartTextureUse(long handle) {
    check(this == &NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager());
    check(phase++ == 0 && handle == 37);
    return reinterpret_cast<CTexture*>(&surfaces[0]);
}
inline CSurface* CGPUScratchBufferTextureManager::StartSurfaceUse(long handle) {
    check(phase++ == 1 && handle == 91);
    check(subject().BillboardTexture.Texture == reinterpret_cast<CTexture*>(&surfaces[0]));
    return reinterpret_cast<CSurface*>(&surfaces[1]);
}
#else
// The two linked accessors consume the entry pointers in the resource manager.
static void prepareScratch() {
    struct Entry { int type; CTexture* texture; CSurface* surface; unsigned char remaining[32]; };
    static Entry pool[92];
    Entry* homes[3]={pool,pool+92,pool+92};
    check(sizeof(Entry)==44);
    pool[37].texture=reinterpret_cast<CTexture*>(&surfaces[0]);
    pool[91].surface=reinterpret_cast<CSurface*>(&surfaces[1]);
    unsigned char* base=reinterpret_cast<unsigned char*>(&NEngineInternal::GPResourceManager->GetGPUScratchBufferTextureManager());
    memcpy(base+sizeof(void*),homes,sizeof(homes));
    phase=2;
}
#endif
inline void Manager::RenderFromSortList(Sprite& sprite) {
    check(BillboardTexture.Texture==reinterpret_cast<CTexture*>(&surfaces[0]));
    check(this == &subject() && phase == 2 && seen < count);
    check(BillboardTexture.ZBuffer == reinterpret_cast<CSurface*>(&surfaces[1]));
    if (seen < 4) rendered[seen++] = &sprite;
}
inline void CGPUScratchBufferTextureManager::EndTextureUse(long handle) {
    check(phase++ == 2 && handle == 37 && seen == count);
    check(subject().CurrentRenderedMesh == 0 && subject().PrimitiveSortList.size() == 0);
}
inline void CGPUScratchBufferTextureManager::EndSurfaceUse(long handle) {
    check(phase++ == 3 && handle == 91 && subject().BillboardTexture.Texture == 0);
}
namespace std {
template<> inline void vector<Sprite*>::_M_fill_insert(iterator, size_type n, Sprite* const&) {
    check(count == 0 && n == 0);
}
}
static void exercise(int length, unsigned arrangement, unsigned lights) {
    count=length; seen=phase=0; ++cases;
    memset(manager_bytes.bytes, 0, sizeof(manager_bytes.bytes));
    memset(lighting.bytes, 0, sizeof(lighting.bytes));
    Manager& manager=subject();
    manager.BillboardTextureHandle=37; manager.ZBufferTextureHandle=91;
    manager.CurrentRenderedMesh=reinterpret_cast<C3DMeshInfo*>(&mesh_keys[0]);
    // STLport's three pointer homes, backed by fixture-owned storage.
    Sprite*** homes=reinterpret_cast<Sprite***>(&manager.PrimitiveSortList);
    homes[0]=entries; homes[1]=entries+length; homes[2]=entries+4;
    for (int i=0; i<length; ++i) {
        entries[i]=reinterpret_cast<Sprite*>(sprites[i].bytes);
        entries[i]->Mesh=reinterpret_cast<C3DMeshInfo*>(&mesh_keys[arrangement & 1]);
        entries[i]->MinDistance=(arrangement & 2) ? 3.0f : -1.0f;
        arrangement >>= 2;
    }
    lighting.bytes[0xce]=(lights & 1) != 0;
    lighting.bytes[0xe0]=(lights & 2) ? 17 : 0;
    *reinterpret_cast<long*>(lighting.bytes+0xe8)=(lights & 4) ? 19 : 0;
#ifdef FABLE_TEST_WITH_SCRATCH
    prepareScratch();
#endif
    manager.Manager::RenderNonsortedPrimitives();
    check(phase==4 && seen==length && manager.BillboardTexture.ZBuffer==0);
    check(homes[0]==entries && homes[1]==entries && homes[2]==entries+4);
    check(lighting.bytes[0xce]==0 && *reinterpret_cast<long*>(lighting.bytes+0xe8)==0);
    check(lighting.bytes[0xe0]==0 && lighting.bytes[0xe1]==0 && lighting.bytes[0xe2]==0);
    const unsigned expected_flags=(lights & 2) ? 15u : ((lights & 1) ? 1u : 0u) | ((lights & 4) ? 2u : 0u);
    check(*reinterpret_cast<unsigned long*>(lighting.bytes+0xe4)==expected_flags);
    unsigned used=0;
    for (int j=0; j<seen; ++j) {
        int k=0;
        while (k<length && rendered[j]!=reinterpret_cast<Sprite*>(sprites[k].bytes)) ++k;
        check(k<length && !(used & (1u<<k))); used |= 1u<<k;
        if (j) {
            Sprite* a=rendered[j-1]; Sprite* b=rendered[j];
            check(a->Mesh<b->Mesh || (a->Mesh==b->Mesh && a->MinDistance<=b->MinDistance));
        }
    }
}
struct SortSpies {
    template<class T> static void present(T member) { check(member!=0); }
    static void checkBindings() {
        present(&CGPUScratchBufferTextureManager::StartTextureUse);
        present(&CGPUScratchBufferTextureManager::StartSurfaceUse);
        present(&CGPUScratchBufferTextureManager::EndTextureUse);
        present(&CGPUScratchBufferTextureManager::EndSurfaceUse);
        present(&Manager::RenderFromSortList);
        present(&std::vector<Sprite*>::_M_fill_insert);
    }
};
int main() {
    SortSpies::checkBindings();
    for (int length=0; length<=4; ++length)
        for (unsigned key=0; key<(1u<<(2*length)); ++key)
            for (unsigned lights=0; lights<8; ++lights) exercise(length,key,lights);
    printf("%d cases, %d failures\n",cases,failures);
    if (failures) return 1;
    puts("00bac0f0_TEST PASS");
    return 0;
}
