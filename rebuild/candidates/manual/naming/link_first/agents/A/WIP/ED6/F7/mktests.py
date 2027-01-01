"""mktests.py : the two tests of C_USED_7 into w/F7/{st,hd} (on/ = the row's new object / the one of the head)"""
import sys,os,re,shutil; sys.argv=['x','','']; exec(open('w/T7/sym.py').read().split("for a in")[0])
N=S+'/lanes/ED2/n1/'; F=S+'/keep/ED6/F7/'; rd_=lambda f:open(F+f).read()
WH={'00550a70':'the deleting destructors of the two animation classes','00a36e70':'the deleting destructor of C3DMeshObject','004c31e0':'the deleting destructor of C3DMeshObject','00905330':'the deleting destructor of the handle','009f9cd0':'the deleting destructors of the render target and of a surface'}
REN={'00905330':('CCPPointerInfo','CBaseObject','CScriptGameResourceObjectScriptedThingBase'),'009f9cd0':('CBaseClass','CSurface','CRenderTarget')}
ORD=os.environ.get('NEW','w/T7/new'); [shutil.rmtree('w/F7/'+x,ignore_errors=True) for x in('st','hd','v7')]
for a in ('0076b950','00a36e70'):
    t=C()[a]['TestSource']; s=open(W+'rebuild/tests/'+t,encoding='latin1',newline='').read(); cr='\r\n' in s; s=s.replace('\r\n','\n')
    m=re.search(r'int main\(\)\s*\{\n?',s); assert m and len(re.findall(r'int main\(\)',s))==1,a
    s=s[:m.end()]+'    if (!row_object::RowIsRight()) { std::printf("%s_TEST FAIL\\n"); return 1; }\n'%a+s[m.end():]
    if a=='0076b950':                                                # the model did what the row did before
        x="        Def* old = Object;\n        if (old) if (--old->m_refCount == 0) old->Destroy();\n        Object = o.Object; if (Object) ++Object->m_refCount;\n        return *this;"; assert s.count(x)==1
        s=s.replace(x,"        if (Object != o.Object) {\n            if (Object) if (--Object->m_refCount == 0) Object->Destroy();\n            Object = o.Object; if (Object) ++Object->m_refCount;\n        }\n        return *this;")
    b=rd_('d_%s.h'%a)
    if a!='0076b950':
        b=rd_('common.h').replace('@@WHAT@@',(WH[a]+' ').ljust(110,'-'))+('' if a=='00905330' else rd_('baseclass.h'))+(rd_('counted.h') if a in('00a36e70','004c31e0','00905330') else '')+(rd_('d_mesh.h') if a in('00a36e70','004c31e0') else '')+b
        if a=='00905330':
            u=sorted(x for x in sy('w/J/w/used/obj/%s.obj'%a)[0] if x.startswith('?') and not x.startswith('??')); assert len(u)==29,len(u); b=b.replace('@@SLOTS@@\n',''.join('#pragma comment(linker, "/alternatename:%s=_RowSlotNotUsed")\n'%x for x in u))
    b+='// ---- the model of the function, as before ---------------------------------------------------------------------------------------------------\n'
    if a in REN: b+='// The model has names of the real classes; they get names of their own, or the linker would mix the two.\n'+''.join('#define %s ModelOf%s\n'%(x,x) for x in REN[a])
    L=s.split('\n'); i=next(i for i,l in enumerate(L) if l.startswith('#include')); s='\n'.join(L[:i])+('\n' if i else '')+b+'\n'.join(L[i:])
    for q,od in(('st',ORD+'/'),('hd',os.environ.get('OLD','w/J/w/used/obj')+'/')):
        p=N+'w/F7/%s/rebuild/tests/'%q+t; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(s.replace('\n','\r\n') if cr else s)
        os.makedirs(N+'w/F7/%s/on'%q,exist_ok=True); shutil.copy(od+a+'.obj',N+'w/F7/%s/on/%s.obj'%(q,a))
print('ok')
