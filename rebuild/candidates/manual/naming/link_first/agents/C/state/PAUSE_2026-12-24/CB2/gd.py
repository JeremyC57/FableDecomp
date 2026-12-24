import os,glob,subprocess,sys
L=os.environ['L']; p=glob.glob('rebuild/src/compiled/00/ac/*_00ac92c0.cpp')[0]; o=open(p,'rb').read().decode('latin1'); nl='\r\n' if '\r\n' in o else '\n'
i=o.index('__declspec(noinline) float COptimisedVertex::GetGroupDifference'); j=o.index('}'+nl+nl,i)+1
def body(a,b,find2='Groups.find(i->first) == Groups.end()',ty='std::map<unsigned long, float>::const_iterator'):
    return '''__declspec(noinline) float COptimisedVertex::GetGroupDifference(const COptimisedVertex& other) const
{
    float difference = 0.0f;
'''+a.replace('IT',ty)+b.replace('IT',ty)+'''    return (float)pow((double)difference, 1.0);
}'''
A='''    IT i;
    for (i = Groups.begin(); i != Groups.end(); ++i) {
        float weight = i->second;
        if (other.Groups.find(i->first) != other.Groups.end())
            weight = (float)fabs(i->second - weight);
        difference += weight;
    }
'''
B='''    for (i = other.Groups.begin(); i != other.Groups.end(); ++i) {
        float weight = i->second;
        if (Groups.find(i->first) == Groups.end())
            difference += weight;
    }
'''
A2=A.replace('    IT i;\n','').replace('for (i =','for (IT i =')
B2=B.replace('for (i =','for (IT i =')
inc=lambda s:s.replace('++i)','i._M_node = std::_Rb_global<bool>::_M_increment(i._M_node))')
S='#define FABLE_RETAIL_SPEECH_EXPAND_INCREMENT26\n'
V={'a':body(A,B),'b':body(A2,B2),'c':body(inc(A),inc(B)),'d':body(A,B.replace('i = other','i = other')).replace('i->first','(*i).first').replace('i->second','(*i).second'),'e':(S,body(A,B)),'f':(S,body(A2,B2))}
exec(open(L+'/gd_more.py').read()) if os.path.exists(L+'/gd_more.py') else None
os.makedirs(L+'/gdcmp',exist_ok=True)
try:
    for k in sys.argv[1:] or V:
        v=V[k]; pre,v=v if isinstance(v,tuple) else ('',v)
        t=o[:i]+v.replace('\n',nl)+o[j:]; 
        if pre: t=t.replace('#define FABLE_RETAIL_STLP_SET_COPY'+nl,pre.replace('\n',nl)+'#define FABLE_RETAIL_STLP_SET_COPY'+nl,1)
        open(p,'wb').write(t.encode('latin1'))
        for f in glob.glob(L+'/gdcmp/*.new*'): os.remove(f)
        r=subprocess.run(['python3',L+'/tools/fnsame.py',L+'/gdcmp','00ac7ff0'],capture_output=True,text=True).stdout.splitlines()
        print(k,r[0][:220] if r else 'none',flush=True)
        q=L+'/gdcmp/00ac7ff0.new.obj'
        if os.path.exists(q): os.replace(q,L+'/gdcmp/%s.o'%k)
finally: open(p,'wb').write(o.encode('latin1'))
