"""d13.py : CBasicString<char>::Compare as the general template (pick-any like its home 0x00411570) in 009f83d0 00a09f20 00e245e0; w/12w is changed"""
import glob,re
for a in('009f83d0','00a09f20','00e245e0'):
    p=glob.glob('w/12w/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(p,encoding='latin1',newline='').read()
    t,k=re.subn(r'template ?<> ?long __fastcall CBasicString<char>::Compare\(const char ?\* ?a, ?const char ?\* ?b\)','template <class T> long __fastcall CBasicString<T>::Compare(const T* a, const T* b)',t); assert k==1,a
    if a=='00e245e0':
        def r(x,y):
            global t
            assert t.count(x)==1,x; t=t.replace(x,y)
        r('#pragma auto_inline(off)\ntemplate <class T> long','template <class T>\n#ifdef _MSC_VER\n__declspec(noinline)   // auto_inline(off) does not hold for a template: the function would expand it (489 bytes, not 372)\n#endif\nlong')
        r('        ++b;\n    }\n}\n#pragma auto_inline(on)\n','        ++b;\n    }\n}\n')
        r("(auto_inline(off), the chunk 576 0x00F088E0 trick)","(called, not expanded, as in 0x00F088E0)")
        r("// The Compare body (landed 0x00411570) compiled in this TU under auto_inline(off), as the landed\n// CQ_AmbushTradersScript::EntityCountDecrease 0x00F088E0 does: VC7.1 then sees that the comparison writes no memory.","// The Compare body (landed 0x00411570) is visible here and called, as in the landed CQ_AmbushTradersScript::EntityCountDecrease\n// 0x00F088E0: VC7.1 then sees that the comparison writes no memory. General template, so the copy is pick-any like the home's.")
    open(p,'w',encoding='latin1',newline='').write(t)
