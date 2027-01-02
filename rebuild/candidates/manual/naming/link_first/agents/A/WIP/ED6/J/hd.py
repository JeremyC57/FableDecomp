# units to compile for the double list at the head: changed since 29 December (file, or a repo header it reads through any path) and in the list; plus a sample
import os,re,sys,random,subprocess,collections
W=os.environ['W']+'/'; S=os.environ['S']; P={x[-12:-4]:x for x in open('w/J/cpps_now.txt').read().split()}
thin=set(x.strip()[-12:-4] for x in open('w/J/thinnow.txt')); chg={x.strip()[-12:-4] for x in open('w/J/chg.txt')}
hd=set(subprocess.run(['git','-C',W,'diff','--name-only','4390cc42b0','HEAD','--','rebuild/include'],capture_output=True,text=True).stdout.split()); print('headers changed',len(hd))
inc={}; I=re.compile(rb'^\s*#\s*include\s+["<]([^">]+)[">]',re.M)
def kids(f):
    if f not in inc:
        b=open(W+f,'rb').read(); R=[]
        for x in I.findall(b):
            x=x.decode('latin1')
            for c in (os.path.normpath('rebuild/include/'+x),os.path.normpath(os.path.dirname(f)+'/'+x)):
                if os.path.exists(W+c): R.append(c); break
        inc[f]=R
    return inc[f]
def reads(f):
    seen=set(); t=[f]
    while t:
        for k in kids(t.pop()):
            if k not in seen: seen.add(k); t.append(k)
    return seen
D=[l.rstrip('\n').split('\t') for l in open('w/J/ALLDUP.tsv',encoding='latin1')]; M=sorted({a for l in D if l[1]=='.text' for a in l[3].split()}); print('double functions',sum(l[1]=='.text' for l in D),'units in them',len(M))
c=collections.Counter(); todo=[]
for a in M:
    if a not in P: c['file gone']+=1; continue
    if a in thin: c['thin now']+=1; continue
    if a in chg: c['file changed']+=1; todo.append(a)
    elif reads(P[a])&hd: c['header changed']+=1; todo.append(a)
    else: c['unchanged']+=1
print(c); random.seed(7); R=sorted(random.sample(sorted(a for a in chg if a in P and a not in thin and a not in set(M)),300)); open('w/J/hd_todo.txt','w').write('\n'.join(todo)); open('w/J/hd_sample.txt','w').write('\n'.join(R)); print(len(todo),'to compile')
