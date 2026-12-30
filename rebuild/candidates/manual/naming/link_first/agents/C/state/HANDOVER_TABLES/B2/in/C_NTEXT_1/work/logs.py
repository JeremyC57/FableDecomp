"""logs.py : logs/ of the input from today's measurements in nt1/out (run after edit.py and all checks); controls.txt, localdefs.txt and onefile_6b.txt stay the accepted ones (same counts per row today)"""
import os,shutil
X=os.environ['X']+'/'; I=os.environ['I']+'/logs/'; A=os.environ['S']+'/lanes/CB3/aside_in_C_NTEXT_1/logs/'; rd=lambda p:open(p,encoding='utf-8',errors='replace').read()
shutil.rmtree(os.environ['I']+'/logs',1); os.makedirs(I)
def w(n,t):
    for q in(X+'ov/s/',X+'ov/t/',X+'ov/n/',X+'out6b/',X,os.environ['S']+'/'): t=t.replace(q,'')
    assert '/tmp/' not in t,(n,[l for l in t.split('\n') if '/tmp/' in l][:2]); open(I+n,'w').write(t)
for f in('controls.txt','localdefs.txt','onefile_6b.txt'): shutil.copy(A+f,I)
w('retail.tsv',rd(X+'out/retail.tsv')); w('tests.txt',''.join('%s %s\n'%(l.split('\t')[0],l.split('\t')[1]) for l in rd(X+'out/testchk.tsv').split('\n') if l)); w('copiesonly.tsv',rd(X+'out/copiesonly.tsv'))
w('step6b.txt','Step 6b (strongdef_check.py) on the trial objects, against the landed tree of the base.\n\n'+rd(X+'out/6b.txt')+'\n'+rd(X+'out6b/OUTSIDE_COPIES.txt')); w('orphans.txt',rd(X+'out3d/ORPHAN.txt'))
w('copies_head.txt',rd(X+'out/uk_h.txt')); w('copies_kit.txt',rd(X+'out/uk_n.txt')); w('class_tables.txt',rd(X+'out/vt.txt')); w('call_targets.txt',rd(X+'out/calltargets.txt'))
w('readers.txt','Rows whose source or test sees a changed header, by header; preprocessed text with the head\'s headers against the kit\'s (equiv_check.py): %d rows differ.\n'%len([l for l in rd(X+'out/equiv.tsv').split('\n') if l])+rd(X+'out/readers_count.txt')); print(sorted(os.listdir(I)))
