"""droprow.py KDIR ADDR.. : take rows out of a built kit whose table lines name no other row (OWNERS, FILES, SELF_SYMBOLS, TABLE_CHANGES, ..., stage, objects, edits.patch, the KDIR lists); stops when a table line names a dropped and a kept row"""
import sys,os,re,shutil,glob
B='LANEROOT/p9_b4/'; K=B+sys.argv[1]+'/'; D=set(sys.argv[2:]); R=K+'out/'; AD=re.compile(r'(?<![0-9a-zA-Z@$?])(0[01][0-9a-f]{6})(?![0-9a-zA-Z])')
kit=set(open(K+'rows.txt').read().split()); assert D<=kit,D-kit
def filt(p,keep):
    if not os.path.exists(p): return
    L=open(p,errors='surrogateescape').read().split('\n'); O=[l for l in L if keep(l)]
    if len(O)!=len(L): open(p,'w',errors='surrogateescape').write('\n'.join(O)); print(os.path.relpath(p,B),len(L)-len(O))
def own(l):
    q=l.split('\t'); return q[0] in D
def tab(l):   # TABLE_CHANGES: action symbol target owners reason
    q=l.split('\t')
    if len(q)<4: return False
    o=set(re.findall(r'[0-9a-f]{8}',q[3])); 
    if o & D:
        if o-D: sys.exit('STOP mixed line '+l[:300])
        return True
    return False
for f in ('rows.txt','ROWS.txt','OWNERS.tsv','SELF_SYMBOLS.tsv','LEAFEQ.tsv','EXPECTED_MOVES.tsv','OPTION_S.tsv','HDR_AS_HEAD.txt','PK_DEBT.tsv','LEFT.tsv','BOUNDS.tsv','RESIDUAL_OK.tsv'): filt(R+f,lambda l:not own(l))
filt(R+'FILES.tsv',lambda l:not re.search(r'_(%s)(_test)?\.cpp\t'%'|'.join(D),l.split('\t')[0]+'\t'))
filt(R+'TABLE_CHANGES.tsv',lambda l:not tab(l)); filt(R+'RENAME.tsv',lambda l:not(len(l.split('\t'))>2 and l.split('\t')[2] in D)); filt(R+'RENAMED.tsv',lambda l:l.split('\t')[-1] not in D)
filt(R+'DESCRIPTIVE.tsv',lambda l:not(len(l.split('\t'))>1 and l.split('\t')[1] in D))
for a in D:
    for p in glob.glob(R+'stage/**/*_%s*.cpp'%a,recursive=True)+glob.glob(R+'_work/obj/%s.*'%a)+glob.glob(K+'[nh]/%s.obj'%a): os.remove(p); print('removed',os.path.relpath(p,B))
for f in ('rows.txt','srcs.txt','own.tsv','homes.txt','MOVES.tsv','HAND.tsv','KIT.tsv'): filt(K+f,lambda l:not own(l) and not(f=='KIT.tsv' and len(l.split('\t'))>6 and l.split('\t')[6] in D))
p=K+'edits.patch'; P=re.split(r'(?m)^(?=diff --git )',open(p,errors='surrogateescape').read()); O=[x for x in P if not re.match(r'diff --git \S*_(%s)(_test)?\.cpp '%'|'.join(D),x)]; print('patch blocks',len(P)-len(O)); open(p,'w',errors='surrogateescape').write(''.join(O))
for r,_,F in os.walk(R):
    if '_work' in r: continue
    for f in F:
        t=open(os.path.join(r,f),errors='replace').read()
        for a in D:
            if a in t: print('still named:',a,os.path.relpath(os.path.join(r,f),R),[l[:140] for l in t.split('\n') if a in l][:2])
