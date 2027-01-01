"""mktests.py : the nine tests of C_USED_6 into w/F6/{st,hd}"""
import sys,os,re,json,shutil; sys.path.insert(0,os.environ['KEEP']); from lib7 import *
N=S+'/lanes/ED2/n1/'; F=S+'/keep/ED6/F6/'; D=json.load(open(F+'drivers.json')); blk=open(F+'deleter.h').read()
REN={'005791e5':('NUISystem','CCountedPointer','CCPPointerInfo')}
D['00cd3f50']=''; pth=open(F+'paths.h').read(); ptr=open(F+'pointer.h').read()
for a in sorted(D):
    t=C()[a]['TestSource']; s=open(W+'rebuild/tests/'+t,encoding='latin1',newline='').read(); cr='\r\n' in s; s=s.replace('\r\n','\n')
    m=re.search(r'int main\(\)\s*\{\n?',s); assert m and len(re.findall(r'int main\(\)',s))==1,a
    s=s[:m.end()]+('    if (!RowIsRight()) {' if a=='00cd3f50' else '    if ('+('' if a=='005791e5' else '!UIPointerIsRight() || ')+'!RowIsRight() || (g_ui_forget = true, !RowIsRight())) {')+' std::printf("%s_TEST FAIL\\n"); return 1; }\n'%a+s[m.end():]
    b=(pth if a=='00cd3f50' else blk+('' if a=='005791e5' else ptr)+D[a])+'// ---- the model of the function, as before --------------------------------------------------------------------------------------------------\n'
    if a in REN: b+='// The model has names of the real classes; they get names of their own, or the linker would mix the two.\n'+''.join('#define %s ModelOf%s\n'%(x,x) for x in REN[a])
    L=s.split('\n'); i=next(i for i,l in enumerate(L) if l.startswith('#include')); s='\n'.join(L[:i])+('\n' if i else '')+b+'\n'.join(L[i:])
    for q,od in(('st',N+'w/F6/o/'),('hd',L7+'w/used/obj/')):
        p=N+'w/F6/%s/rebuild/tests/'%q+t; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(s.replace('\n','\r\n') if cr else s)
        os.makedirs(N+'w/F6/%s/on'%q,exist_ok=True); shutil.copy(od+a+'.obj',N+'w/F6/%s/on/%s.obj'%(q,a))
