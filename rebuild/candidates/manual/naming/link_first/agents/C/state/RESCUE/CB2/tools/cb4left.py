"""cb4left.py [-v] KIT.. : CB4's drafts against the head: rows, tables that ALL_FAULTY.tsv calls wrong in them, rows whose text has changed since the sweep (17bd819faf), rows not at the head, rows in later kits of others"""
import sys,os,re,csv,subprocess,collections,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; T=S+'wt_cb2_h'; H='origin/FullDecomp-C'
g=lambda *a: subprocess.run(['git','-C',T]+list(a),capture_output=True,text=True,errors='replace').stdout
P=[l for l in g('ls-tree','-r','--name-only',H,'rebuild/src/compiled').split('\n') if l.endswith('.cpp')]
path={p[-12:-4]:p for p in P}; ch={p[-12:-4] for p in g('diff','--name-only','17bd819faf',H,'--','rebuild/src/compiled').split('\n') if p}
bad=collections.defaultdict(set); info={}
for c in csv.DictReader(open(S+'lanes/CB2/sw/ALL_FAULTY.tsv'),delimiter='\t'):
    info[c['table']]=c
    for r in c['wrong_rows'].split(','): bad[r].add(c['table'])
v='-v' in sys.argv; tot=[]
for k in [a for a in sys.argv[1:] if a!='-v']:
    D=S+'lanes/CB4/in/%s/'%k; R=sorted(os.path.basename(f)[:8] for f in glob.glob(D+'src/*.cpp')); rt=open(D+'rows.txt').read().split() if os.path.exists(D+'rows.txt') else []
    w=[r for r in R if bad.get(r)]; tb=set().union(*[bad[r] for r in w]) if w else set(); un=[r for r in w if r not in ch]; tu=set().union(*[bad[r] for r in un]) if un else set()
    print('%-15s src %d rows.txt %d | with a wrong table (sweep) %d rows %d tables | of these unchanged since: %d rows %d tables | no wrong table %d | not at head %d | src not in rows.txt %d'%(k,len(R),len(rt),len(w),len(tb),len(un),len(tu),len(R)-len(w),sum(r not in path for r in R),len(set(R)-set(rt))))
    if v:
        print('  wrong, text changed:',*[r for r in w if r in ch]); print('  wrong, unchanged:',*un); print('  no wrong table:',*[r+('*' if r in ch else '') for r in R if r not in w]); print('  not at head:',*[r for r in R if r not in path])
        for t in sorted(tb): print('   ',t,info[t]['name'],info[t]['fault'],info[t]['slots_fable_exe'],info[t]['slots_ours'],info[t]['wrong_rows'][:120])
