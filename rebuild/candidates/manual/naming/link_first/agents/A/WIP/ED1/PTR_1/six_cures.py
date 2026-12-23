import os,sys,struct,subprocess,glob; W=os.environ['W']; L=os.environ['L']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
T=W+'/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py'; G='??_G?$CIntelligentPointer@VCVillageTaskBase@@@@UAEPAXI@Z'
for a in '0093e870 0093edb0 0093fa90 009405a0 009407e0 00943aa0'.split():
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t0=open(f).read(); assert '#pragma' not in t0; inc=[l for l in t0.split('\n') if l.startswith('#include')][-1]; r=[]
    for n,t in(('as it is',t0),('size behind',t0+'#pragma optimize("s", on)\n'),('size around the headers',t0.replace(inc,'#pragma optimize("s", on)\n'+inc+'\n#pragma optimize("", on)'))):
        s=L+'/six.cpp'; o=L+'/six.obj'; open(s,'w').write(t)
        if os.path.exists(o): os.remove(o)
        subprocess.run([sys.executable,'-I',T,s,o,'/O2','/Oy','/W3'],capture_output=True); D=open(o,'rb').read(); S,y=coff(o); q=[(v['name'],v['sec']-1) for v in y.values() if v['sec']>0 and v['cls']==2]
        z=lambda p:next((struct.unpack_from('<I',D,20+40*k+16)[0],1<<((struct.unpack_from('<I',D,20+40*k+36)[0]>>20&15)-1)) for m,k in q if m.startswith(p)); r.append('%s: ctor %d bytes align %d, ??_G %d bytes'%((n,)+z('??$?0')+(z('??_G')[0],)))
    print(a,' | '.join(r),flush=True)
