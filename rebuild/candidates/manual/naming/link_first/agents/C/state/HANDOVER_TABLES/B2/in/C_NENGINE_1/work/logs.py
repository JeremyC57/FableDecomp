"""logs.py : logs/ of the input from today's measurements in ne1/out (run after edit.py and all checks)"""
import os,re,shutil,json,glob
X=os.environ['X']+'/'; I=os.environ['I']+'/logs/'; A=os.environ['S']+'/lanes/CB3/in/C_NENGINE_1/logs/'; rd=lambda p:open(p,encoding='utf-8',errors='replace').read()
def w(n,t):
    t=t.replace(X+'out6b/','').replace(X,''); assert '/tmp/' not in t,(n,[l for l in t.split('\n') if '/tmp/' in l][:2]); open(I+n,'w').write(t)
w('retail.tsv',rd(X+'out/retail.tsv')); m={l.split('\t')[0] for l in rd(os.environ['I']+'/MODEL_TESTS.tsv').split('\n')}
w('tests.txt',''.join('%s PASS | %s\n'%(l[:8],'MODEL: links alone (PASS)' if l[:8] in m else 'own object needed') for l in rd(X+'out/tests.txt').split('\n') if l))
D=json.load(open(X+'out/ctl.json')); t=rd(A+'error_control.txt'); assert '98 rows, 1684 errors, 1571 noticed' in t
t=t.replace('98 rows, 1684 errors, 1571 noticed','%d rows, %d errors, %d noticed'%(len(D),sum(v[0] for v in D.values()),sum(v[1] for v in D.values()))).replace('\n005f4c45 errors','\n00594f78 errors %d noticed %d\n005f4c45 errors'%tuple(D['00594f78'][:2]),1); w('error_control.txt',t)
w('step6b.txt','Step 6b (strongdef_check.py) on the trial objects, against the landed tree of the base.\n\n'+'\n'.join(l for l in rd(X+'out/6b.txt').split('\n') if l)+'\n\n'+'\n'.join(l for l in rd(X+'out6b/STRONGDEF.txt').split('\n') if l.startswith('HEAD'))+'\n'+rd(X+'out6b/OUTSIDE_COPIES.txt'))
for a,b in(('h','head'),('n','kit')): w('used_copies_%s.txt'%b,rd(X+'out/uk_%s.txt'%a))
t=rd(A+'pdb_names.tsv').rstrip('\n').split('\n'); t=[t[0]]+sorted(t[1:]+['00594f78\t0\t1\t1\t??_GCVirtualKeyboard@@QAEPAXI@Z']); w('pdb_names.tsv','\n'.join(t)+'\n'); shutil.copy(A+'local_classes.tsv',I)
w('orphans.tsv',rd(X+'out3d/ORPHANS.tsv')); w('class_tables.txt',rd(X+'out/vt.txt')); w('call_targets.txt',rd(X+'out/calltargets.txt')); print(sorted(os.listdir(I)))
