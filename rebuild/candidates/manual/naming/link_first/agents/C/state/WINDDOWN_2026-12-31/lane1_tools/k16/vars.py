"""vars.py OUT : variant stages, one control taken out per row and variant"""
import sys,os,re,glob,shutil
O=sys.argv[1]; B='w/C_ONE_16'
V=[]
def txt(a): return glob.glob(B+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def d(a,n): V.append((a,n,lambda t,n=n: re.sub(r'(?m)^#define %s\b.*\n'%n,'',t)))
P='FABLE_RETAIL_STLP_'
dep=lambda t: re.sub(r'(?m)^#ifdef _MSC_VER\n#pragma inline_depth\(\d*\)\n#endif\n?','',t)
for a in('00a98640','00b1b4d0'): V.append((a,'inline_depth',dep))
spec=lambda t: re.sub(r'(?ms)^template<> inline __declspec\(noinline\) void FABLE_FASTCALL std::__destroy_aux.*?^}\n','',t)
noin=lambda t: t.replace('template<> inline __declspec(noinline)','template<> inline')
for a in('00722270','007222b0'): V+=[(a,'__destroy_aux specialisation',spec),(a,'its noinline',noin)]
V.append(('00a92740','size mode',lambda t: re.sub(r'(?m)^#pragma optimize.*\n','',t)))
for a,n in [('00567a40','FIND_INPUT_NOINLINE_FORWARDER'),('005f9f14','DESTROY_DISPATCH_FORCEINLINE'),('00722130','DESTROY_DISPATCH_FORCEINLINE'),('0081cd00','COPY_BACKWARD_FORCEINLINE'),('00a82ac0','COPY_PTRS_FALSE_NOINLINE'),('00a82ac0','COPY_FORCEINLINE'),('00bee7b0','COPY_NOINLINE')]+[(a,'DESTROY_AUX_NOINLINE_FASTCALL') for a in '00722270 007222b0 00a5d800 00a5eb70 00a910e0 00a98640 00ab4490 00ab4640'.split()]: d(a,P+n)
d('00b2d330','FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE'); d('00cd2b1c','FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS')
R={}
for a,n,f in V:
    t=open(txt(a),encoding='latin1',newline='').read(); u=f(t)
    if u==t: print('NOT CHANGED',a,n); continue
    k=sum(1 for q in R.get('list',[]) if q[0]==a)+1; R.setdefault('list',[]).append((a,n,k))
    s='%s/v%d'%(O,k)
    if not os.path.isdir(s): shutil.copytree(B,s)
    p=txt(a).replace(B,s); open(p,'w',encoding='latin1',newline='').write(u); open('%s/v%d.rows'%(O,k),'a').write(a+'\n')
open(O+'/list.tsv','w').write(''.join('%s\t%s\t%d\n'%q for q in R['list']))
