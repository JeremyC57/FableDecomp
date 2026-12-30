"""curesck.py KITFOLDER: every line of DIFFCOPY_REF.tsv needs its line "Cures tried for 0x<ROW> 0x<HOME>:" in README.md (harmless_copy.py, gate step 5). Ends with STOP when one is missing."""
import sys,re,os
K=sys.argv[1]; H=None; t=open(K+'/README.md',encoding='utf-8').read(); p=K+'/DIFFCOPY_REF.tsv'; n=bad=0
if os.path.exists(p):
    for l in open(p,encoding='utf-8'):
        q=l.rstrip('\n').split('\t')
        if H is None: H=q; continue
        if len(q)<2: continue
        a=(q[H.index('row')],q[H.index('home')])
        n+=1; w=f'Cures tried for 0x{a[0].upper()} 0x{a[1].upper()}:'
        if w not in t: bad+=1; print('STOP missing in README:',w)
print('curesck',os.path.basename(K.rstrip('/')),'lines',n,'missing',bad)
