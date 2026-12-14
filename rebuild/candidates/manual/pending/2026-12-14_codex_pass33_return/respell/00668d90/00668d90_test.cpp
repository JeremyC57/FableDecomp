#include <stdio.h>
class CCreatureActionBase;
template<class T> class CCountedPointer {
public:
    void Reset(T*);
    T* Data;
    unsigned long* Info;
};
static int destroyed;
struct ActionFixture {
    virtual ~ActionFixture() { ++destroyed; }
};
int main() {
    typedef CCountedPointer<CCreatureActionBase> Pointer;
    for (int i=0; i<1024; ++i) {
        Pointer p={0,0};
        p.Reset(0);
        if (p.Data || p.Info) return 1;
        destroyed=0;
        CCreatureActionBase* item=reinterpret_cast<CCreatureActionBase*>(new ActionFixture);
        p.Reset(item);
        if (p.Data!=item || !p.Info || *p.Info!=1) return 2;
        Pointer q=p;
        ++*p.Info;
        p.Reset(reinterpret_cast<CCreatureActionBase*>(new ActionFixture));
        if (destroyed || *q.Info!=1 || !p.Data || p.Data==item) return 3;
        p.Reset(0);
        if (destroyed!=1 || p.Data || p.Info) return 4;
        q.Reset(0);
        if (destroyed!=2 || q.Data || q.Info) return 5;
    }
    puts("00668d90_TEST PASS");
    return 0;
}
