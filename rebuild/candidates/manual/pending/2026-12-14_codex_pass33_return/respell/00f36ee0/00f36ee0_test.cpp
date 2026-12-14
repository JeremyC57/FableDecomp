#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
struct ScratchTest;
#define private private: friend struct ScratchTest; private
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_GPU_SCRATCH_RESOURCES_PASS29
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_STARTTEXTUREUSE
#define FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_SURFACEUSE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SHADOW_BUFFERS_PASS27
#include "engine/CGPUScratchBufferTextureManager.h"
#undef private
struct ScratchTest {
    static int run() {
        typedef CGPUScratchBufferTextureManager Manager;
        typedef Manager::CResourceEntry Entry;
        static double object[(sizeof(Manager)+7)/8], storage[(257*sizeof(Entry)+7)/8];
        static int identifiers[514];
        Manager* manager=reinterpret_cast<Manager*>(object);
        Entry* pool=reinterpret_cast<Entry*>(storage);
        Entry** homes=reinterpret_cast<Entry**>(&manager->Resources);
        homes[0]=pool; homes[1]=pool+257; homes[2]=pool+257;
        if (sizeof(Entry)!=44) return 1;
        for (int i=0;i<257;++i) {
            pool[i].Texture=i%3 ? reinterpret_cast<CTexture*>(&identifiers[2*i]) : 0;
            pool[i].Surface=i%5 ? reinterpret_cast<CSurface*>(&identifiers[2*i+1]) : 0;
        }
        for (int j=0;j<8224;++j) {
            long index=j*103 % 257;
            if (manager->StartTextureUse(index)!=pool[index].Texture) return 2;
        }
        if (homes[0]!=pool || homes[1]!=pool+257 || homes[2]!=pool+257) return 3;
        puts("8224 scratch resource lookups\n00f36ee0_TEST PASS");
        return 0;
    }
};
int main() { return ScratchTest::run(); }
