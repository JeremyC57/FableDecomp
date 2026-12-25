# patchline.py KIT ROW TEXTLINE: append one line to the row source of a finished kit: in/, b/ and the kit's stage, with FILES.tsv (sha1, lines) kept true
import sys,glob,hashlib,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/'; K,r,x=sys.argv[1:4]; KD=L+'../../codex_review/kits/'+K
h=lambda b: hashlib.sha1(b).hexdigest()
for D in (KD,L+'b/'+K):
    F=D+'/FILES.tsv'; ls=open(F,newline='').read().split('\n'); n=0
    for i,l in enumerate(ls):
        c=l.split('\t')
        if c[0].startswith('rebuild/src/compiled/') and c[0].endswith('_'+r+'.cpp'):
            p=D+'/'+c[3]; b=open(p,'rb').read(); assert h(b)==c[1],('sha',p); nl=b'\r\n' if b'\r\n' in b else b'\n'
            old=int(c[2]); f=[len(b.splitlines()),b.count(b'\n')]; k=f.index(old)
            if x.encode() in b: print('already',p); continue
            b=b.rstrip(b'\r\n')+nl+nl+x.encode()+nl; open(p,'wb').write(b); c[1]=h(b); c[2]=str([len(b.splitlines()),b.count(b'\n')][k]); ls[i]='\t'.join(c); n+=1
    open(F,'w',newline='').write('\n'.join(ls)); print(D[-40:],n)
p=L+f'in/{K}/src/{r}.cpp'
if os.path.exists(p):
    t=open(p).read()
    if x not in t: open(p,'w').write(t.rstrip('\n')+'\n\n'+x+'\n')
else: print('no in/ source',r)
