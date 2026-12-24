"""thinkit.py FOLDER KIT : kit inputs of a thin-row kit whose rows take the name that their unit's object has at the address: KIT.tsv, HAND, MODEL, LABELS, MANIFEST_RELABEL, table.md (cand.txt.ok = row symbol unit)"""
import os,re,subprocess,sys
K=os.environ['KEEP']+'/'+sys.argv[1]+'/'; kit=sys.argv[2]; rows=open(K+'rows.txt').read().split(); C={l.split()[0]:l.split() for l in open(K+'cand.txt.ok')}
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}; mf={}
for l in open('rebuild/manifest/functions.tsv',errors='replace'):
    q=l.split('\t'); mf[q[0]]=(q[1],q[2])
P=[set(re.findall(r'\?[^\s\t]+',open(p,errors='replace').read())) for p in ('ghidra_out/egor_obj_functions.tsv','ghidra_out/fablewin_obj_functions.tsv')]
def dem(n):
    o=subprocess.run(['llvm-undname',n],capture_output=True,text=True).stdout.strip().split('\n')[-1]; o=re.sub(r'\b(public|private|protected): |\bvirtual |__thiscall |__fastcall |__cdecl |__stdcall |\b(class|struct|enum) ','',o)
    return re.sub(r'__int64','long long',o)
KT=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; LB=['address\tname\tevidence']; MR=['address\tmodule\tname\tmanifest_name_now\tmanifest_module_now']; T=['| row | name at HEAD | now | unit |','|---|---|---|---|']; hc=['address\tfrom\tto\trule']
def split(s,d):
    if s.startswith('??_G'): return re.sub(r"::`scalar.*",'',re.sub(r'^void \* ?','',d)).strip(),"`scalar_deleting_destructor'"
    x=re.sub(r'\(void\)( const)?$|\((?:[^()]|\([^()]*\))*\)( const)?$','',d); dep=0; cut=-1
    for i in range(len(x)-1,0,-1):
        c=x[i]; dep+=c=='>'; dep-=c=='<'
        if dep==0 and x[i-1:i+1]=='::' and cut<0: cut=i-1; break
    b=x[:cut]; dep=0; st=0
    for i in range(len(b)-1,-1,-1):
        dep+=b[i]=='>'; dep-=b[i]=='<'
        if dep==0 and b[i]==' ': st=i+1; break
    return b[st:],x[cut+2:]
for a in rows:
    s=C[a][1]; p=C[a][2]; d=dem(s); KT.append('\t'.join((a,'ED1','self','self','hand_port',s,a,''))); mo,n=split(s,d); n=re.sub(r'<.*>$','',n) if not n.startswith('operator') else n; o=mf.get(a,('?','?'))
    k=sum(s in x for x in P); ev=('PDB name, both sets' if k==2 else 'PDB name, one set' if k else "the compiler's name for the function"); mo2=re.sub(r'<.*>','',mo) if mo.startswith('std::') else mo
    if (n,mo)!=o and (n,mo2)!=o: LB.append('%s\t%s::%s\t%s'%(a,mo2,n,ev)); MR.append('\t'.join((a,mo2,n,o[0],o[1])))
    T.append('| 0x%s | `%s` | `%s` | 0x%s |'%(a.upper(),dem(SS.get(a,'?'))[:110] if a in SS else '?',d[:170],p.upper()))
w=lambda n,l:open(K+n,'w').write('\n'.join(l)+'\n'); w(kit+'.tsv',KT); w('LABELS.tsv',LB); w('MANIFEST_RELABEL.tsv',MR); w('table.md',T); w('HAND.tsv',['owner\told\tnew\ttarget']); w('MODEL.tsv',['row\twhy']); print(len(rows),'rows'); print('\n'.join(MR))
