"""namerows.py [ROW...]: writes names/<file> for the rows whose name can be put right by a script (thin row of an object that emits the function already; plain respell of class / function names),
compiles each and compares name and bytes with Fable.exe -> work/PROVEN_NAMES.tsv"""
import sys; sys.path.insert(0,'/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/research/RS3/tools')
from owners import *; import nsplit
OW=pickle.load(open(ME+'work/owners.pkl','rb')); SP=pickle.load(open(ME+'work/nsplit.pkl','rb')); NA={q['retail_address'][2:].lower():(q['old'],q['new']) for q in R(ME+'NAMES_ALL.tsv')}
from src import SRC as SF, text
REL=lambda o:SF[o].split('/src/compiled/')[1]
def thin(a,owner,old,new):
    t=text(SF[a]); head=[l for l in t.split('\n') if l.startswith('// Retail:')][:1]
    return '\n'.join(['// '+(re.sub(r'\W.*','',new[4:])+"::`scalar deleting destructor'" if new.startswith('??_G') else new.split('@')[0].lstrip('?')+' of '+nsplit.parse(new)[1].replace('@','::')),'// Leaf: '+new]+head+
      ['//   Was %s, a stand-in name. The PDB virtual function records name the function of this slot.'%old,
       '// TU: 0x%s (%s) emits this function; its source is included below, with no code of its own (the thin-row pattern of 0x00B2AB10).'%(owner.upper(),slf[owner]),
       '#include "../src/compiled/%s"'%REL(owner),''])
def respell(a,old,new):
    t=text(SF[a]); o,n=nsplit.parse(old),nsplit.parse(new); co=o[1].split('@')[0]; cn=n[1].split('@')[0]
    so=old.split('@')[0].lstrip('?'); sn=new.split('@')[0].lstrip('?')
    if o[1].split('@')[1:]!=n[1].split('@')[1:] or '$' in o[1]+n[1]: return None
    if co!=cn:
        if re.search(r'\b(class|struct)\s+'+cn+r'\b',re.sub(r'//[^\n]*','',t)): return None
        t=re.sub(r'\b'+co+r'\b',cn,t)
    if o[0]=='?' and so!=sn: t=re.sub(r'\b'+so+r'\b',sn,t)
    return t
if __name__=='__main__':
    out=ME+'work/PROVEN_NAMES.tsv'; done={q['row']:q for q in R(out)} if os.path.exists(out) else {}; n=0
    au={q['row'] for q in R(ME+'PROVEN.tsv') if q['verdict'].startswith('proven')}
    def save():
        with open(out,'w') as f:
            f.write('row\tmethod\told\tnew\towner\tverdict\twhy\n'); [f.write('\t'.join(str(done[o][c]) for c in('row','method','old','new','owner','verdict','why'))+'\n') for o in sorted(done)]
    todo=sys.argv[1:] or [a for a in sorted(SP) if SP[a][0] in('thin','auto_respell') and not inC(a)]
    for a in todo:
        if a in done or a not in SF: continue
        old,new=NA[a]; m=SP[a][0]; w=OW.get(a); q=dict(row=a,method=m,old=old,new=new,owner=w[0] if m=='thin' else '',verdict='hand',why='')
        if a in au: q['why']='the row has a text of its own in this work; its own name comes after it'; done[a]=q; continue
        x=thin(a,w[0],old,new) if m=='thin' else respell(a,old,new)
        if x is None: q['why']='the new class name is in the row already, or another scope'; done[a]=q; continue
        f=ME+'names/'+os.path.basename(SF[a]); open(f,'w').write(x)
        t=f
        if m=='thin':
            t=ME+'names/trial_'+a+'.cpp'; src=ME+'rows/'+os.path.basename(SF[w[0]]) if w[1]=='edited' else SF[w[0]]; open(t,'w').write(re.sub(r'#include "\.\./src/compiled/[^"]+"','#include "%s"'%src,x))
        ob=ME+'names/'+a+'.obj'; os.path.exists(ob) and os.unlink(ob); o_=w[0] if m=='thin' else a
        flags=[z for z in fl[o_][3].split() if z not in('/O2','/Oy','/W3','/D_USE_ANSI_CPP')]; env=dict(os.environ)
        if fl[o_][2]: env['C32X_TOOLSET']=fl[o_][2]
        p=subprocess.run([ME+'tools/cc.sh',t,ob]+flags,capture_output=True,text=True,env=env,timeout=110)
        if m=='thin': os.unlink(t)
        if not os.path.exists(ob): q['why']='compile: '+' '.join(re.sub(r'^.*?\(','(',l) for l in p.stdout.splitlines() if 'error' in l)[:200]
        else:
            c=check(a,new,ob); q['verdict'],q['why']=('proven','') if c=='equal' else ('hand',c or 'the object does not define the new name'); os.unlink(ob)
        done[a]=q; n+=1
        if n%10==0: save()
    save(); print(n,C.Counter((q['method'],q['verdict']) for q in done.values()))
