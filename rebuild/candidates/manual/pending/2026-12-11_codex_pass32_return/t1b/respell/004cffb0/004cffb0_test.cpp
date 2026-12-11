#include <stdio.h>
#include <stdlib.h>
extern "C" void __fastcall destroyBase(void**,void*);
#pragma comment(linker,"/alternatename:@destroyBase@8=??1?$_Rb_tree_base@KV?$allocator@K@std@@@std@@QAE@XZ")
int main() {
    void* storage=0;
    destroyBase(&storage,0);
    for(int i=1;i<=128;++i) {
        storage=malloc(i); if(!storage) return 2;
        destroyBase(&storage,0);
    }
    puts("004CFFB0 PASS (null header and 128 allocations)");
    return 0;
}
