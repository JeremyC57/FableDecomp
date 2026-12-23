# the 14 unwind funclet rows that include a changed parent: `// Leaf:` / `// Flags:` lines (as 0x01216230 has them) and the parent's pairs in HAND.tsv
import glob,re
B='/opt/fable_lane/p9_b4/'; PAR={'00ca6370':'012169f0 012169f8 01216a03 01216a0e 01216a19 01216a24 01216a32','00ca6a30':'01216ad0 01216ad8','00ca98e0':'01216d00','00ca7a20':'01216c00','00caa410':'01216dc0','00caaac0':'01216e60','00cabe00':'01217020'}
own={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:] for l in open(B+'k_d4/own.tsv')}
H=[l.split('\t') for l in open(B+'k_d4/HAND.tsv').read().splitlines()[1:]]; add=[]; rows=[]
RB=[l.rstrip('\n').split('\t') for l in open(B+'w2/rebuild/oracles/reloc_bindings.tsv')]
for p,fs in PAR.items():
    P=[(x[1],x[2],x[3]) for x in H if x[0]==p and x[1]!=x[2]]+([(own[p][0],own[p][1],p)] if own[p][0]!=own[p][1] else [])
    P+=[(q[0],own[q[1]][1],q[1]) for q in RB if len(q)>2 and p in re.split('[, ;]+',q[2]) and q[1]!=p and q[1] in own and q[0]!=own[q[1]][1] and q[0] not in [x[0] for x in P]]
    P=P or [(x[1],x[2],x[3]) for x in H if x[0]==p]
    for a in fs.split():
        t=open(glob.glob(B+'w2/rebuild/src/compiled/01/21/*_%s.cpp'%a)[0]).read().replace('\r',''); t=re.sub(r'^// (Leaf|Flags):[^\n]*\n','',t,flags=re.M)
        i=t.index('#include "../src/'); t=t[:i]+'// Leaf: %s\n// Flags: /O2 /Oy /W3 /EHsc\n'%own[p][1]+t[i:]; open(B+'k10/src/%s.cpp'%a,'w').write(t); rows.append(a); add+=[(a,)+x for x in P]
# the callee of the funclet itself (.text$x, which no parent line covers): the funclet at 0x01216AD0 calls ~CAutoLock 0x00CA48C0; 0x01216AD8 is the next one in the same object
add+=[(a,'??1CSectionLock_00ca6a30@@QAE@XZ','??1CAutoLock@@QAE@XZ','00ca48c0') for a in ('01216ad0','01216ad8')]
add+=[('01216d00','??1CAutoLock_00ca98e0@@QAE@XZ','??1CAutoLock@@QAE@XZ','00ca48c0')]
open(B+'k_d4/HAND.tsv','a').write(''.join('\t'.join(x)+'\n' for x in add)); open(B+'k10/rows_d4f.txt','w').write('\n'.join(open(B+'k10/rows_d4.txt').read().split()+rows)+'\n'); print(len(rows),len(add))
