"""asrtline.py KIT.. : draft headers (r/KIT/inc) in which a plain FABLE_STATIC_ASSERT( stands on another line than at HEAD (its typedef holds the line number: every includer's text changes), and headers whose HEAD text is not the one the draft was made from"""
import sys,os,subprocess,glob,re
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; P=re.compile(r'\s*FABLE_STATIC_ASSERT\(')
for K in sys.argv[1:]:
    I=f'{L}/r/{K}/inc/'; n=0; bad=[]
    for d,_,fs in os.walk(I):
        for f in fs:
            if not f.endswith('.h'): continue
            h=os.path.relpath(os.path.join(d,f),I); q=subprocess.run(['git','-C',S+'/wt_cb2_g','show','HEAD:rebuild/include/'+h],capture_output=True)
            if q.returncode: continue
            n+=1; g=lambda t:[(i,l.strip()) for i,l in enumerate(t.split('\n'),1) if P.match(l)]
            a=g(q.stdout.decode('latin1')); b=g(open(I+h,encoding='latin1').read())
            B=open(I+h,encoding='latin1').read(); lost=[x for x in a if x not in b and 'FABLE_STATIC_ASSERT_AT(%d, %s'%(x[0],x[1].split('(',1)[1]) not in B]
            if lost: bad.append(f'{h}:{len(lost)}')
    print(K,'headers',n,'with moved plain asserts',len(bad),' '.join(bad))
