import os,json,sys,collections,re
S=os.environ['S']; G=[l.rstrip('\n').split('\t') for l in open('w/UN/pilot.tsv') if l.strip()]; X=lambda a:'0x'+a.upper(); new=set(open('w/UN/new18').read().split()); thin=[a for g in G for a in g[1].replace(',',' ').split()]
L=[l.rstrip('\n').split('\t') for l in open('w/UN/changes.tsv')][1:]; cop=[a for a in thin if a not in new]; assert len(thin)==33 and len(cop)==23
t=open('w/UN/tests_run.txt').read(); ok=set(re.findall(r'^(00[0-9a-f]{6})\n   PASS with object',t,re.M)); assert new<=ok and set(cop)==set(re.findall(r'^(00[0-9a-f]{6})\n   PASS alone',t,re.M)),(new-ok)
B='@BIG@'
if os.path.exists('w/UN/big/mutall.end'):
    good=open('w/UN/big/good').read().split(); c=collections.Counter(); none=[]; v=w=0
    for a in good:
        p='w/UN/big/var_%s.tsv'%a; r=[l.split('\t')[5].strip() for l in open(p)] if os.path.exists(p) else []; v+=len(r); w+=sum(x.startswith('rej') for x in r); none+=[a] if not any(x.startswith('rej') for x in r) else []
    print('big',len(good),'changes',v,'rejected',w,'without one rejected',none); B='%d; %d of these reject at least one change'%(len(good),len(good)-len(none))
V=dict(TABLE='\n'.join('| %s | %s |'%(X(g[0]),', '.join(X(a) for a in g[1].replace(',',' ').split())) for g in G),MT=str(len(L)),MR=str(sum(l[5].startswith('rej') for l in L)),COPY=', '.join(X(a) for a in sorted(cop)),BIG=B,HC='41 rows measured, none changes from strong to pick-any or back.')
json.dump(V,open(S+'/keep/ED6/F7/vals_C_UNIT_1.json','w')); print(V['MT'],V['MR'],len(cop))
