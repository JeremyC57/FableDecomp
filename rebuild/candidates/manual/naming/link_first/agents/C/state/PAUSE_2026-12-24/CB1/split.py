import os,re,sys,csv
sys.path.insert(0,os.environ['L']+'/t')
K=os.environ['KITS']+'/C_ENGNAMES_1/'; D='00aa7370 00b83fa0 00aac7d0 00ac61f0 00af21e0 00af7a90 00af7b40 00b2ee00 00b4a480 00b4a4a0 00b6cab0 00b7ee60 00bb6710 00bcbe80 00bcd7a0 00bdaec0 00bdaf60 00bcbea0 00bcd7c0'.split()
def rd(f): return [l.split('\t') for l in open(K+f).read().rstrip('\n').split('\n')]
rn=rd('RENAME.tsv')[1:]; tc=rd('TABLE_CHANGES.tsv'); rows=open(K+'rows.txt').read().split(); keep=[r for r in rows if r not in D]
print(len(rows),len(keep))
newk={}; [newk.setdefault(r[1],set()).add(r[2]) for r in rn if r[2] in keep]; oldd={}; [oldd.setdefault(r[0],set()).add(r[2]) for r in rn if r[2] in D]
for q in tc[1:]:
    if q[3] in D and q[0]=='add' and q[1] in newk: print('ADD needed by kept',newk[q[1]],q)
    if q[3] in D and q[0]=='add' and q[1] not in newk: pass
    if q[3] not in D and q[0]=='delete' and q[1] in oldd: print('DELETE not valid',oldd[q[1]],q)
    if q[3] in D and q[0]=='delete' and any(r[0]==q[1] and r[2] in keep for r in rn): print('kept row also respells',q)
print('kept thin',[r for r in keep if r in {x[0] for x in rd('OPTION_S.tsv')[1:]}])
mv=rd('EXPECTED_MOVES.tsv')
tk={q[2] for q in tc[1:] if q[3] in keep}; td={q[2] for q in tc[1:] if q[3] in D}
for m in mv[1:]:
    if m[0] not in keep and m[0] not in D: print('callee move',m, 'kept' if m[0] in tk else '', 'dropped' if m[0] in td else '')
