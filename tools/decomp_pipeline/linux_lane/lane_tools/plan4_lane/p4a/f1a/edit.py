# edit.py LIST : LIST lines "addr" (rows of c7/f1sel_info.tsv); letters-only respell (virtual / access / const) of the self in a copy under new/
import re, sys, os
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_p4a11'
info={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(S+'/p4a/c7/f1sel_info.tsv')}
def parse(m):
    # ?Meth@Cls@[NS@]@<acc><cv>... -> (meth, cls, accletter, cvletter)
    mm=re.match(r'^\?([^@?]+)@((?:[^@]+@)+)@([A-Z])([A-Z])',m)
    return mm.group(1), mm.group(2).split('@')[0], mm.group(3), mm.group(4)
ACC={'Q':'public','U':'public','I':'protected','M':'protected','A':'private','E':'private'}
out=open('list.txt','w')
for a in [l.split()[0] for l in open(sys.argv[1]) if l.strip()]:
    p=info[a]; hint=p[3]
    f=[x for x in os.listdir(W+'/rebuild/src/compiled/00/'+a[2:4]) if x.endswith('_'+a+'.cpp')][0]
    src=open(W+'/rebuild/src/compiled/00/'+a[2:4]+'/'+f).read()
    leaf=re.search(r'^// Leaf: (\S+)',src,re.M); old=leaf.group(1) if leaf else p[2]
    if not re.match(r'^\?[^@?]+@(?:[^@]+@)+@[A-Z][A-Z]',old): old=p[2]
    try: meth,cls,acc,cv=parse(hint); _,_,oacc,ocv=parse(old)
    except Exception: print(a,"PARSE",old,hint); continue
    virt=acc in 'UME'; const=cv=='B'
    # class body
    cm=list(re.finditer(r'^(\s*)(class|struct)\s+(?:__declspec\(\w+\)\s+)?'+re.escape(cls)+r'\b[^;{]*\{',src,re.M))
    if not cm: print(a,'NOCLASS',cls); continue
    st=cm[-1].end(); depth=1; i=st
    while depth: 
        c=src[i]; depth+= (c=='{')-(c=='}'); i+=1
    body=src[st:i-1]
    dm=list(re.finditer(r'^([ \t]*)((?:public:|private:|protected:)?\s*)((?:virtual\s+)?)([^;\n(]*?\b'+re.escape(meth)+r'\s*\([^;{]*?\))(\s*const)?\s*;',body,re.M))
    if len(dm)!=1: print(a,'DECL',len(dm)); continue
    d=dm[0]
    # current access at the decl
    cur='public' if cm[-1].group(2)=='struct' else 'private'
    for x in re.finditer(r'\b(public|private|protected)\s*:',body[:d.start(4)]): cur=x.group(1)
    want=ACC[acc]
    decl=('virtual ' if virt else '')+d.group(4)+(' const' if const else '')+';'
    if want!=cur: decl=want+': '+decl+' '+cur+':'
    nb=body[:d.start(2)]+(d.group(2) if want==cur else d.group(2))+decl+body[d.end():]
    new=src[:st]+nb+src[i-1:]
    # out-of-class definition const
    if const and not ocv=='B':
        dd=list(re.finditer(re.escape(cls)+r'::'+re.escape(meth)+r'\s*\(([^;{]*?)\)\s*(\{|\n)',new))
        if len(dd)!=1: print(a,'DEF',len(dd)); continue
        e=dd[0]; new=new[:e.end(1)+1]+' const'+new[e.end(1)+1:]
    if leaf: new=new[:leaf.start(1)]+hint+new[leaf.end(1):] if new[leaf.start(1):leaf.end(1)]==leaf.group(1) else new.replace('// Leaf: '+leaf.group(1),'// Leaf: '+hint,1)
    else: new=re.sub(r'^(//[^\n]*\n)','\\1// Leaf: '+hint.replace('\\','\\\\')+'\n',new,count=1)
    open('new/'+f,'w').write(new)
    out.write('%s %s %s\n'%(a,old,hint)); print(a,'ok',cur,'->',want,'virt' if virt else '','const' if const else '')
