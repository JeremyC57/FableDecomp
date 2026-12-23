import sys
R='/opt/fable_lane/p9_b6/'
def fix(k,extra=''):
    open(R+k+'/fix.py','w').write("exec(open('/opt/fable_lane/p9_b6/tools/fixcommon.py').read())\n"+extra+f"diffcopy('{k}')\n"); open(R+k+'/pkd.tsv','w').write('address\tsymbol\temitter\n'); open(R+k+'/edits.json','w').write('{}\n'); open(R+k+'/notes.json','w').write('{}\n')
    import shutil; shutil.copy(R+'k53/apply.py',R+k+'/apply.py')
def chain(k,kn,base,hdr=''):
    t=open(R+'k53/chain.sh').read().replace('k53','k'+k[1:]).replace('B_SH_LISTBASE_2',kn).replace('fa48c665c6',base).replace('tools/rb6.sh','tools/rb7.sh')
    L=[l for l in t.split('\n') if not l.startswith('export FABLE_RB_SAMENAME')]
    i=next(j for j,l in enumerate(L) if 'apply.py ||' in l); L[i:i]=[hdr] if hdr else []
    open(R+k+'/chain.sh','w').write('\n'.join(L))
fix('k57',"selfleaf(['005ed940'])\n"); chain('k57','B_PRIMHANDLE_3','037d36bd34')
fix('k58'); chain('k58','B_PRIMHANDLE_4','037d36bd34','python3 k58/hdr.py $W || { echo STOP header; exit 1; }')
open(R+'k58/hdr.py','w').write(open(R+'k52/hdr.py').read().replace("B_ERASEKEY_GUARD's header edits: add-only opt-ins (off by default) and new shared headers, from hdr/*.patch","B_PRIMHANDLE_4's header edit: one add-only opt-in (off by default), from hdr/1.patch"))
