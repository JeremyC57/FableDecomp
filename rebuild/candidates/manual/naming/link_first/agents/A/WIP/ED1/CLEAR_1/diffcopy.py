"""diffcopy.py KITDIR : after the build: DIFFCOPY_REF.tsv / DIFFCOPY_OK.txt for the three landed rows whose code uses a differing copy, and the emitter phrase in T3_ADD.tsv"""
import os,re,sys
K=sys.argv[1]; N={l.split('\t')[0]:l.split('\t')[5] for l in open(os.environ['KEEP']+'/CLEAR_1/E1_CLEAR_1.tsv') if l.count('\t')>5}
E8='heap blocks are 8-byte aligned, so a root pointer AND 4 is 0 like AND 0'; E3='the test then reads the header pointer, which is never null, so an empty tree is cleared again to the values it has'
X=[('004ab570','005ad305',41,51,60,'3/3 3/3','6 / 7','+1a and dword ptr [eax + 4], 0: '+E8),
('00528340','00524290',80,51,120,'3/3 7/7','11 / 12','+3 mov eax, dword ptr [edi + 4]: '+E3),
('007ace20','00cbfb7d',41,51,60,'3/3 3/3','6 / 7','+1a and dword ptr [eax + 4], 0: '+E8)]
R=['home\trow\tsymbol\treason']; O=['Differing copies of homes of this kit that stay, all "same behaviour" (owner, 2026-12-23: harmless copies may stay). Each copy is in its object at HEAD under this name; the kit does not change that object.','Shown with agents/B/state/emu_valid.py on ordered trees of 0 to 9 nodes, control included. 0x00524290: 60 of the 120 runs with an empty tree whose count is not zero, for the branch that a real tree never takes.']
for h,c,cs,hs,n,b,m,w in X:
    R.append('\t'.join((h,c,N[h],'same behaviour as the home: every block ran, %d runs, blocks %s; in its object at HEAD under this name, unchanged by the kit (owner, 2026-12-23)'%(n,b))))
    O.append('- home 0x%s %s: copy in 0x%s, used in its object, %d bytes, home %d. Same behaviour: %d runs, blocks run in home and copy %s, mistakes found %s. Not found, and why it changes nothing: %s.'%(h.upper(),N[h],c.upper(),cs,hs,n,b,m,w))
O.append('Copies in landed rows outside the kit that nothing in their object uses:')
for h,cs,b,hs,m,w in (('0043027a','004304e0 004317d0 006768f0 009d4e90',51,41,'5 / 6','+3 mov eax, dword ptr [esi + 4]: '+E3),('004ac190','005b9641 005bc1b0',41,51,'6 / 7','+1a and dword ptr [eax + 4], 0: '+E8),('00674790','0043151d 00475026',5,51,'',''),('0067b160','0045df5e',5,51,'',''),('0067b2e0','004ecdac',5,51,'','')):
    for c in cs.split(): O.append('- home 0x%s %s: copy in 0x%s, not used in its object, %d bytes, home %d. Same behaviour: 60 runs, blocks run in home and copy %s'%(h.upper(),N[h],c.upper(),b,hs,('3/3 3/3, mistakes found %s. Not found, and why it changes nothing: %s.'%(m,w)) if m else '3/3 1/1. The copy is one jump to the clear of its tree, so there is no place for a deliberate mistake.'))
open(K+'/DIFFCOPY_REF.tsv','w').write('\n'.join(R)+'\n'); open(K+'/DIFFCOPY_OK.txt','w').write('\n'.join(O)+'\n')
t=open(K+'/T3_ADD.tsv').read()
if 'emitted by 1 row(s)' not in t: t=re.sub(r'(gained by row 0x([0-9A-F]{8}) \([^)]*\))',lambda m:m[1]+', emitted by 1 row(s): '+m[2].lower(),t); open(K+'/T3_ADD.tsv','w').write(t)
print(t.count('emitted by 1 row(s)'),'debt lines',len(R)-1,'copies')
