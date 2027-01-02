"""helpers4.py : the four helper names strong in several objects: an unnamed namespace around the helper, text only; every other function of the object must stay equal"""
import os,sys; sys.path.insert(0,os.environ['KEEP']+'/used2'); s=open(os.environ['KEEP']+'/used2/try5.py').read().split("for l in open(os.environ['L']")[0]; exec(s)
HN='EmitIntelligentPointerDeletingDestructor|lzo1x_999_init_match_caller|DefineStatBarDestructor|MixQuadsMMX_00c6fc80'
for a in '0044aa60 0048a4d0 0048a4f0 004d6931 0050f3a0 00526050 0065e3a3 0066c0e0 0069baf0 00701ad0 00718020 008bd570 00a51d90 00c06de0 00c06e50 00c06f30 00c075c0 00444d90 00444dd0 00c6fc80 00c6fe10'.split():
    t=R(a); ms=list(re.finditer(r'^(?:extern "C" )?(?:int|void)(?: __cdecl)? (?:%s)\s*\('%HN,t,re.M))
    if len(ms)!=1: print(a,'definitions',len(ms)); continue
    i=ms[0].start(); j=t.index('{',i); d=0
    for k in range(j,len(t)):
        d+=(t[k]=='{')-(t[k]=='}')
        if d==0: break
    b=t[i:k+1].replace('extern "C" ','',1); x=t[:i]+'namespace {\n'+b+'\n}\n'+t[k+1:].lstrip('\n'); one(a,x); A,_=syms(obj(a)); B,_=syms(Q+a+'.obj'); ren=lambda z:bool(re.search(HN,z))
    ch=[z for z in set(A)|set(B) if not ren(z) and A.get(z)!=B.get(z)]; print(a,'helper now',[z[:70] for z in B if ren(z)],'| other functions',len([z for z in A if not ren(z)]),'changed',ch[:3],'| helper used elsewhere in file',len(re.findall(HN,t))-1)
