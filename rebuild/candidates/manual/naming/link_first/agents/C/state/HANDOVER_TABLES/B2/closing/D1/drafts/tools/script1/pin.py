"""pin.py: copies hdr/ to the kit with the size asserts that moved pinned to their HEAD line numbers"""
import re,os,difflib,sys
S='SDIR/'; I=S+'lanes/CB3/in/C_SCRIPTSLOTS_1/hdr/'; H=S+'wt_gen/rebuild/include/engine/'; P=S+'lanes/CB3/script1/hdr/'
for f in sorted(os.listdir(P)):
    a=open(H+f).read().split('\n'); b=open(P+f).read().split('\n')
    if a==b: continue
    for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
        if t=='equal':
            for k in range(i2-i1):
                if i1!=j1 and re.match(r'\s*FABLE_STATIC_ASSERT\(',b[j1+k]): b[j1+k]=b[j1+k].replace('FABLE_STATIC_ASSERT(',f'FABLE_STATIC_ASSERT_AT({i1+k+1}, ',1)
        elif t!='insert' and not all('STATIC_ASSERT' in x for x in a[i1:i2]): print(f,'CHANGED LINES',a[i1:i2])
    x='\n'.join(b); open(I+f,'w').write(x); open(P+f,'w').write(x)
