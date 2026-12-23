import glob
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def edit(p,*L):
    t=open(p).read()
    for a,b in L: assert t.count(a)==1,(p,a[:60],t.count(a)); t=t.replace(a,b)
    open(p,'w').write(t)
edit(row('00c33120'),('''struct CVtable_012b5860 {
    virtual ~CVtable_012b5860();                       // 0x00C3C5C0
};
''','''// The base is the CCodaObject of the GameCODA SDK (engine/CCodaObject.h), as in the row of 0x00C3C5C0: its operator delete is CodaFree
// 0x00C3C370, which the scalar deleting destructor 0x00C33170 calls.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#include "engine/CCodaObject.h"

class CVtable_012b5860 : public CCodaObject {
public:
    virtual ~CVtable_012b5860();                       // 0x00C3C5C0
};
'''))
