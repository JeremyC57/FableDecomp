exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth3.py').read().split("put('009e43b0'")[0])
t=src=open(glob.glob('rebuild/src/compiled/*/*/*_009b02e0.cpp')[0]).read()
def r(a,b):
    global t; assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
r('''class CResourceList { public:                                        // the manager's base (0x40 bytes with the vptr)
    virtual void v00();
''','''#include "engine/CFailedAllocationHandler.h"
class CResourceList : public CFailedAllocationHandler { public:       // the manager's base (0x40 bytes with the vptr)
    virtual bool HandleFailedAllocation(unsigned long);       // slot 1, 0x009FC540
''')
r('    ~CResourceList();                                         // 0x009FC5C0','    virtual ~CResourceList();                                 // 0x009FC5C0')
r('''public:
    ~CDefinitionManager();
};''','''public:
    virtual ~CDefinitionManager();
    virtual void InitAndCompile() = 0;                                // slot 2
};''')
L=t.split('\n')
for n,l in enumerate(L):
    if l.startswith('// Leaf:'): L[n]='// Leaf: ??1CDefinitionManager@@UAE@XZ'
if '// Leaf: ??1CDefinitionManager@@UAE@XZ' not in L: L.insert(1,'// Leaf: ??1CDefinitionManager@@UAE@XZ')
open(K+'src/009b02e0.cpp','w').write('\n'.join(L))
open(K+'src/009b9270.cpp','w').write('''// CDefinitionManager's deleting destructor: slot 0 of the class table 0x0129B28C.
// Leaf: ??_GCDefinitionManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B9270, length 30 bytes (+ int3 padding).
// Evidence: Ego_r.pdb and FableWin.pdb; it calls ~CDefinitionManager 0x009B02E0.
// Thin row: the function stands in the unit of 0x009B02E0, which writes the class table; no code of its own here.
#include "../src/compiled/%s"
'''%glob.glob('rebuild/src/compiled/*/*/*_009b02e0.cpp')[0][len('rebuild/src/compiled/'):])
