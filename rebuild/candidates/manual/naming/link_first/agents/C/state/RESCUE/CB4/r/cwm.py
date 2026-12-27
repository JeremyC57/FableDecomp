import re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; h=open('rebuild/include/engine/CWorldMap.h').read().split('\n')
v=[x.strip() for x in h[89:138] if x.strip().startswith('virtual ')]; assert len(v)==11+30,len(v)
i=[k for k,x in enumerate(v) if 'LoadScriptBrushesFromFile' in x][0]
P=['    // Both class tables with every slot, in the order of the PDB class record (engine/CWorldMap.h): 0x01244AEC (31 slots) and 0x01244AB4 (12 slots).']+['    '+x for x in v[:i]]+['protected:']+['    '+x for x in v[i:]]+['public:']
FW='''class CAFile; class CASuspendableProcess; class CMap; class C2DCoordI; class CDrawMapInfo;
namespace std { template <class _Key, class _Compare, class _Alloc> class set; }
'''
for r,src in (('005066e0','C_MAPCTOR_1'),('0051cdf0','C_MAPCTOR_1'),('00506940','C_ALLOC_1')):
    t=open(L+f'in/{src}/src/{r}.cpp').read()
    if 'Both class tables with every slot' in t: continue
    if r!='00506940':
        o='''class CIDrawWorldMap {
public:
    CIDrawWorldMap() { }
    virtual ~CIDrawWorldMap() { }
};
'''; assert o in t
        t=t.replace(o,'#define FABLE_RETAIL_CIDRAWWORLDMAP_INLINE_DTOR\n#include "engine/CIDrawWorldMap.h"\n')
        d='    virtual ~CWorldMap();                               // 0x00506940\n'
    else:
        d='    ~CWorldMap();\n'; FW=FW+''
    assert t.count(d)==1
    t=t.replace(d,d+'\n'.join(P)+'\n')
    k=t.index('class CWorldMap : public'); t=t[:k]+(FW if r!='00506940' else FW+'class C3DVector; class C2DBoxI; class CCharString; class CAFile;\nnamespace std { template <class _Tp> struct less; }\n')+t[k:]
    open(L+f'in/C_MAPCTOR_1/src/{r}.cpp','w').write(t)
