# vtrec.py : VT_ACCEPT.tsv and logs/vt_ROW.expected of C_STREAMCTOR_1 from r/C_STREAMCTOR_1/vt6/now_ROW.txt (vtgate2 on the object of 0x00993B50, which every row of the kit has)
import os,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_STREAMCTOR_1/'; X=S+'lanes/CB2/extra/C_STREAMCTOR_1/'
rows=open(R+'in.txt').read().split(); base=None; o=['address\tverdict']
for a in rows:
    f=R+'vt6/now_%s.txt'%a
    if not os.path.exists(f): print('missing',a); continue
    t=[re.sub(r'^[0-9a-f]{8}\.obj',a+'.obj',l) for l in open(f).read().split('\n') if l and not l.startswith('VTG_EXTRA')]
    k=[re.sub(r'^[0-9a-f]{8}\.obj ','',l) for l in t if not re.match(r'\s*\d+ OK ',l)]; base=base or k
    if k!=base: print('other verdict',a)
    open(X+'logs/vt_%s.expected'%a,'w').write('\n'.join(t)+'\n')
    o.append(a+'\t??_7CMemoryDataInputStream@@6B@ 0x0123675C, slot 0: the object holds its own pick-any copy of ??_GCMemoryDataInputStream@@UAEPAXI@Z with 36 bytes (~CDataStream expanded), the home 0x00485420 has 30; the only wrong line of all tables. Owner 2026-12-26 "Allow both if retail supports them"; line of rebuild/oracles/slot_copy.tsv written by the coordinator. Open work')
open(X+'VT_ACCEPT.tsv','w').write('\n'.join(o)+'\n'); print(len(o)-1,'records, wrong lines',sum(' BAD ' in l and l.startswith('  ') for l in base))
