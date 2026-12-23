"""patchcut.py KIT : logs/edits.patch without the tests when it is over 390 KB (the tests stand whole in the kit's stage)"""
import re,os,sys
p=os.environ['KITS']+'/'+sys.argv[1]+'/logs/edits.patch'
if os.path.exists(p) and os.path.getsize(p)>390000:
    t=open(p,encoding='latin1',newline='').read(); P=re.split(r'(?m)^(?=diff --git )',t); Q=[x for x in P if not x.startswith('diff --git a/rebuild/tests/')]
    open(p,'w',encoding='latin1',newline='').write(''.join(Q)); print('edits.patch:',len(P)-1,'files ->',len(Q)-(not Q[0].startswith('diff')),os.path.getsize(p))
