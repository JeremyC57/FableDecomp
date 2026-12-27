"""pdbline.py KIT [--fix] : what the comments of the kit's drafts (r/KIT/e/*.cpp that differ from HEAD's row, r/KIT/inc/**/*.h) say about the PDBs that hold a decorated name, against pdbraw.py (public records of the three raw files).
Forms: 'Name: LIST' (the row's own Leaf), 'LIST ??symbol', '??symbol, LIST' / '(LIST)'. WRONG = a PDB that does not have the name, or 'the class name of the RTTI' for a name a PDB has; SHORT = one PDB named, more have it.
--fix writes the right list in the same place, the number of lines stays. NEG prints sentences that deny a PDB; they are read by hand."""
import sys,re,glob,os,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; sys.path.insert(0,S+'lanes/CB2/tools'); import pdbraw as P
K=sys.argv[1]; fix='--fix' in sys.argv; R=S+'lanes/CB2/r/%s/'%K; W=S+'wt_cb2_g'
X=r'(?:Ego_r|FableWin|Ego_d)(?:\.pdb)?'; J=r'(?:\s*(?:/|\+|,|and)\s*(?:\n//\s*)?)'; LS=r'(?:both PDBs|%s(?:%s%s)*)'%(X,J,X); SY=r'\?[\w?@$<>\-]*@@[\w@$?]*[A-Z@]\b'
G=r'(?:[ \t]*(?:\n//)?[ \t]*)'
fm=lambda h,s:s.join(h)
def lst(t): return ['Ego_r.pdb','FableWin.pdb'] if t=='both PDBs' else [q for q in P.N if q[:-4] in re.findall(r'Ego_r|FableWin|Ego_d',t)]
def sep(t): return ' / ' if '/' in t else ' + ' if '+' in t else ', ' if ',' in t else ' and '
OLD=set()
def head(p):   # the lines HEAD has in this file: a landed line that names a PDB without a public of that name may rest on a type or module record, so it is shown (OLD) and left; a header's landed lines are left in any case
    f=F.get(os.path.basename(p)[:8]) if p.endswith('.cpp') else 'rebuild/include/'+p.split('/inc/')[1]
    return set(l.rstrip('\r') for l in subprocess.run(['git','-C',W,'show','HEAD:'+f],capture_output=True).stdout.decode('latin-1').split('\n')) if f else set()
def text(p,own):
    global OLD; OLD=head(p)
    t=open(p,encoding='latin-1',newline='').read(); cr='\r\n' in t; t=t.replace('\r\n','\n'); n=0; out=[]
    def put(m,g,name,full):
        have=P.sets(name); say=[] if 'RTTI' in m[g] else lst(m[g]); w='WRONG' if set(say)-set(have) or (have and not say) else 'SHORT' if len(say)==1 and len(have)>1 or full and set(say)!=set(have) else ''
        if not w or '<' in name and not name.startswith(('??','?$')): return m[0]
        if (w=='WRONG' and not full or p.endswith('.h')) and t[t.rfind('\n',0,m.start(g))+1:t.find('\n',m.start(g))] in OLD: w='OLD'
        ln=t[:m.start(g)].count('\n')+1; print(w,os.path.basename(p),ln,name[:90],'| says',m[g].replace('\n','\\n')[:60],'| have',' '.join(have) or 'NONE'); out.append(w)
        if not have or w=='OLD': return m[0]
        nl=m[g].count('\n'); new=fm(have,', ' if full else sep(m[g]))+('\n//  ' if nl else ''); a=m.start(g)-m.start(0); return m[0][:a]+new+m[0][a+len(m[g]):]
    if own: t2=re.sub(r'\bName: (%s|the class name of the RTTI)(?=[ .;(])'%LS,lambda m:put(m,1,own,True),t)
    else: t2=t
    n0=t; 
    def run(pat,gl,gs,s):
        nonlocal t; t=s; return re.sub(pat,lambda m:put(m,gl,m[gs],False),s)
    t2=run(r'(%s)%s(?:have |has )?(%s)'%(LS,G,SY),1,2,t2); t2=run(r'(%s)(?:,| \(|; )%s(%s)(?=[ ,.;:)\n])'%(SY,G,LS),2,1,t2)
    assert t2.count('\n')==n0.count('\n'),p
    for i,l in enumerate(t2.split('\n')):
        if '//' in l and re.search(r'no PDB|neither PDB|only in|in one PDB|not in (Ego|Fable)|(Ego_\w|FableWin)\.pdb (only|does not|has no|lacks)|none of the|PDBs? (?:do|have) no|PDBs? do not',l): print('NEG',os.path.basename(p),i+1,l.strip()[:300])
    if fix and t2!=n0: open(p,'w',encoding='latin-1',newline='').write(t2.replace('\n','\r\n') if cr else t2)
    return out
F={f[-12:-4]:f for f in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()}
tot=[]; new=dict(l.rstrip('\n').split('\t')[:2] for l in open(R+'new_names.tsv') if '\t' in l) if os.path.exists(R+'new_names.tsv') else {}
for p in sorted(glob.glob(R+'e/*.cpp')):
    a=os.path.basename(p)[:8]
    if a in F and open(p,'rb').read()==open(W+'/'+F[a],'rb').read(): continue
    m=re.search(r'Leaf:\s*(\?\S+)',open(p,encoding='latin-1').read()); tot+=text(p,new.get(a) or (m[1] if m else None))
for p in sorted(glob.glob(R+'inc/**/*.h',recursive=True)): tot+=text(p,None)
print('PDBLINE',K,'WRONG',tot.count('WRONG'),'SHORT',tot.count('SHORT'),'OLD',tot.count('OLD'),'fixed' if fix else '')
