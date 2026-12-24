"""pdbclaim.py ROOT ROW=NAME.. | @renfile : what each PDB name set really has for the name, and what the row's text claims"""
import sys,os,re,glob
os.chdir(sys.argv[1]); A=[]
for x in sys.argv[2:]: A+= [l.strip() for l in open(x[1:]) if '=' in l] if x[0]=='@' else [x]
S={k:set() for k in('Ego_r','FableWin','Ego_d')}
for l in open('ghidra_out/egor_pdb_names.tsv',errors='replace'): S['Ego_r'].add(l.rstrip('\n').split('\t')[1])
for l in open('ghidra_out/fablewin_pdb_names.tsv',errors='replace'): S['FableWin'].add(l.rstrip('\n').split('\t')[1])
for l in open('ghidra_out/egod_carved_names.tsv',errors='replace'): S['Ego_d'].add(l.split('\t')[0])
bad=0
for x in A:
    a,n=x.split('=',1); has=[k for k in S if n in S[k]]; t=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],errors='replace').read()
    m=re.search(r'spelling[^.;]*?(is|stands) in ((?:[^;.]|\.pdb)*)',t.replace('\r','').replace('\n//',' ')); c=[k for k in S if m and k in m.group(2)]
    ok = (not m) or (set(c)<=set(has) and (len(has)>1)==(len(c)>1)); bad+=not ok
    print('ok ' if ok else 'BAD',a,'has',has,'claims',c if m else '-',n[:70] if not ok or not has else '')
print('bad',bad)
