import os
L=os.environ['L']; s=open(L+'/t/strhand.py').read(); exec(s[:s.index("t=head('00403510')")])
import re
for a in '004060e0 0043c3f0 0049378c 00592d37 00619f70'.split():
    t=head(a); t=cut(t,'namespace N_0099aed0 {','}; } using N_0099aed0::CCharStringMember;\n'); i=t.index('struct CStringOwner_'); t=t[:i].rstrip('\n')+'\n'+Wd+I+'\n'+t[i:]
    t=re.sub(r'    CCharStringMember m_string;  ','    CWideString m_string;        ',t); assert 'CCharStringMember' not in t,a; put(a,t,'h')
t=head('0055de90'); t=cut(t,'namespace N_0099aed0 {','}; } using N_0099aed0::CCharString;\n'); i=t.index('struct SStringPairRecord_0055de90 {'); t=t[:i].rstrip('\n')+'\n'+Wd+I+'\n'+t[i:]; t=t.replace('    CCharString m_','    CWideString m_').replace('{CCharString, long, CCharString}','{CWideString, long, CWideString}'); put('0055de90',t,'h')
