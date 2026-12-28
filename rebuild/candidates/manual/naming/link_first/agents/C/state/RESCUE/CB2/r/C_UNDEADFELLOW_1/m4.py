from meas import *
O=('CLEVELSCRIPTBASE','CDEFSTRINGTABLE','DEF_CLASS_BASE'); d='namespace NScript { class CPersonalScript_EmptyScript; }'
A='template<> FABLE_FORCEINLINE NScript::CPredicate_And<NScript::CIsThingAlive, NScript::CIsThingAlive>::~CPredicate_And() { }'
V=[('final',make(off=O,sep=SEP(d)),F),('And as the declaration',make(an=0,off=O,sep=SEP(A)),F),('And decl first, body between',make(an=0,off=O,sep=SEP(A)).replace(P(D(0))+'template<> FABLE_FORCEINLINE CSp',A.replace('{ }',';').replace('FABLE_FORCEINLINE ','')+'\n'+P(D(0))+'template<> FABLE_FORCEINLINE CSp'),F),('And inline',make(off=O,sep=SEP(d)).replace(A,A.replace('FABLE_FORCEINLINE','inline')),F)]
meas(V)
