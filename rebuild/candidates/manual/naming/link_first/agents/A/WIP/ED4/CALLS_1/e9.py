import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
t,n=rd(path('006448a4')); i=t.index('struct DrawMoralityNative {'); j=t.index('};\n',i)+3
t=t[:i]+'namespace NPlayerGui { class CDrawMorality { public:'+t[i+len('struct DrawMoralityNative {'):j]+'}\n'+t[j:]
t=t.replace('};\n}\n','}; }\n',1).replace('offsetof(DrawMoralityNative,','offsetof(NPlayerGui::CDrawMorality,').replace('void DrawMoralityNative::Draw(','void NPlayerGui::CDrawMorality::Draw(').replace('// Leaf: Draw\n','// Leaf: ?Draw@CDrawMorality@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z\n')
assert 'DrawMoralityNative' not in t; wr(path('006448a4'),t,n)
