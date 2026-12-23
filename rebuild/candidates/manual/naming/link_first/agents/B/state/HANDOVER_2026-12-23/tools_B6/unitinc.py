"""unitinc.py kNN.. : landed rows outside a kit whose source is only the #include of a kit row's file (EH funclet rows, thin rows), through every step"""
import re,sys,subprocess,collections
W='LANEROOT/wt_b6'; P='LANEROOT/p9_b6/'
o=subprocess.run(['git','-C',W,'grep','-hE','^#include "../src/compiled/','--no-line-number','-H' if 0 else '--name-only','origin/FullDecomp','--','rebuild/src/compiled'],capture_output=True,text=True)
o=subprocess.run(['git','-C',W,'grep','-E','^[ \t]*#[ \t]*include[ \t]*"\\.\\./src/compiled/','origin/FullDecomp','--','rebuild/src/compiled'],capture_output=True,text=True).stdout
par={}
for l in o.splitlines():
    f,t=l[len('origin/FullDecomp:'):].split(':',1); m=re.search(r'_([0-9a-f]{8})\.cpp"',t); a=f[-12:-4]
    if m: par[a]=m[1]
ch=collections.defaultdict(set)
for a,b in par.items(): ch[b].add(a)
import glob,os
for k in sys.argv[1:]:
    R={os.path.basename(f)[:8] for d in('thin','src') for f in glob.glob(P+k+'/'+d+'/*.cpp')}; n=0
    for a in sorted(R):
        st=[a]; seen=set()
        while st:
            x=st.pop()
            for c in ch.get(x,()):
                if c not in seen: seen.add(c); st.append(c)
        for c in sorted(seen-R): print(k,c,'includes',par[c],'(kit row',a+')'); n+=1
    print(k,len(R),'rows',n,'include rows outside')
