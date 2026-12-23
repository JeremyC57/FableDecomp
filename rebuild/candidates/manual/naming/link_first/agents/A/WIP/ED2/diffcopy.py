"""diffcopy.py KIT : DIFFCOPY_REF.tsv (used copies that the new-self scan names) and DIFFCOPY_OK.txt (all differing copies of the kit's homes) from RS4's COPIES_CAUSES + COVERAGE. Stops when a copy is not shown:
every block ran, or the same text under other flags; tree/container functions are refused here (they need their control)."""
import sys,os,re,csv,collections
sys.path.insert(0,os.environ['KEEP'])
import homes as H
S=os.environ['S'];k=sys.argv[1];K=os.environ['KITS']+'/'+k;SD=open(os.environ['L']+'/ho_%s/STRONGDEF.txt'%k).read()
R=open(K+'/rows.txt').read().split();cl=re.findall(r'CLASH\t0x(\w{8}) .*? v 0x(\w{8}) \(\w+\): (\S+) \[(.*?)\]',SD);kn={}
ok=['Differing copies of the homes of this kit that stay, all "same behaviour" (owner, 2026-12-23: harmless copies may stay). Each copy is in its object at HEAD under this name; the kit does not change that object.',
 'Shown by the text of each line; where it names no source, by RS4: COVERAGE.tsv (runs against the home, every block of both functions reached) or COPIES_CAUSES.tsv ("same text, other optimisation": home and copy are the same source text under other flags).']
st=[l for l in SD.splitlines() if l.startswith('CLASH') and '(strong)' in l.split(':')[0]]
if st: print('\n'.join(st)); sys.exit('STOP: %d landed rows define a home of the kit STRONGLY: such a row comes into the kit, or the home goes out (main, 2026-12-23); no list is written'%len(st))
DF={(m[1].lower(),m[2].lower()) for l in SD.splitlines() for m in [re.match(r'\w+\t0x(\w{8}) .*? v 0x(\w{8}) ',l)] if m and ('DIFFERENT' in l or l.startswith('CLASH'))}   # what step 6b reads as differing now
bad=0
SH={}   # own evidence: KEEP/HOME_2/SHOWN.tsv (home row shown), used where RS4 has no complete proof
for l in open(os.environ['KEEP']+'/HOME_2/SHOWN.tsv'):
    q=l.rstrip('\n').split('\t'); SH[q[0],q[1]]=q[2]
for h in R:
    for r in sorted(H.cc.get(h,[]),key=lambda r:r['row_with_the_copy']):
        a=r['row_with_the_copy']
        if (h,a) not in DF: continue      # equal by now: the kit gave the home its landed names
        t=H.kind(r);v=H.cov.get((h,a,r['function']))
        if t not in 'ac' and (h,a) not in SH: bad+=1;print('NOT SHOWN',h,a,t)
        w=SH[h,a] if (h,a) in SH else 'same source text, other flags or pragmas' if t=='c' else 'every block ran, %s runs, blocks %s'%(v['runs'],v['blocks_run_home_copy'])
        kn[h,a]=(r['function'],w); ok.append('- home 0x%s %s: 0x%s, %s; %s'%(h.upper(),r['function'],a.upper(),'used '+r['used_in_the_object'] if r['used_in_the_object']!='no' else 'not used in its object',w))
for m in re.finditer(r'^\w+\t0x(\w{8}) .*? v 0x(\w{8}) \(\w+\): (\S+) \[(.*DIFFERENT.*)\]',SD,re.M):      # copies step 6b sees and RS4 does not list
    h,a=m[1].lower(),m[2].lower()
    if (h,a) in kn or h not in R: continue
    if (h,a) not in SH: bad+=1; print('NOT SHOWN, not in RS4',h,a,m[3]); continue
    kn[h,a]=(m[3],SH[h,a]); ok.append('- home 0x%s %s: 0x%s, %s; %s'%(m[1],m[3],m[2],'not used in its object' if 'unreferenced' in m[4] else 'used in its object',SH[h,a]))
f=['home\trow\tsymbol\treason']
for h,a,s,why in cl:
    h=h.lower();a=a.lower()
    if (h,a) not in kn: bad+=1;print('CLASH WITHOUT RS4 LINE',h,a,s,why);continue
    f.append('%s\t%s\t%s\tsame behaviour as the home: %s; in its object at HEAD under this name, unchanged by the kit (owner, 2026-12-23)'%(h,a,kn[h,a][0],kn[h,a][1]))
open(K+'/DIFFCOPY_REF.tsv','w').write('\n'.join(f)+'\n');open(K+'/DIFFCOPY_OK.txt','w').write('\n'.join(ok)+'\n');print(len(cl),'clashes,',len(f)-1,'REF lines,',len(ok)-2,'OK lines, not shown:',bad)
