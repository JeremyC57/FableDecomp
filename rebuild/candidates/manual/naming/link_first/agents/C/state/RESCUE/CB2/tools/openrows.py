"""openrows.py : wrong tables of ALL_FAULTY.tsv whose rows are unchanged since the sweep, not in my table kits, not in CB1's open kits, not FullDecomp-B's"""
import csv,subprocess,collections,glob,re,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; T=S+'wt_cb2_h'; H='origin/FullDecomp-C'; L=S+'lanes/CB2/'
g=lambda *a: subprocess.run(['git','-C',T]+list(a),capture_output=True,text=True,errors='replace').stdout
ch={p[-12:-4] for p in g('diff','--name-only','17bd819faf',H,'--','rebuild/src/compiled').split('\n') if p}
mine=collections.defaultdict(list)
for k in 'C_ACTION_10 C_SIG_4 C_PRIMTAB_2 C_PRIMTAB_3 C_PRIMTAB_4 C_OTHTAB_1 C_OTHTAB_2 C_SHADERTAB_1 C_SHADERBASE_1 C_AISTATE_1 C_AISTATE_2 C_AISTATE_3 C_AISTATE_4 C_AISTATE_5 C_AISTATE_6 C_AISTATE_7 C_ANIMTAB_1 C_EVENTTAB_1 C_ACTION_12 C_LANDTAB_1 C_PERSTAB_1 C_SURFCACHE_1 C_PERSTAB_1 C_PERSTAB_2 C_SURFCACHE_1 C_ANIMTAB_1 C_EVENTTAB_1'.split():
    for a in (open(L+'r/'+k+'/in.txt').read().split() if os.path.exists(L+'r/'+k+'/in.txt') else re.findall(r'(?m)^(0[01][0-9a-f]{6})',open(L+'r/'+k+'/hit.txt').read())): mine[a].append(k)
oth=collections.defaultdict(set)
for f in glob.glob(S+'lanes/CB1/*/*/in.txt')+glob.glob(S+'lanes/CB1/*/C_*/rows.txt')+glob.glob(S+'codex_review/kits/C_*/rows.txt')+glob.glob(S+'lanes/CB1/kits/*/rows.txt')+glob.glob(S+'lanes/CB4/in/*/rows.txt'):
    for a in re.findall(r'\b0[01][0-9a-f]{6}\b',open(f,errors='replace').read()): oth[a].add(('CB1:' if 'CB1' in f else 'CB4:' if 'CB4' in f else 'kit:')+os.path.basename(os.path.dirname(f)))
B=set(re.findall(r'\b0[01][0-9a-f]{6}\b',open(L+'r/handover_rows.tsv').read())); nd=set(re.findall(r'\b0[01][0-9a-f]{6}\b',g('show',H+':rebuild/candidates/manual/naming/link_first/agents/C/state/HANDOVER_TABLES/ROWS.tsv'))); B|=nd
n=0; out=open(L+'sw/open_now.tsv','w')
for c in csv.DictReader(open(L+'sw/ALL_FAULTY.tsv'),delimiter='\t'):
    r=[a for a in c['wrong_rows'].split(',') if a not in ch and a not in mine and a not in B]
    if not r: continue
    o=[a+('['+','.join(sorted(oth[a]))+']' if a in oth else '') for a in r]
    out.write('\t'.join([c['class'],c['fault'],c['table'],c['name'],c['slots_fable_exe'],c['slots_ours'],str(len(r)),' '.join(o)])+'\n'); n+=1
print(n,'tables open, B rows',len(B))
