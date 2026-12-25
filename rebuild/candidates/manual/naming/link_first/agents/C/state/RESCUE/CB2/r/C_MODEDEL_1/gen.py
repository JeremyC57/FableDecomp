"""gen.py KITDIR SDD.tsv SRC.tsv : thin rows (slot 0) of the constructor's file. SRC.tsv: row, source row"""
import sys,glob,re,subprocess,json,os,struct
S='/tmp/claude-0/s/912842151751/scratchpad/'; D=sys.argv[1]; G=S+'wt_cb2_g/'
fl={}
cat=[f for f in subprocess.run(['git','-C',G,'ls-files','rebuild/catalog','rebuild/manifest'],capture_output=True,text=True).stdout.split()]
src=dict(l.split()[:2] for l in open(sys.argv[3]))
tab={}
for l in open(S+'research/sweep/GROUPS2.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>9 and '@NCreatureMode@@6B@' in q[6]: tab[q[6][4:].split('@')[0]]=(q[5],q[7])
f=lambda a:glob.glob(G+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]
for l in open(sys.argv[2]):
    a,n=l.split(); c=n[4:].split('@')[0]; s=src[a]; t=tab.get(c,('?','?')); p=f(s)[len(G+'rebuild/'):]
    old=open(f(a),encoding='latin-1').read(); keep=[x for x in old.split('\n') if x.startswith('//') and re.search('Evidence|Identity|Label',x)]
    ctor=re.search(r'(?m)^// Leaf: (\S+)',open(f(s),encoding='latin-1').read())
    isctor=('_%s_'%c in os.path.basename(f(s)))
    txt=(f"// NCreatureMode::{c}::`scalar deleting destructor'(unsigned int flags) -- compiler-generated: the members and the base class are destroyed, then operator delete when bit 0 of flags is set\n"
         f"// Leaf: {n}\n// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}, slot 0 of the class table 0x{t[0].upper()} (RTTI .?AV{c}@NCreatureMode@@); no other caller.\n"
         f"// Unit (account C, 2026-12-24): the file of {'the constructor ' if isctor else ''}0x{s.upper()}, whose object emits the class table and with it this function (no code of its own).\n"
         f"#include \"../{p}\"\n")
    open(D+'/e/%s.cpp'%a,'w',encoding='latin-1').write(txt)
    print(a,s,c,t[0],'ctor' if isctor else 'NOT CTOR '+os.path.basename(f(s)))
