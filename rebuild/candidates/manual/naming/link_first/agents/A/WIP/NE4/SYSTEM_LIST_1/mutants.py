"""mutants.py : (tree root; FABLE_ROOT) as EVENT_LISTS_1/mutants.py, for the rows of NE3_SYSTEM_LIST_1"""
import os
EE_=os.path.dirname(os.path.abspath(__file__)); s=open(EE_+'/../EVENT_LISTS_1/mutants.py').read()
i=s.index("m('00c151a0',"); j=s.index("'''\nt=t[:i]+G"); new='''X=(('00c09e40','MorphToArray','MorphToTree'),('00c09e50','MorphToTree','MorphToArray'),('00c09e60','Find','FindByKey'),('00c09ea0','Add','Remove'),('00c09ec0','GetFirst','GetLast'),('00c09ed0','GetLast','GetFirst'))
for a,u,v in X: m(a,('m_pImpl->%s('%u,'m_pImpl->%s('%v))
m('00c09ee0',('GetItemByIndex(index','GetItemByIndex(index + 1')); m('00c09f00',('m_pImpl->GetCount()','m_pImpl->GetCount() + 1')); m('00c09ef0',('Reserve(count)','Reserve(0)')); m('00c09f10',('{ ++g_nBase; }','{ ++g_nBase; operator delete(this); }')); m('00c098d0',('PKCTRList<T>::~PKCTRList()\\\\n{\\\\n','PKCTRList<T>::~PKCTRList()\\\\n{\\\\n    m_pImpl = 0;\\\\n'))
'''
s=s[:i]+new+s[j:]; s=s.replace('/mute','/muts').replace('(H,',"('libpk/CSoundSystemOwner.h',"); u="exec(compile(t,'mutants','exec'))"; assert s.count(u)==1
s=s.replace(u,"t=t.replace(\"for n in ('libpk/CSoundAtmos.h',\",\"for n in ('libpk/CSoundSystemOwner.h','libpk/CStreamSoundBank.h','libpk/CSoundAtmos.h',\"); "+u); exec(compile(s,'mutants','exec'))
