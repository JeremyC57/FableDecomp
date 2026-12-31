"""unwadd.py KIT LST [write]: takes the unwind rows of the kit's edited parents into the kit.
Each file gets a comment change: the first line names the parent by its present name; where it does that already, the comment names the local object that the unwind
code destroys (k/KIT/DESTROYS.tsv `addr<TAB>sentence`, put at the end of the line before `// Leaf:`). HAND.tsv gets the parent's callee lines with target '-' and, when the parent is renamed, the __ehhandler$ line;
KIT.tsv gets a self line when it is not renamed; model.tsv names every row (build with --model). Texts come from the export kt/head_*; the hunks go to unw.patch and the patch."""
import os,sys,re,glob,subprocess
L=os.environ['L']; k,lst=sys.argv[1:3]; wr=len(sys.argv)>3; K=L+'/k/%s/'%k; H=glob.glob(L+'/v12/one03/kt/head_*')[0]
o=subprocess.run([sys.executable,L+'/v12/one03/t/unwrows.py',k,lst],capture_output=True,text=True).stdout.split('\n'); rows=[x.split()[:2] for x in o if x.endswith(' OUT')]
hand=[l.split('\t') for l in open(K+'HAND.tsv').read().split('\n') if l]; se={q[0]:(q[1],q[2]) for q in hand if q[0]==q[-1]}
D=dict(l.rstrip('\n').split('\t') for l in open(K+'DESTROYS.tsv')) if os.path.exists(K+'DESTROYS.tsv') else {}
def human(s):
    t=subprocess.run(['llvm-undname','--no-access-specifier','--no-calling-convention','--no-return-type','--no-member-type',s],capture_output=True,text=True).stdout.split('\n')
    t=[x for x in t if x][-1]; t=re.sub(r'\b(class|struct|enum) ','',t); d=0; e=len(t)
    for i in range(len(t)-1,-1,-1):   # the argument list is the last bracket group at depth 0
        d+=(t[i]==')')-(t[i]=='(')
        if t[i]=='(' and d==0: e=i; break
    return t[:e]
pt=[]; hl=[]; kl=[]; bad=0; tmp=L+'/pm/ua'; os.makedirs(tmp,exist_ok=True)
for a,p in rows:
    f=glob.glob(H+'/rebuild/src/compiled/01/*/*_%s.cpp'%a)[0]; b=open(f,'rb').read(); t=b.decode('latin1')
    if p not in se: print(a,p,'parent has no self line in HAND.tsv'); bad=1; continue
    old,new=se[p]; h=human(new); n=re.sub(r'(EH unwind funclet @ 0x[0-9A-Fa-f]{8} of ).*?( \(parent @)',lambda m:m[1]+h+m[2],t,count=1)
    if a in D:
        if t.count('(no code of its own).')==1: n=n.replace('(no code of its own).','(no code of its own). '+D[a])
        else: assert t.count('\n// Leaf:')==1,a; n=re.sub(r'(\r?\n// Leaf:)',lambda m:' '+D[a]+m[1],n,count=1)
    if n==t: print(a,p,'comment is right already: give a DESTROYS.tsv line'); bad=1; continue
    r='rebuild/'+f.split('/rebuild/',1)[1]; A=tmp+'/a'; B=tmp+'/b'; open(A,'wb').write(b); open(B,'wb').write(n.encode('latin1'))
    d=subprocess.run(['diff','-u',A,B],capture_output=True).stdout.decode('latin1').split('\n'); pt.append('diff --git a/%s b/%s\n--- a/%s\n+++ b/%s\n'%(r,r,r,r)+'\n'.join(d[2:]))
    if old==new: kl.append('\t'.join((a,k,'self','self','hand_port',new,a,'')))
    else: hl.append((a,'__ehhandler$'+old,'__ehhandler$'+new,'-'))
    for q in hand:
        if q[0]==p and q[0]!=q[-1]: hl.append((a,q[1],q[2],'-'))
    print(a,p,'same name' if old==new else 'renamed',h[:110])
print(len(rows),'rows',len(kl),'self lines',len(hl),'hand lines','OPEN' if bad else '')
if wr and not bad and rows:
    s={(q[0],q[1]) for q in hand}; open(K+'unw.patch','a').write(''.join(pt)); open(L+'/k/%s.patch'%k,'a').write(''.join(pt))
    open(K+'HAND.tsv','a').write(''.join('\t'.join(x)+'\n' for x in hl if (x[0],x[1]) not in s)); open(K+'KIT.tsv','a').write(''.join(x+'\n' for x in kl))
    m=open(K+'model.tsv').read().split()[1:] if os.path.exists(K+'model.tsv') else []; open(K+'model.tsv','w').write('row\n'+''.join(x+'\n' for x in sorted(set(m)|{r[0] for r in rows}))); print('written')
