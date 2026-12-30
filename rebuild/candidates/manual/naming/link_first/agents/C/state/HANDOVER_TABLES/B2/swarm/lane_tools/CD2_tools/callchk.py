# callchk.py KIT [ROW...]: the own function of each row of in/KIT in nv/ovlo/ROW.obj (made by calleelines.py / try_ovl.py): every call and data target in Fable.exe against the name the landed row there has (the kit's HAND lines first, then self_symbols.tsv, then the Leaf line)
import os,sys,re,struct,glob
L=os.environ['L']; os.chdir(os.environ['W']); sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']; import decl_check as DC, census_pairs as CP
import importlib.util as U; sp=U.spec_from_file_location('tk',L+'/tools/thinck.py'); tk=U.module_from_spec(sp); sp.loader.exec_module(tk)
ent=CP.catalog('.'); K=sys.argv[1]; I=f'{L}/in/{K}'; R=sys.argv[2:] or open(I+'/rows.txt').read().split(); N={}
for l in open(I+'/HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)==4 and q[0]==q[3]: N[q[0]]=q[2]
def nm(a):
    if a in N: return N[a]
    if a in tk.S: return tk.S[a].strip()
    if a in ent:
        t=open('rebuild/src/compiled/'+ent[a]['Source'],errors='replace').read(); m=re.findall(r'^// Leaf:\s*(\S+)',t,re.M); return m[0] if m else '(row without Leaf)'
    return '(no row)'
bad=0
for r in R:
    o=f'{L}/nv/ovlo/{r}.obj'; me=nm(r)
    if not os.path.exists(o): print(r,'NOOBJ'); continue
    sc,sy=DC.read(o); k=DC._key(sc); i=[k[x] for x in k if x[2]==me]
    if not i: print(r,'NOSELF',me); continue
    s=sc[i[0]]; x=tk.rd(int(r,16),len(next(s[q] for q in ('data','raw','bytes') if q in s)))
    for of,j,ty in s['rel']:
        t=struct.unpack_from('<I',x,of)[0]; t=(t+int(r,16)+of+4)&0xffffffff if ty==20 else t; a='%08x'%t; y=sy[j]['name']
        if y[0]=='$': continue
        h=nm(a)
        if h!=y and not (h=='(no row)' and ty!=20): bad+=1; print(r,'CALL' if ty==20 else 'DATA',a,'HEAD/kit',h[:150],'| object',y[:150])
print(K,len(R),'rows',bad,'other names')
