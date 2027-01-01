"""mktables.py : C_TRADE_1.tsv, HAND.tsv, MODEL.tsv"""
import os
K=os.environ['L']+'/kit_C_TRADE_1/'; open(K+'C_TRADE_1.tsv','w').write(open(os.environ['L']+'/kit_C_FRONTEND_1/C_FRONTEND_1.tsv').read().split('\n')[0]+'\n')
H=[]; M=[('005a04f7','the unit: 23 functions and the 14 strings of tc_inventory_trade.cpp; new test on the object')]
for l in open(K+'leaf.txt'):
    a=l.split()[0]
    if a!='005a04f7': M.append((a,'becomes a thin row of the unit 0x005A04F7; new comment head; '+('its test runs the unit\'s object' if a=='005af64e' else 'new test on the unit\'s object')))
for l in open(K+'strings_28.tsv'):
    if not l.startswith('0121'): continue
    s,e,nn=l.split('\t')[:3]; n1,n2=nn.split(); H+=[(s,'_$E1',n1,s),(s,'_$E2',n2,e),(e,'_$E2',n2,e)]; M+=[(x,'becomes a thin row of the unit 0x005A04F7; new comment head; new test on the unit\'s object') for x in(s,e)]
open(K+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(x)+'\n' for x in H)); open(K+'MODEL.tsv','w').write('row\tedit\n'+''.join('\t'.join(x)+'\n' for x in M)); print(len(H),len(M))
