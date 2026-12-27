"""comm.py [write]: comment block of every draft row, made from evidence: own.out length, Fable.exe's class tables, both PDB name lists, the object's own references"""
import os,sys,re,struct,glob
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
from neqx import read
t,u=bind(); D=os.environ['L']+'/v12/sh/'; G=os.environ['S']+'/wt_coord/ghidra_out/'
N=dict(l.rstrip('\n').split('\t')[:2] for l in open(D+'names.tsv'))
for a in open(D+'drafts.lst').read().split():
    m=re.search(r'^// Leaf: *(\S+)',open(D+'src/'+a+'.cpp',encoding='latin-1').read(),re.M)
    if m: assert N.setdefault(a,m[1])==m[1],(a,N[a],m[1])
P={}
for nm,f in (('Ego_r','egor_pdb_names.tsv'),('FableWin','fablewin_pdb_names.tsv')):
    P[nm]={l.rstrip('\n').split('\t')[1] for l in open(G+f,encoding='latin-1') if '\t' in l}
P['Ego_d']={x for l in open(G+'egod_carved_names.tsv',encoding='latin-1') for x in l.rstrip('\n').split('\t')}
TAB=[l.rstrip('\n').split('\t')[:2] for l in open(D+'tabs.tsv')]+[['??_7CTCSolidToThing@@6B@','0126a62c']]
SL={}
for c,a in TAB:
    for i in range(28 if 'Solid' in c else 44): SL.setdefault('%08x'%dw(int(a,16)+4*i),[]).append((c[4:].split('@')[0],a.upper(),i))
def short(s):
    m=re.match(r'\?\?([01_][EG]?)([A-Za-z_]\w*(?:@[A-Za-z_]\w*)*)@@',s)
    if m:
        p=m[2].split('@')[::-1]; return '::'.join(p)+'::'+('~' if m[1]!='0' else '')+p[-1]
    m=re.match(r'\?([A-Za-z_]\w*(?:@[A-Za-z_]\w*)*)@@',s)
    if m: return '::'.join(m[1].split('@')[::-1])
    m=re.match(r'\?\?\$(\w+)@(.*?)@@',s)
    if m and m[1]=='IS_THING_ALIVE': return 'IS_THING_ALIVE'
    return None
import json
T=json.load(open(D+'text.json'))
def base(a): return N[a]
out={}
for a in [x for x in open(D+'drafts.lst').read().split()]:
    lf=N[a]; src=open(D+'src/'+a+'.cpp',encoding='latin-1').read(); q=re.search(r"\('EQUAL', (\d+)\)",[l for l in open(D+'own.out') if l.startswith(a)][0]); n=int(q[1])
    S_,Y=read(D+'obj/'+a+'.obj'); y=[y for y in Y if y[0]==lf and y[2]>0 and y[3]==2] or [y for y in Y if y[0].startswith(lf) and y[2]>0]; assert len(y)==1,(a,lf); lf=y[0][0]; y=y[0]
    calls=[]
    for k,s,ty in S_[y[2]][2]:
        if k<y[1] or k>=y[1]+n or ty!=20: continue
        h=short(s)
        if h and not h.startswith(('_','operator')):
            v='%08x'%((dw(int(a,16)+k-y[1])+int(a,16)+k-y[1]+4)&0xffffffff); e='%s 0x%s'%(h,v.upper()); 
            if e not in calls and v!=a: calls.append(e)
    cl=re.search(r'(CTC\w+)@',lf)[1] if 'CTC' in lf else 'CThingObject'; ns='NThingShot::' if '@NThingShot@@' in lf else ''; full=ns+cl
    ctor={x:c for x,c in N.items() if c=='??0%s@%s@QAE@AAVCThing@@@Z'%(cl,'NThingShot@' if ns else '')}; ctor=list(ctor)[0].upper() if ctor else '?'
    dt=[x for x,c in list(N.items()) if c.startswith('??1%s@'%cl)]
    if lf.startswith('??_G'):
        d=calls[0] if calls else None
        h='%s, deleting destructor (`scalar deleting destructor\'(unsigned int flags)) -- destroys the object%s, frees it if bit 0 of the flags is set, returns it'%(full,' ('+d+')' if d else '')
    elif lf.startswith('?Alloc@'):
        h='%s::Alloc(CThing& thing) -- the class\'s factory: a new %s with its constructor 0x%s, returned as CTCBase'%(full,cl,ctor)
    elif lf.startswith('?GetClassTypeName@'): h='%s::GetClassTypeName() const -- the name "%s"'%(full,cl)
    elif lf.startswith('?StatGetClassTypeName@'): h='%s::StatGetClassTypeName() -- the class\'s name as a string; written inside the class, in the shared header'%full
    elif a in T: h=T[a][0]
    elif lf.startswith('??0'):
        h='%s::%s(CThing& thing) -- the base\'s constructor, then the class\'s own table'%(full,cl)
    else: h=None
    if h is None: print('NOTEXT',a,lf); continue
    L_=['// '+h, '// Leaf: '+lf, '// Retail: Fable.exe 0x%s, %d bytes.'%(a.upper(),n)]
    o=SL.get(a,[])
    if o:
        if len(o)==1: L_[-1]+=' Slot %d of the class table 0x%s (%s).'%(o[0][2],o[0][1],o[0][0])
        else: L_[-1]+=' Slot %d of the class tables of %s.'%(o[0][2],', '.join(x[0].replace('CTCShotDefinition','')+' 0x'+x[1] for x in o)) if len(o)<4 else ' Slot %d of %d of the 14 class tables of the shot definitions.'%(o[0][2],len(o))
        assert len({x[2] for x in o})==1,(a,o)
    w=lf.replace('??_G','??_E') if lf.startswith('??_G') else lf
    h2=[k for k in P if lf in P[k] or w in P[k]]
    L_.append('// Name: '+({0:'NONE',1:(h2+[''])[0]+'.pdb (the name list of one PDB).'}.get(len(h2)) or ', '.join(k+'.pdb' for k in h2[:-1])+' and '+h2[-1]+'.pdb.'))
    if not h2: print('NOPDB',a,lf)
    if calls and not lf.startswith('??_G'): L_.append('// Calls: '+', '.join(calls)+'.')
    L_+=['// '+x for x in (T.get(a) or [0])[1:]]
    if lf.startswith('??_G'): L_.append('// The compiler writes this function together with the class table; the row therefore compiles the file of the constructor, which writes the table.')
    body=src; body=re.sub(r'\A(?:[ \t]*//[^\n]*\n|[ \t]*\n)+','',body)
    out[a]='\n'.join(L_)+'\n'+body
    if 'write' in sys.argv: open(D+'src/'+a+'.cpp','w',encoding='latin-1').write(out[a])
if 'write' not in sys.argv:
    for a in sys.argv[1:] or list(out): print('==',a); print('\n'.join(l for l in out[a].split('\n') if l.startswith('//')))
