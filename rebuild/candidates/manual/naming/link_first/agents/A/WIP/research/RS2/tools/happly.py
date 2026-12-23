#!/usr/bin/env python3
"""happly.py <out include dir> [header ...]: writes the shared headers with the proven virtual functions of the classes in work/hsites.pkl"""
import os,sys,re,pickle,collections,shutil
import virt,edit
S=os.environ['S']; W=S+'/wt_gen/'; R=S+'/research/RS2/work/'
ADDUSE={}
def insert_forwards(t,pos,v,classes,more=()):
    inc,fw,nested=edit.forwards(v,classes)
    fw+=['class %s;'%x for x in more]
    have=edit.strip(t[:pos])
    p=edit.outer(t,pos)
    # stay above a comment block and a template<> line that belong to the class
    lines=t[:p].split('\n')
    k=len(lines)-1
    while k>0 and re.match(r'\s*(//|template\s*<|/\*|\*)',lines[k-1]): k-=1
    p=len('\n'.join(lines[:k]))+(1 if k else 0)
    b=''.join(l+'\n' for l in inc if l not in t[:pos])+''.join(l+'\n' for l in fw)
    return t[:p]+b+t[p:],nested
ADD=pickle.load(open(R+'hadd.pkl','rb')) if os.path.exists(R+'hadd.pkl') else {}
def addm(t,c,l,ad):
    """constructors and functions that row-local models of the base declare and the shared class lacks (signatures from the PDB class record)"""
    a,o,e=edit.find(t,c,l); dflt='private' if t[a:a+5]=='class' else 'public'; b='\n// Functions the rows call on this class, as FableWin.pdb declares them.\n'; acc=None
    for ac,pr,tx in sorted(ad,key=lambda z:(z[0]!='public',z[0],z[2])):
        if ac!=acc: b+=ac+':\n'; acc=ac
        b+='    '+('static ' if pr=='static' else '')+tx+';\n'
    return t[:o+1]+b+dflt+':'+t[o+1:]
def main(out,only=None,extra=None):
    if extra is None: extra=pickle.load(open(R+'hextra.pkl','rb')) if os.path.exists(R+'hextra.pkl') else ()
    v=virt.V(); hs=pickle.load(open(R+'hsites.pkl','rb')); by=collections.defaultdict(list); log=[]
    for (f,l,c),z in hs.items(): by[f].append((l,c))
    for f,l,c in extra: by[f].append((l,c))
    for f,L in sorted(by.items()):
        if only and os.path.basename(f) not in only: continue
        t=open(W+f,encoding='utf-8',errors='surrogateescape',newline='').read(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
        for l,c in sorted(set(L),reverse=True):
            n,no=edit.rewrite(t,c,v,l,dtor=True)
            if n is None: log.append((f,c,no)); continue
            t=n
            ad=ADD.get(c)
            if ad: t=addm(t,c,l,ad)
            if no: log.append((f,c,no))
            a=edit.find(t,c,l)[0]
            t,nested=insert_forwards(t,a,v,[c],ADDUSE.get(c,()))
            nested={x for x in nested if x[1].rpartition('::')[0]!=c}
            if nested: log.append((f,c,'nested types '+str(nested)))
        d=os.path.join(out,f.replace('rebuild/include/','')); os.makedirs(os.path.dirname(d),exist_ok=True)
        open(d,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t.replace('\n','\r\n') if crlf else t)
    return log,v
if __name__=='__main__':
    for x in main(sys.argv[1],set(sys.argv[2:]))[0]: print(*x)
