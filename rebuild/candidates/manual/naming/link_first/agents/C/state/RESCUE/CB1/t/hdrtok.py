"""hdrtok.py KIT ROW...: after hdrpre_kit.sh KIT: the first token differences of the preprocessed row source, HEAD's headers against the kit's (same cpp call as equiv_check.py)"""
import os,sys,re,subprocess,difflib,glob
W=os.environ['S']+'/wt_coord'; K=sys.argv[1]; T=f"{os.environ['L']}/pm/hpk_{K}/t/rebuild/include"; stub=os.environ['S']+'/stubinc_equiv'
def pp(trees,f):
    a=['cpp','-P','-nostdinc','-undef','-D_MSC_VER=1310','-D_M_IX86=600','-D_WIN32','-x','c++']+[y for t in trees for y in('-I',t)]+['-I',stub,'-idirafter',W+'/rebuild/include',f]
    r=subprocess.run(a,capture_output=True,text=True,errors='replace'); return r.stdout.split(),[l for l in r.stderr.split('\n') if 'error' in l]
G={}
for r in sys.argv[2:]:
    for f in glob.glob(f'{W}/rebuild/src/compiled/{r[:2]}/{r[2:4]}/*_{r}.cpp'):
        a,ea=pp([],f); b,eb=pp([T],f)
        if ea!=eb: print(r,'ERR',eb[:2])
        o=[(' '.join(a[max(0,i-3):i]),' '.join(a[i:j])[:160],' '.join(b[k:l])[:260]) for t,i,j,k,l in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes() if t!='equal'] if len(a)<40000 else [('big',str(len(a)),str(len(b)))]
        G.setdefault(tuple(o),[]).append(r)
for o,rs in G.items():
    print('ROWS',len(rs),*rs[:12])
    for c in o[:14]: print('   after:',c[0],'\n     -',c[1],'\n     +',c[2])
