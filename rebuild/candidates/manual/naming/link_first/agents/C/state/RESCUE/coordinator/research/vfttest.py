import os,sys,re,struct,csv,random
os.environ['FABLE_EXE']=os.environ['S']+'/dl/game/Fable The Lost Chapters/Fable.exe'
def load(p):
    t=open(p).read().split('\n'); g={'struct':struct,'re':re,'os':os,'sys':sys}
    # exe loader lines 1..25 region plus the two functions
    s='\n'.join(t); a=s.index("E=open(os.environ['FABLE_EXE']"); b=s.index('\n',s.index("TXT=[(v,v+sz)"))
    exec(s[a:b],g)
    x=s.index('def _retail_vft(td):'); y=s.index('bound={}; own={}'); exec(s[x:y],g); return g
o=load('tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py'); n=load(os.environ['S']+'/research/vtgate2_new.py')
tds=sorted(set(re.findall(rb'\.\?A[VU][^\0]{1,300}\0',o['E']))); random.seed(1)
pick=[b'.?AVCAIStateGroup_MeleeCombatNearbyBase@@\0']+random.sample(tds,150); d=0
for t in pick:
    a,b=o['_retail_vft'](t),n['_retail_vft'](t)
    if a!=b: d+=1; print(t,[hex(x) for x in a],'->',[hex(x) for x in b])
print('compared',len(pick),'different',d)
