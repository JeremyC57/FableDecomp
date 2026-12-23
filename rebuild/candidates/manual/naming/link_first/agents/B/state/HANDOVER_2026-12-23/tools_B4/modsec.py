"""modsec.py KDIR [README ..] : the section "Models that stay in a row" for a README: every class model that local_models.py's reading finds in the kit's staged row sources (or, before the build, in the hand texts), also those at HEAD. Replaces an earlier section, else goes before **Tests.**"""
import sys,glob,re,collections,importlib.util,os
os.chdir('LANEROOT/p9_b4'); K=sys.argv[1]
s=importlib.util.spec_from_file_location('lm','wt_b4/x' if 0 else '../wt_b4/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py'); lm=importlib.util.module_from_spec(s); s.loader.exec_module(lm)
F={os.path.basename(f)[-12:-4]:f for f in glob.glob(K+'/out/stage/rebuild/src/**/*.cpp',recursive=True)}
if not F: F={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open(K+'/srcs.txt')}
H={os.path.basename(f)[-12:-4]:f for f in glob.glob('xh/rebuild/src/compiled/*/*/*.cpp') if os.path.basename(f)[-12:-4] in F}
M=collections.defaultdict(list); new=[]
for a,f in sorted(F.items()):
    old=lm.models(open(H[a],errors='replace').read()) if a in H else set()
    for c in lm.models(open(f,errors='replace').read()):
        M[c].append(a)
        if c not in old: new.append((c,a))
G=collections.defaultdict(list)
for c,L in M.items(): G[tuple(L)].append(c)
t='**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. '+('All are at HEAD.' if not new else 'New against HEAD: '+', '.join('%s in 0x%s'%(c,a.upper()) for c,a in sorted(new))+'. All others are at HEAD.')+'\n\n| Models | Rows |\n|---|---|\n'+''.join('| %s | %s |\n'%(', '.join(sorted(c)),' '.join('0x'+a.upper() for a in L)) for L,c in sorted(G.items()))+'\n'
if not M: t='**Models that stay in a row.** None: `local_models.py` finds no class model in the staged row sources.\n\n'
for r in sys.argv[2:] or [K+'/README.md']:
    x=open(r).read(); x=re.sub(r'\*\*Models that stay in a row\.\*\*.*?\n\n(\|.*?\n\n)?','',x,flags=re.S); i=x.index('**Tests.**'); open(r,'w').write(x[:i]+t+x[i:])
print(K,len(F),'sources,',len(M),'models,',len(new),'new against HEAD',new)
