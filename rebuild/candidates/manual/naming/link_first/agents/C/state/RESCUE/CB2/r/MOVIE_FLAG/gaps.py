"""sweep.py : 00deb000 with the release 0x006E7AB0 visible (form P of r/C_MOVIE_T), /d2inlT 1,5,10..800 and /d2inlS 1,5,10..200 = 202 values; sizes of the own function (636), ~MovieBase (66) and its ??_G (87); stops after 60 minutes"""
import subprocess,struct,sys,time,os
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; H=L+'/r/MOVIE_FLAG/'; src=H+'00deb000.cpp'; inc=L+'/r/C_MOVIE_T/inc'
N=('?DealWithHeroHittingMe@CVictimsBrother@CQ_RansomVictimScript@NScript@@AAEXXZ','??1CScriptGameResourceObjectMovieBase@@UAE@XZ','??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z')
def sizes(o):
    b=open(o,'rb').read(); n=struct.unpack_from('<H',b,2)[0]; p,c=struct.unpack_from('<II',b,8); st=p+18*c; r={}; i=0
    sec=[struct.unpack_from('<I',b,20+40*k+16)[0] for k in range(n)]; C={}
    while i<c:
        e=b[p+18*i:p+18*i+18]; nm=e[:8].rstrip(b'\0').decode('latin-1') if e[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',e[4:8])[0]:].split(b'\0',1)[0].decode('latin-1')
        s=struct.unpack('<h',e[12:14])[0]
        if nm in N and s>0: r[nm]=sec[s-1]
        i+=1+e[17]
    return tuple(r.get(x) for x in N)
V=[('T',x) for x in list(range(2,5))+list(range(21,25))+list(range(41,45))+list(range(51,65))+list(range(161,165))+list(range(326,330))+list(range(601,605))]+[('S',x) for x in list(range(2,5))+list(range(56,60))]
t0=time.time(); last=None; n=miss=0; hit=[]
for k,v in ([('-',0)]+V)[:int(sys.argv[1]) if len(sys.argv)>1 else None]:
    if time.time()-t0>3600: print('STOP one hour at',k,v); break
    o=H+'o.obj'
    if os.path.exists(o): os.remove(o)
    q=subprocess.run(['python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',src,o]+([f'/d2inl{k}{v}'] if v else [])+['-I'+inc,'-I'+os.getcwd()+'/rebuild/include'],capture_output=True,text=True,stdin=subprocess.DEVNULL)
    z=sizes(o) if os.path.exists(o) else None
    if not z or None in z: miss+=1; print('NOT FOUND',k,v,z,(q.stdout+q.stderr)[-150:] if not z else '',flush=True); continue
    n+=1
    if z==(636,66,87): hit.append((k,v))
    if z!=last or k!=lk: print(k,v,*z,flush=True)
    last=z; lk=k
print('SWEEP_DONE values',len(V)+1,'read',n,'not found',miss,'all three',hit)
