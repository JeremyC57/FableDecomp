import os,struct,re,glob
S=os.environ['S']
exec(open(S+'/research/pe2/pushstr.py').read().split('\nfor a in')[0])
K=S+'/codex_review/kits/C_PRIMTAB_3/stage/rebuild/include/engine/'
T={'Decal':0x12A5AE4,'FlareSprite':0x12A6BA4,'Line':0x12A68F4,'WeatherMask':0x12A570C,'RepeatedStaticMesh':0x12A3F4C}
n=b=0
for c,t in T.items():
    for i,a in re.findall(r'// slot (\d+) (0x[0-9A-F]{8})',open(K+'CEngineInternalPrimitive%s.h'%c).read()):
        n+=1; v=struct.unpack('<I',rd(t+4*int(i),4))[0]
        if v!=int(a,16): b+=1; print(c,i,a,hex(v))
print('slot numbers',n,'wrong',b)
