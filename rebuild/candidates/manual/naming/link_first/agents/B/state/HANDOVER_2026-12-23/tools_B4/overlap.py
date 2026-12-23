"""overlap.py KIT COMMIT.. : files and table lines (symbols, addresses) that a kit shares with landed commits (first-parent diff)"""
import sys,subprocess,re,os
W='LANEROOT/p9_b4/w2'; K='LANEROOT/codex_review/kits/'+sys.argv[1]+'/'; g=lambda *a: subprocess.run(['git','-C',W,'--no-optional-locks',*a],capture_output=True,text=True,errors='replace').stdout
rd=lambda f: [l.split('\t') for l in open(K+f).read().split('\n')[1:] if l] if os.path.exists(K+f) else []
files={q[0] for q in rd('FILES.tsv')}; rows=set(open(K+'rows.txt').read().split()) if os.path.exists(K+'rows.txt') else set()
tab=rd('TABLE_CHANGES.tsv'); lines={(q[1],q[2],q[3]) for q in tab}; syms={q[1] for q in tab}; targ={q[2] for q in tab}; selfs={q[0]:q[1] for q in rd('SELF_SYMBOLS.tsv')}; mv={q[0] for q in rd('EXPECTED_MOVES.tsv')}
print(sys.argv[1],len(files),'files',len(tab),'table lines',len(selfs),'selves',len(mv),'moves')
for c in sys.argv[2:]:
    p=c+'^1'; F=set(g('diff','--name-only',p,c).split()); D={}
    for f in F:
        if f.startswith('rebuild/oracles/') and f.endswith('.tsv') or f.endswith(('build_candidates.ps1','functions.tsv')) or f.startswith('ghidra_out/labels'): D[f]=[l[1:].split('\t') for l in g('diff','-U0',p,c,'--',f).split('\n') if l[:1] in '+-' and l[:3] not in('+++','---') and l]
    rb=D.get('rebuild/oracles/reloc_bindings.tsv',[]); ss=D.get('rebuild/oracles/self_symbols.tsv',[])
    print(c,g('log','-1','--format=%s',c).strip()[:80],'|',len(F),'files; table diff lines',{os.path.basename(k):len(v) for k,v in D.items()})
    print('  shared files',sorted(files&F) or 'none'); print('  same binding line',sorted(lines&{tuple((q+['',''])[:3]) for q in rb}) or 'none')
    print('  same symbol in bindings',sorted(syms&{q[0] for q in rb}) or 'none'); print('  same target address',sorted((targ|set(selfs)|mv)&({q[1] for q in rb if len(q)>1}|{q[0] for q in ss})) or 'none')
    print('  new self spelled by the other',sorted(set(selfs.values())&{q[1] for q in ss if len(q)>1}|set(selfs.values())&{q[0] for q in rb}) or 'none')
