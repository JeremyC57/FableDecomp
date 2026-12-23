"""lists.py: libpk container members: each typed list gets its own list class between CTypedListBase and the container, so that the EH code calls that
class's destructor (the function retail has there)"""
import sys; ARG=sys.argv[1:]; sys.argv=sys.argv[:1]
import cstate
from cstate import F,CA,SI,cat,newname
from ccrow import *
import re,proof,difflib,copies,collections
JOB=collections.defaultdict(list)     # row -> [(entry, target address, X symbol, sec, off)]
for q in F:
    i=int(q[0])
    if cat(q)=='helperdtor' and q[3]>='00c00000' and q[3]<'00c80000' and re.match(r'\?\?1T@@',q[5]):
        for s in SI[i]: JOB[s[3]].append((i,q[3],s[2],int(s[4]),int(s[5],16)))
def calls_in_order(o,pred):
    r=[]
    for sec in range(1,len(o.secs)+1):
        for ra,si,rt in sorted(o.relocs(sec)):
            n=o.syms[si][0]
            if rt==0x14 and pred(n): r.append((sec,ra,n))
    return r
def copies_side(o,x):
    # a call inside a pick-any destructor copy (??1.. / ??_G..)
    return any(s==x[0] and n.startswith('??') for n,s,v,c,f in o.syms.values() if c in(2,3))
def rootname(x): return re.match(r'\?\?1(\w+)@@',x).group(1)
if __name__=='__main__':
    for a,js in sorted(JOB.items()):
        if ARG and a not in ARG: continue
        X=js[0][2]; R=rootname(X); O=t=open(src[a],encoding='utf-8',errors='surrogateescape').read()
        m=re.search(r'(struct|class) %s\s*\{'%R,t); assert m,(a,R)
        # the root's constructor argument
        e=t.index('\n};',m.end()); body=t[m.end():e]
        ct=re.search(r'\b%s\(([^)]*)\)'%R,re.sub(r'//[^\n]*','',body).replace('~'+R,'~~')); arg=ct.group(1).strip() if ct else None
        an=re.search(r'(\w+)$',arg).group(1) if arg else ''
        virt='virtual ' if re.search(r'virtual\s+~%s'%R,body) else ''
        v0=re.search(r'virtual void (\w+)\(\)',body)
        cs=[(x.group(1),x.group(2)) for x in re.finditer(r'(struct|class)\s+(?:__declspec\(\w+\)\s+)?(\w+)\s*:\s*(?:public\s+)?%s\b'%R,t)]
        mid=''; u=t
        for kw,c in cs:
            x='XLIST_'+c
            mid+='struct %s : %s {   // the typed list below %s\n'%(x,R,c)
            if arg: mid+='    %s(%s) : %s(%s) { }\n'%(x,arg,R,an)
            mid+=('' if virt else '    virtual void v00();\n')+'    %s~%s() { }\n};\n'%(virt,x)
        k=re.search(r'(struct|class)\s+(?:__declspec\(\w+\)\s+)?%s\s*:'%cs[0][1],u).start()
        u=u[:k]+mid+u[k:]
        for kw,c in cs:
            u=re.sub(r'((?:struct|class)\s+(?:__declspec\(\w+\)\s+)?%s\s*:\s*(?:public\s+)?)%s\b'%(c,R),lambda m:m.group(1)+'XLIST_'+c,u)
            u=re.sub(r'(\b%s\([^)]*\)\s*:\s*)%s\('%(c,R),lambda m:m.group(1)+'XLIST_%s('%c,u)
        o0,e0=compile(a,O,'lists0'); o,e=compile(a,u,'lists')
        if not o or not o0: print(a,'not compiled',e[:2],e0[:1]); proof.note('lists',a,'typed list class per member','no',str(e)[-160:],'',''); continue
        old=calls_in_order(o0,lambda n:n==X); new=calls_in_order(o,lambda n:n.startswith('??1XLIST_'))
        tg={}
        js.sort(key=lambda j:(j[3],j[4])); 
        # the snapshot object and o0 are the same source: pair by order
        if len(new)!=len(old): new=calls_in_order(o,lambda n:n.startswith('??1XLIST_')); new=[x for x in new if not copies_side(o,x)]; old=[x for x in old if not copies_side(o0,x)]
        if not(len(js)<=len(old)==len(new)): print(a,'pairing',len(js),len(old),len(new),[n for _,_,n in new]); proof.note('lists',a,'typed list class per member','yes','pairing','',''); continue
        ren={}
        by={(s,f):t_ for _,t_,_,s,f in js}; bad=''
        for (s,ra,_),(s1,r1,n) in zip(old,new):
            t_=by.get((s,ra))
            if not t_: continue
            y=newname(t_); c=re.match(r'\?\?1(\w+)@@',y).group(1)
            if ren.setdefault(n[3:].split('@')[0],c)!=c: bad='two targets for one member'
        left=[c for _,c in cs if 'XLIST_'+c not in ren]
        w=u
        for x,c in ren.items(): w=re.sub(r'\b%s\b'%x,c,w)
        for c in left: # container that no entry names: no list class of its own
            w=re.sub(r'struct XLIST_%s : .*?\n\};\n'%c,'',w,flags=re.S).replace('XLIST_'+c,R)
        w0=w
        if R!='CTypedListBase' and 'CTypedListBase' not in w: w=re.sub(r'\b%s\b'%R,'CTypedListBase',w)
        o,e=compile(a,w,'lists')
        if not o and w!=w0: w=w0; o,e=compile(a,w,'lists')   # a header has that class: keep the row's root
        if not o: print(a,'not compiled 2',e[:2]); proof.note('lists',a,'typed list class per member','no',str(e)[-160:],'',''); continue
        own=proof.check(a,o); cps=[]
        copies._o['l']=o
        for x,c in ren.items():
            home=[t_ for _,t_,_,_,_ in js if newname(t_)=='??1%s@@UAE@XZ'%c]
            for n in ('??1%s@@QAE@XZ'%c,'??1%s@@UAE@XZ'%c):
                if copies.func(o,n): cps.append('%s copy v %s: %s'%(n,home[0] if home else '?',copies.cmp('l',n,int(home[0],16))[0] if home else ''))
        print(a,own[:80],bad,'| members',len(cs),'given',len(ren),'|',cps[:9])
        proof.note('lists',a,'typed list class per member','yes',own+(' '+bad if bad else ''),' ; '.join(cps),'patches/%s.lists.diff'%a)
        open(ME+'/patches/%s.lists.diff'%a,'w',errors='surrogateescape').write(''.join(difflib.unified_diff(O.splitlines(1),w.splitlines(1),'a/'+os.path.relpath(src[a],W),'b/'+os.path.relpath(src[a],W))))
    proof.save()
