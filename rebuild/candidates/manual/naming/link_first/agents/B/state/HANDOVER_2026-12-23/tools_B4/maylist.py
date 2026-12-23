"""maylist.py KDIR.. : rows whose own function goes from strong to pick-any (KDIR/h, KDIR/n, own.tsv) and that are neither template functions, members of a class template nor deleting destructors by the gate's kind(): these need the MAY list"""
import subprocess,sys,re,os
W='LANEROOT/p9_b4/w2'; src=subprocess.run(['git','-C',W,'--no-optional-locks','show','origin/FullDecomp:tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py'],capture_output=True,text=True).stdout
i=src.index('def kind('); j=re.search(r'\n(?=\S)',src[i+10:]); body=src[i:i+10+(j.start() if j else len(src))]; ns={'re':re}; exec('import re\n'+body,ns); kind=ns['kind']
MAY=set(re.findall(r"'([0-9a-f]{8})'",src[src.index('MAY = ('):src.index('NAMES =')]))
sys.path[:0]=[W+'/../tools']; N=lambda n:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)
def sel(o,name):
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; secs={}; cur=num=sec=None
    for l in t.split('\n'):
        l=l.strip()
        if l.startswith('Name: '): cur=l[6:]
        elif l.startswith('Section: '):
            num=l.split('(')[-1].rstrip(')')
            if N(cur)==N(name): sec=num
        elif l.startswith('Selection: '): secs[num]=l[11:]
    return None if sec in(None,'0') else ('any' if 'Any' in secs.get(sec,'') else 'strong')
for K in sys.argv[1:]:
    n=0; out=[]
    for l in open(K+'/own.tsv'):
        a,h,w=l.rstrip('\n').split('\t'); hp,np=K+'/h/%s.obj'%a,K+'/n/%s.obj'%a
        if not(os.path.exists(hp) and os.path.exists(np)): print(K,a,'no object'); continue
        if (sel(hp,h),sel(np,w))==('strong','any'):
            n+=1
            if not kind(w): out.append((a,'on MAY' if a in MAY else '',w))
    print('%s: %d strong -> any, %d need the MAY list'%(K,n,len(out))); [print('  ',*x) for x in out]
