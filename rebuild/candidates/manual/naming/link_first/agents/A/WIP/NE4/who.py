"""who.py ADDR ... : who holds a row now: in-flight files and the newest line per account of COORDINATION_CLAIMS.tsv on both branches"""
import os,re,sys,glob,subprocess
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
fl={os.path.basename(p):open(p,errors='replace').read().lower() for p in glob.glob(S+'/p7_inflight/*.txt')}
C=[(r,i,l.split('\t')) for r in ('A','B') for i,l in enumerate(subprocess.check_output(['git','show','origin/FullDecomp'+('' if r=='A' else '-B')+':rebuild/candidates/manual/COORDINATION_CLAIMS.tsv'],text=True,errors='replace').splitlines(),1)]
for a in sys.argv[1:]:
    q=[(r,i,f[1],f[4]) for r,i,f in C if len(f)>4 and re.search(r'\b(0x)?%s\b'%a,f[2],re.I)]; b=[x for x in q if x[0]=='B'][-1:] or q[-1:]
    print(a,'files:',' '.join(k for k,t in fl.items() if a in t) or '-','| newest claim:','line %d %s %s'%b[0][1:] if b else 'none')
