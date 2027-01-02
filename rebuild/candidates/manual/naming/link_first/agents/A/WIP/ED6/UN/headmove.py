"""headmove.py KIT OLD NEW : the head moved while a kit was built: do the landed changes reach the kit's rows or units? by the text of the sources, and by the names of the two tables"""
import sys,os,re,glob,subprocess; sys.path.insert(0,'w/UN'); from syms_ import table; k,a,b=sys.argv[1:4]; W=os.environ['W']; g=lambda *x:subprocess.run(['git','-C',W]+list(x),capture_output=True,text=True,errors='replace').stdout
U=[l.split('\t')[0] for l in open('w/UN/%s.pick.tsv'%k)]; R=sorted(set(open(os.environ['S']+'/codex_review/kits/%s/rows.txt'%k).read().split())|set(U)); ch=[l for l in g('diff','--name-only',a,b,'--','rebuild/src','rebuild/include').split('\n') if l]; hd=[x for x in ch if '/include/' in x]; own=[x for x in ch if x[-12:-4] in R]
# new or changed lines of the headers, and every switch they ask for, over all files the kit's sources read
sw={m for h in hd for l in g('diff',a,b,'--',h).split('\n') if l.startswith('+') for m in re.findall(r'FABLE_RETAIL_\w+',l)}; seen={}
def inc(p):
    if p in seen: return seen[p]
    seen[p]=set(); s={p}
    for m in re.findall(r'#\s*include\s*["<]([^">]+)[">]',open(W+'/rebuild/'+p,encoding='latin1').read()):
        for c in ('include/'+m,os.path.normpath(os.path.dirname(p)+'/'+m)):
            if os.path.isfile(W+'/rebuild/'+c): s|=inc(c); break
    seen[p]=s; return s
F=set()
for r in R: F|=inc(glob.glob(f'{W}/rebuild/src/compiled/{r[:2]}/{r[2:4]}/*_{r}.cpp')[0][len(W)+9:])
d=[(f,s) for f in F for s in sw if re.search(r'#\s*define\s+%s\b'%s,open(W+'/rebuild/'+f,encoding='latin1').read())]; rd=[h for h in hd if h[8:] in F]
print('sources of the kit that changed:',len(own),'; changed headers that the kit reads:',[h[24:] for h in rd],'; switches in the new lines:',sorted(sw),'; defined in a file the kit reads:',d); 
for h in rd: print('   outside a switch in',h[24:],':',[l for l in g('diff','-U0',a,b,'--',h).split('\n') if l[:1] in '+-' and l[:3] not in('+++','---') and not re.match(r'[+-]\s*(//|#|struct C2DVectorI ToC2DVectorI|$)',l)])
N=set()
for u in U:
    D,x=table('w/UN/o%s/%s.obj'%(k.split('_')[-1],u)); N|={n for n,_ in x}|set(D)
for t,c in (('reloc_bindings.tsv',0),('self_symbols.tsv',1)):
    q=[{tuple(l.split('\t')[:2]) for l in g('show',h+':rebuild/oracles/'+t).split('\n') if l.strip()} for h in (a,b)]; x=q[0]^q[1]; n={p[c] for p in x}; print(t,'lines that left or came:',len(x),'; names of the kit\'s units among them:',sorted(n&N))
