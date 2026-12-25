# count.py: out/noname_count.tsv from now.tsv (ana.py), the tried drafts and their state
import os,collections
L=os.environ['L']; R=[l.rstrip('\n').split('\t') for l in open(L+'/nv/nn/now.tsv')][1:]; ok=set(open(L+'/nv/nn/ok.rows').read().split()); D=set(open(L+'/nv/nn/d.rows').read().split()); st={l.split()[0]:l.split(None,1)[1].strip() for l in open(L+'/nv/nn/try.txt') if len(l.split())>1}
N3=set('00453e51 004d97ce 00710900 0071ee70 00811be0 00820e20 008fddaa 008fe880 009825c0 00a87140 00bcbea0'.split())
Rn=collections.defaultdict(list); [Rn[r[0]].append(r) for r in R]; out=['row\tFable.exe calls\tname in the copy\tcopy\tcure\tplace of the line\tmeasured\tholder\tkit']; n=collections.Counter(); old={l.split('\t')[0] for l in open(L+'/out/noname_count.v1.tsv')}-{'row'}
for a,rs in sorted(Rn.items()):
    tg={r[1][:8] for r in rs}; h='C' if rs[0][7]=='?' else rs[0][7]; pl={r[6] for r in rs}-{''}
    if a in ok: k,m='C_NONAME_1 or _2','plain cure in the row, tried: OK'
    elif tg=={'00cbd510'}: k,m='own kit, CLevelScriptBase.h','line in a shared header'
    elif '0047cf3f' in tg: k,m="ED1's SIG_1",'the called function has a wrong name'
    elif tg&N3: k,m='C_NONAME_3','the called function has a wrong name'
    elif pl: k,m='C_NONAME_2','line to drop, '+('in a header' if pl!={'row'} else 'in the row; own function '+('changes' if st[a]!='SAME' else 'same, but another copy stays wrong') if a in st else 'in the row, other form')
    else: k,m='later','read one by one'
    n[k]+=1
    for r in rs: out.append('\t'.join((a,r[1],r[2],r[4],r[5],r[6],m,h,k)))
open(L+'/out/noname_count.tsv','w').write('\n'.join(out)+'\n'); print(n,sum(n.values())); gone=sorted(old-set(Rn)); print('no work',len(gone),' '.join(gone)); open(L+'/nv/q/gone.txt','w').write('\n'.join(gone)+'\n')
