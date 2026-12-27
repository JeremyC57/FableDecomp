"""ovnames.py KIT: the rows of KIT that stand in other open drafts (pm/overlap.now): the Leaf line of each draft against the kit's own name. Prints only the rows with another name."""
import os,re,sys,glob
L=os.environ['L'];S=os.environ['S'];K=sys.argv[1]
own={}
for l in open(f'{L}/k/{K}/HAND.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[0]==q[3]: own[q[0]]=q[2]
def leaves_patch(f):
    r={};a=None
    for l in open(f,errors='replace'):
        m=re.match(r'\+\+\+ b/\S*rebuild/src/compiled/\S*_([0-9a-f]{8})\.cpp',l)
        if l.startswith('+++ '): a=m[1] if m else None
        m=re.match(r'([+ ])// Leaf: (\S+)',l)
        if a and m: r[a]=m[2]
    return r
pairs={}
for l in open(L+'/pm/overlap.now'):
    if ' | ' not in l or 'CB1:'+K+' ' not in l: continue
    ks,rs=l.rstrip('\n').split(' | ')
    for k in ks.split(' + '):
        b,n=k.split(':',1)
        if n!=K:
            for a in rs.split():
                if re.fullmatch('[0-9a-f]{8}',a): pairs.setdefault((b,n),set()).add(a)
import subprocess
head={}
def hl(a):
    if a not in head:
        f=glob.glob(f'{S}/wt_coord/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp'); m=re.search(r'// Leaf: (\S+)',open(f[0],errors='replace').read()) if f else None; head[a]=m[1] if m else '-'
    return head[a]
tot=diff=miss=0
for (b,n),rows in sorted(pairs.items()):
    d=f'{S}/lanes/{b}/in/{n}/' if b in('CB3','CB4') else (f'{S}/lanes/CB2/r/{n}/' if b=='CB2' else ''); lv={}
    for f in ([d+'patch'] if os.path.exists(d+'patch') else [])+glob.glob(d+'*.patch'): lv.update(leaves_patch(f))
    for p,_,fs in os.walk(d):
        if '/head' in p or '/old' in p or 'keep' in p: continue
        for x in fs:
            m=re.search(r'([0-9a-f]{8})\.cpp$',x)
            if m and m[1] in rows:
                t=re.search(r'// Leaf: (\S+)',open(p+'/'+x,errors='replace').read())
                if t: lv[m[1]]=t[1]
    for f in glob.glob(d+'HAND*.tsv'):
        for l in open(f,errors='replace'):
            q=l.rstrip('\n').split('\t')
            if len(q)>3 and q[0]==q[3] and q[0] in rows: lv[q[0]]=q[2]
    for a in sorted(rows):
        tot+=1; o=own.get(a) or hl(a)
        if a not in lv: miss+=1; print('NONAME',n,a,'(draft changes the row without a name of its own)'); continue
        if lv[a]!=o: diff+=1; print('DIFF',n,a,'\n    draft',lv[a],'\n    kit  ',o)
print(K,'pairs',tot,'other name',diff,'no name in the draft',miss)
