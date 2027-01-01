"""stalebind.py PART : lines of reloc_bindings.tsv owned by a row of the kit whose spelling stands in the row's HEAD object (or in none) and not in its new object, and that the kit's TABLE_CHANGES.tsv does not delete; with the number of landed objects outside the kit (lp5) that hold the spelling"""
import os,sys,re,glob,struct
S=os.environ['S']; P=sys.argv[1]; KD=S+'/codex_review/kits/C_ONE_'+P; O=KD+'/_work/obj/'; kit=set(open(S+'/lanes/ED2/n1/w/%s/rows'%P).read().split())
def syms(p):
    b=open(p,'rb').read(); m,ns,t,ps,nn,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nn; out=set(); i=0
    while i<nn:
        o=ps+18*i; x=b[o:o+8]; out.add((x.rstrip(b'\0') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0]).decode('latin1')); i+=1+b[o+17]
    return out
new={a:syms(O+a+'.new.obj') for a in kit if os.path.exists(O+a+'.new.obj')}; head={a:syms(O+a+'.head.obj') for a in kit if os.path.exists(O+a+'.head.obj')}
de={tuple(l.rstrip('\n').split('\t')[1:3]) for l in open(KD+'/TABLE_CHANGES.tsv') if l.startswith('delete')}
L=[l.rstrip('\n').split('\t') for l in open(S+'/wt_ed2/rebuild/oracles/reloc_bindings.tsv',encoding='latin1') if l.count('\t')>1]
bad=[q for q in L if q[2] in new and re.sub(r'\?A0x[0-9a-f]*','?A0x',q[0]) not in {re.sub(r'\?A0x[0-9a-f]*','?A0x',x) for x in new[q[2]]} and (q[0],q[1]) not in de]
U={q[0].encode() for q in bad}; cnt={u:[] for u in U}
if U and '--count' in sys.argv:
    for p in glob.glob(S+'/lanes/LK2/lp5/obj/*.obj'):
        b=open(p,'rb').read(); a=os.path.basename(p)[:8]
        if a in kit: continue
        for u in U:
            if b'\0'+u+b'\0' in b or u+b'\0' in b: cnt[u].append(a)
for q in bad: print(q[1],q[2],q[0],'| in HEAD obj',q[0] in head[q[2]],'| outside objects',len(cnt[q[0].encode()]) if '--count' in sys.argv else 'NOT COUNTED',*cnt[q[0].encode()][:4])
print('STALEBIND',P,len(bad),'lines')
