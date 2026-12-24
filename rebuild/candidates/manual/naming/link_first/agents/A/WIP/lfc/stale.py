import sys,subprocess,os,glob
S=os.environ['S']; T='rebuild/oracles/reloc_bindings.tsv'; L=open(T,encoding='utf-8',newline='').read().split('\n'); hit=[]; ok=True
R=[l.split('\t') for l in open(sys.argv[1]).read().splitlines() if l.strip()]; R=[q for q in R if len(q)>2 and q[0] not in('symbol',)]
for q in R:
    a,w=q[1].lower().replace('0x','').zfill(8),q[2].lower().replace('0x','').zfill(8)
    h=[i for i,l in enumerate(L) if l.split('\t')[0]==q[0] and a in l.lower() and w in l.lower()]
    o=[l.split('\t')[0] for l in L if len(l.split('\t'))>1 and l.split('\t')[1].lower().replace('0x','').zfill(8)==a and l.split('\t')[0]!=q[0]]
    code=subprocess.run(['python3',S+'/lfc/show_code.py',w],capture_output=True,text=True).stdout
    src=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(w[:2],w[2:4],w)); t=open(src[0],errors='replace').read() if src else ''
    print(a,'witness',w,'lines',len(h),'calls it',('0x%x'%int(a,16)) in code,'| goes:',q[0][:70],'| stays:',[x[:70] for x in o][:3]); hit+=h; ok&=len(h)==1 and bool(o)
if ok and '--write' in sys.argv: open(T,'w',encoding='utf-8',newline='').write('\n'.join(l for i,l in enumerate(L) if i not in set(hit))); print('deleted',len(set(hit)))
