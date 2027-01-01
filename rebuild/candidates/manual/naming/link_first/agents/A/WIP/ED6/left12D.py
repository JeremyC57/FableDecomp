"""left12D.py : follow-up lines in LEFT.tsv of C_ONE_12D (owner target X P reason) and in keep/ED6/LEFTOVERS.tsv; repeatable"""
import os
S=os.environ['S']; C='??8?$CBasicString@D@@QBE_NPBD@Z'; H='004115a0'
R=[(a,'the name is right; the pick-any copy has %d bytes and calls Compare, the home has 88 with Compare expanded; the row calls it. As at HEAD. 005a4cdd and 005a5b31 show the cure (inline specialisation in a speed region)'%n) for a,n in(('005a04f7',19),('0059b79a',19),('0065a075',22))]
p=S+'/codex_review/kits/C_ONE_12D/LEFT.tsv'; T=open(p).read(); n=''.join('\t'.join((a,H,C,C,w))+'\n' for a,w in R if a+'\t'+H not in T); open(p,'w').write(T.rstrip('\n')+'\n'+n)
p=S+'/keep/ED6/LEFTOVERS.tsv'; T=open(p).read(); m=''.join('\t'.join((H,'C_ONE_12D',C,'%s <%s>'%(C,a),'copy of another form',w))+'\n' for a,w in R if '<%s>\tcopy of another form'%a not in T); open(p,'w').write(T.rstrip('\n')+'\n'+m); print('LEFT lines',n.count('\n'),'LEFTOVERS lines',m.count('\n'))
