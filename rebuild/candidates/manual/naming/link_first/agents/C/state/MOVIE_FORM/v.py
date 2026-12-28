"""v.py ROW LEAFPART: variants of a P-form source; prints own/~Movie/??_G sizes. env INC overlay"""
import subprocess,struct,sys,os,re,concurrent.futures as cf
OV=os.environ.get('OVL','')
S=os.environ['S']; T=S+'/tmp1/mv'
def sizes(o):
    b=open(o,'rb').read(); n=struct.unpack_from('<H',b,2)[0]; p,c=struct.unpack_from('<II',b,8); st=p+18*c; r={}; i=0
    sec=[struct.unpack_from('<I',b,20+40*k+16)[0] for k in range(n)]
    while i<c:
        e=b[p+18*i:p+18*i+18]; nm=e[:8].rstrip(b'\0').decode('latin-1') if e[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',e[4:8])[0]:].split(b'\0',1)[0].decode('latin-1')
        s=struct.unpack('<h',e[12:14])[0]
        if s>0 and e[16]==2 and e[14:16]==b' \0': r[nm]=sec[s-1]
        i+=1+e[17]
    return r
def run(job):
    name,text,flags,inc=job; d=T+'/o/'+name; os.makedirs(d,exist_ok=True); src=d+'/x.cpp'; open(src,'w').write(text); o=d+'/x.obj'
    if os.path.exists(o): os.remove(o)
    q=subprocess.run(['timeout','15','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',src,o]+flags+(['-I'+i for i in inc])+['-I'+os.getcwd()+'/rebuild/include'],capture_output=True,text=True,stdin=subprocess.DEVNULL,env=dict(os.environ,**({'FABLE_HDR_OVERLAY':OV} if OV else {})))
    return name,(sizes(o) if os.path.exists(o) else (q.stdout+q.stderr)[-300:])
def allrun(jobs,n=5):
    with cf.ThreadPoolExecutor(n) as ex: return list(ex.map(run,jobs))
def calls(o,own):
    b=open(o,'rb').read(); n=struct.unpack_from('<H',b,2)[0]; p,c=struct.unpack_from('<II',b,8); st=p+18*c; N={}; F=None; i=0
    while i<c:
        e=b[p+18*i:p+18*i+18]; nm=e[:8].rstrip(b'\0').decode('latin-1') if e[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',e[4:8])[0]:].split(b'\0',1)[0].decode('latin-1')
        N[i]=nm; s=struct.unpack('<h',e[12:14])[0]
        if s>0 and e[16]==2 and e[14:16]==b' \0' and own in nm: F=s
        i+=1+e[17]
    if not F: return None
    h=20+40*(F-1); rp=struct.unpack_from('<I',b,h+24)[0]; rn=struct.unpack_from('<H',b,h+32)[0]; r=collections.Counter()
    for k in range(rn):
        va,si,ty=struct.unpack_from('<IIH',b,rp+10*k)
        r[N[si]]+=1
    return r
import collections
KEY=(('M','??1CScriptGameResourceObjectMovieBase'),('R','??1?$CCountedPointer@VCScriptGameResourceObjectMovie'),('B','??1CScriptGameResourceObjectBase'),('O','??1CBaseObject'))
def short(o,own):
    r=calls(o,own); return '' if r is None else ' '.join('%s%d'%(a,sum(v for k,v in r.items() if k.startswith(q))) for a,q in KEY)
