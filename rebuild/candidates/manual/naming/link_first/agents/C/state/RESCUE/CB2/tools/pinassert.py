"""pinassert.py KIT.. : in the draft headers a plain FABLE_STATIC_ASSERT( that stands on another line than at HEAD becomes FABLE_STATIC_ASSERT_AT(<line at HEAD>, ..), so that
the text of no other includer changes (see asrtline.py; C_MAPTAB_1 2026-12-26). New asserts and those on their old line stay."""
import os,subprocess,re
import sys
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; P=re.compile(r'(\s*)FABLE_STATIC_ASSERT\((.*)$')
for K in sys.argv[1:]:
    I=f'{L}/r/{K}/inc/'
    for d,_,fs in os.walk(I):
        for f in fs:
            p=os.path.join(d,f); h=os.path.relpath(p,I); q=subprocess.run(['git','-C',S+'/wt_cb2_g','show','HEAD:rebuild/include/'+h],capture_output=True)
            if q.returncode or not f.endswith('.h'): continue
            old=[(i,l.strip()) for i,l in enumerate(q.stdout.decode('latin1').split('\n'),1) if P.match(l)]
            t=open(p,encoding='latin1',newline='').read().split('\n'); j=0; n=0
            new=[(i,l.strip()) for i,l in enumerate(t,1) if P.match(l)]
            if set(old)<=set(new): continue
            import difflib
            for tag,a,b,c,e in difflib.SequenceMatcher(None,[x[1] for x in old],[x[1] for x in new],autojunk=False).get_opcodes():
                if tag!='equal': continue
                for x,y in zip(old[a:b],new[c:e]):
                    if x[0]!=y[0]: m=P.match(t[y[0]-1]); t[y[0]-1]=f'{m[1]}FABLE_STATIC_ASSERT_AT({x[0]}, {m[2]}'; n+=1
            if n: open(p,'w',encoding='latin1',newline='').write('\n'.join(t)); print(K,h,'pinned',n)
