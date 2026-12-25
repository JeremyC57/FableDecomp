"""vtopt.py CLASS...: writes work/ov/engine/<header> = the shared header of the class with the switch FABLE_RETAIL_VT_<CLASS> (off by default): under it stand
the virtual functions of the PDB class record in their order; declarations of the header that they replace are switched off by it. With the switch off the text
the compiler sees is the same, and the asserts behind the insertion keep their line number. A class over another opt-in class switches that one on too."""
import os,re,sys,inspect,pickle
import edit
S=os.environ['S']; W=S+'/wt_gen/'; R=S+'/research/RS2/work/'; I=W+'rebuild/include/'
src=inspect.getsource(edit.rewrite); k=src.index('    # cut from the end'); ns=dict(edit.__dict__); exec(src[:k].replace('def rewrite(','def blk_of(')+"    return (a,o,e,blk,sorted({(x[1],x[2]) for x in dele}),s),notes\n",ns); blk_of=ns['blk_of']
sw=lambda c:'FABLE_RETAIL_VT_'+c.replace('::','_').upper()
DT={'::'.join(reversed(re.match(r'\?\?1(.*?)@@',l.split('\t')[1])[1].split('@'))) for l in open(S+'/lanes/LK2/lp4/self.tsv') if re.search(r'\t\?\?1[\w@]+@@',l)}      # classes whose destructor is a function of its own in Fable.exe
def macro_in(h):
    p=R+'ov/'+h; return open(p if os.path.exists(p) else I+h,encoding='utf-8',errors='surrogateescape',newline='').read()
def optin(c,h,V,basesw=()):
    t=macro_in(h); crlf='\r\n' in t; t=t.replace('\r\n','\n'); old=t; M=sw(c)
    if M in t: return 'has it'
    cl=c.split('::')[-1]; f=edit.finds(t,cl)
    if not f: return 'no definition'
    done=0
    for g in sorted(f,reverse=True):                     # every branch that defines the class
        ln=t.count('\n',0,g[0])+1
        z,no=blk_of(t,cl if c==cl else c,V,ln,dtor=c in DT)
        if z is None: return no
        a,o,e,blk,dele,s=z
        # the constructors of the class record, unless the header declares them without a condition or with a body
        r=V.rec(c); have=[x for x in edit.items(t,o,e)[1] if x[0]=='member' and edit.fname(s[x[1]:x[2]])==cl and '~' not in s[x[1]:x[2]].split('(')[0]]
        ct=[m for m in (r[1] if r else []) if m['name']==cl and not m['artificial'] and m['prop']=='' and not re.search(r'\(\s*const\s+(\w+::)*'+cl+r'\s*&',m['text'])]
        if ct and not any(not x[3] or x[4]=='body' for x in have):
            dele=sorted(set(dele)|{(x[1],x[2]) for x in have if edit.nargs(s[x[1]:x[2]]) in {edit.nargs(m['text']) for m in ct}})
            i=blk.index('\n',blk.index('//'))+1; l=''; ac=None
            for m in ct:
                if m['access']!=ac: l+=m['access']+':\n'; ac=m['access']
                l+='    '+m['text']+';\n'
            if not re.match(r'\s*(public|protected|private):',blk[i:]): l+=('private' if t[a:a+5]=='class' else 'public')+':\n'
            blk=blk[:i]+l+blk[i:]
        for b,q in reversed(dele):
            le=t.find('\n',q); ls=t.rfind('\n',0,b)+1
            whole=t[ls:b].strip()=='' and re.match(r'\s*(//.*)?$',t[q:le])
            b2,q2=(ls,le+1) if whole else (b,q)
            t=t[:b2]+('' if whole else '\n')+f'#ifndef {M}\n'+t[b2:q2]+('' if whole else '\n')+'#endif\n'+t[q2:]
        blk=blk.strip('\n').replace('// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).','// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.')
        t=t[:o+1]+f'\n#ifdef {M}\n{blk}\n#endif'+('' if re.match(r'[ \t]*\n',t[o+1:]) else '\n')+t[o+1:]
        inc,fw,_=edit.forwards(V,[c]); done+=1
        if inc or fw:
            p=edit.outer(t,a); p=t.rfind('\n',0,p)+1; t=t[:p]+f'#ifdef {M}\n'+'\n'.join(inc+fw)+'\n#endif\n'+t[p:]
    if basesw:                                          # behind the include guard: the switch of the base
        m=re.search(r'^#define FABLE_ENGINE_\w+_H[^\n]*\n',t,re.M) or re.search(r'^#pragma once[^\n]*\n',t,re.M)
        t=t[:m.end()]+f'#ifdef {M}\n'+''.join(f'#ifndef {b}\n#define {b}\n#endif\n' for b in basesw)+'#endif\n'+t[m.end():]
    ol=old.split('\n')
    def at(m):
        l=m.group(0); n=[i+1 for i,x in enumerate(ol) if x==l]
        return l.replace('FABLE_STATIC_ASSERT(','FABLE_STATIC_ASSERT_AT(%d, '%n[0],1) if len(n)==1 and '#define' not in l else l
    t=re.sub(r'^.*FABLE_STATIC_ASSERT\([^\n]*',at,t,flags=re.M)
    p=R+'ov/'+h; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t.replace('\n','\r\n') if crlf else t); return 'ok %d'%done
if __name__=='__main__':
    import virt
    V=virt.V(); rc=pickle.load(open(R+'recipes.pkl','rb'))
    for c in sys.argv[1:]:
        n=c.split('::'); h='engine/%s.h'%'_'.join(n); h=h if os.path.exists(I+h) else 'engine/%s.h'%n[-1]
        if not os.path.exists(I+h): print(c,'no header'); continue
        r=V.rec(c); b=[sw(x) for x,_ in (r[0] if r else []) if os.path.exists(R+'ov/engine/%s.h'%x.replace('::','_')) and sw(x) in macro_in('engine/%s.h'%x.replace('::','_'))]
        print(c,h,optin(c,h,V,b))
