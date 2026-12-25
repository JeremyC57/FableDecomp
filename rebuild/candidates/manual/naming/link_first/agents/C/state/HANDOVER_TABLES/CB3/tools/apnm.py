# apnm.py: edit command of C_SCRIPTNAMES_1: g00/inc headers (rebuilt on this tree's text by gen_hdr.py) and g00/src rows into the worktree $W; line ends as in the file they replace
import os,subprocess,glob,sys
L=os.environ['L'];W=os.environ['W'];os.chdir(W);sys.path.insert(0,os.environ['N']); import census_pairs as CP
ent=CP.catalog('.'); NEW='CQ_HeroSoulsMotherScript.h'; n=0
for p in glob.glob(L+'/g00/inc/engine/*.h'):
    q='rebuild/include/engine/'+os.path.basename(p); 
    if os.path.basename(p)==NEW: assert os.path.exists(q) and open(q,'rb').read()==open(p,'rb').read(),'the new header has to be in the throwaway commit'; continue
    open(q,'wb').write(open(p,'rb').read()); n+=1
for l in open(L+'/g00/rows.tsv').read().splitlines():
    a=l.split('\t')[0]
    if len(a)!=8 or not a.startswith('00'): continue
    q='rebuild/src/compiled/'+ent[a]['Source']; crlf=b'\r\n' in open(q,'rb').read(); t=open(f'{L}/g00/src/{a}.cpp','rb').read().replace(b'\r\n',b'\n').rstrip(b'\n')+b'\n'
    open(q,'wb').write(t.replace(b'\n',b'\r\n') if crlf else t); n+=1
for a in ('00d732a0','00dfb100'):   # their tests called the row by its old name
    q='rebuild/tests/'+ent[a]['TestSource']; b=open(q,'rb').read(); t=open(L+'/g00/tests/'+os.path.basename(q),'rb').read(); open(q,'wb').write(t.replace(b'\n',b'\r\n') if b'\r\n' in b else t); n+=1
subprocess.run(['python3',L+'/tools/aprs1.py','C_SCRIPTNAMES_1'],check=True)   # the five constructor rows of EDITS.tsv (v2)
assert not open(L+'/in/C_SCRIPTNAMES_1/NOTAPPLIED.tsv').read()
print('edited',n); subprocess.run(['git','diff','--stat'],stdout=subprocess.DEVNULL)
