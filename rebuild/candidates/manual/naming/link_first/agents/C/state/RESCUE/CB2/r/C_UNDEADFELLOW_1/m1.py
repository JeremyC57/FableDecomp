from meas import *
V=[]
for n,d in (('fwd script','namespace NScript { class CPersonalScript_EmptyScript; }'),('fwd CScriptThing','class CScriptThing;'),('fwd CCPPointerInfo','class CCPPointerInfo;'),('none',''),('proto','bool operator==(const CScriptThing&, const CScriptThing&);')): V.append((n,make(sep=SEP(d)),F))
V.append(('main text',open(S+'/tmp1/mv/o/u24_X1None/x.cpp').read(),F))
meas(V)
