"""logs.py : logs/ of the input from today's measurements in nm24/out (run after edit.py and all checks); marks.log, thin_a868.log and the localdefs lists are the accepted ones of x24"""
import os,shutil,re
X=os.environ['X']+'/'; I=os.environ['I']+'/logs/'; B=os.environ['L']+'/x24/'; rd=lambda p:open(p,encoding='utf-8',errors='replace').read()
shutil.rmtree(os.environ['I']+'/logs',1); os.makedirs(I)
def w(n,t):
    for q in(X+'ov/s/',X+'ov/t/',X+'ov/n/',X+'out6b/',X,os.environ['S']+'/'): t=t.replace(q,'')
    assert '/tmp/' not in t and 'scratchpad' not in t,(n,[l for l in t.split('\n') if '/tmp/' in l or 'scratchpad' in l][:2]); open(I+n,'w').write(t)
for f in('marks.log','thin_a868.log','localdefs.txt','localdefs_head.txt'): w(f,rd(B+f))
w('retail.tsv',rd(X+'out/retail.tsv')); w('tests.txt',''.join('%s %s\n'%(l.split('\t')[0],l.split('\t')[1]) for l in rd(X+'out/testchk.tsv').split('\n') if l)); w('copiesonly.tsv',rd(X+'out/copiesonly.tsv'))
c=rd(X+'out/ctl.log'); n=[re.search(r'(\d+) of (\d+) errors noticed \d+ s',l) for l in c.split('\n')]; n=[m for m in n if m]; c='\n'.join(l for l in c.split('\n') if 'CTLXDONE' not in l and l and l!='CTLDONE')+'\n%d rows, %d of %d errors noticed\n'%(len(n),sum(int(m[1]) for m in n),sum(int(m[2]) for m in n)); w('ctl.log',c); print(c.split('\n')[-2])
w('ctls.log',rd(X+'out/ctls.log').replace('CTLSALLDONE\n','')); w('miss.tsv',rd(X+'ov/cx/miss.tsv'))
w('step6b.txt','Step 6b (strongdef_check.py) on the trial objects, against the landed tree of the base.\n\n'+rd(X+'out/6b_head.txt')+'\nThe same with the text of 0x0065B854 that C_NENGINE_1 brings.\n\n'+rd(X+'out/6b_ne1.txt')); w('orphans.txt',rd(X+'out3d/ORPHAN.txt'))
w('copies_head.txt',rd(X+'out/uk_h.txt')); w('copies_kit.txt',rd(X+'out/uk_n.txt')); w('class_tables.txt',rd(X+'out/vt.txt')); w('call_targets.txt',rd(X+'out/calltargets.txt'))
w('readers.txt','Rows whose source or test sees a changed header, by header; preprocessed text with the head\'s headers against the kit\'s (equiv_check.py): %d rows differ.\n'%len([l for l in rd(X+'out/equiv.tsv').split('\n') if l])+rd(X+'out/readers_count.txt')); print(sorted(os.listdir(I)))
