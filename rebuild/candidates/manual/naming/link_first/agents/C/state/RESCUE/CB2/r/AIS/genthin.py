# genthin.py KIT CLASSKIND|ROW.. : constructor rows as thin rows of the class's Alloc row
import json,re,sys
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/AIS/'); import gen2 as G
CG=json.load(open(G.A+'cg.json'))
def cls_of(a):
    t,hd,m=G.parts(a)
    if m: return m.group(2),t,hd,m
    x=re.search(r'^// Leaf: \?\?0(\w+)@@QAE@XZ',t,re.M); return (x.group(1) if x else None),t,hd,m
def thin(kit,a,parent=None,ptxt=None):
    c,t,hd,m=cls_of(a); d=G.D.get(c); p=parent or d[0]
    hd=[x for x in hd if not x.startswith('// Leaf:') and not re.match(r'//\s*(Header debt|Model: local|Shape: user default ctor)',x)]; hd.insert(1,'// Leaf: ??0%s@@QAE@XZ'%c)
    own=G.F[p][len('rebuild/'):]
    hd.append('// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of %s::Alloc 0x%s writes it, together with\n//   the class table, so this row includes that file and has no code of its own.'%(c,p.upper()) if not ptxt else ptxt)
    open(G.L+'r/%s/e/%s.cpp'%(kit,a),'w').write('\n'.join(hd)+'\n#include "../%s"\n'%own); return c
if __name__=='__main__':
    for a in sys.argv[2:]: print(a,thin(sys.argv[1],a))
