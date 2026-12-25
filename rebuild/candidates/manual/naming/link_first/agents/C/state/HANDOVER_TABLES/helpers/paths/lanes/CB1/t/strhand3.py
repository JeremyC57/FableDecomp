import os,re
L=os.environ['L']; s=open(L+'/t/strhand.py').read(); exec(s[:s.index("t=head('00403510')")])
def cur(a): return open(W+'/'+fs[a]).read()
for a in '004060e0 0043c3f0 0049378c 00592d37 00619f70'.split():
    t=cur(a); put(a,t.replace('CCharString','CWideString'),'h')
t=cur('0055de90'); put('0055de90',t.replace('CCharString','CWideString'),'h')
ed('00406f70',('CWideString __fastcall WConcat(const wchar16* pre, const CWideString& suf);','CWideString __fastcall operator+(const wchar16* pre, const CWideString& suf);'),('return WConcat(buf, suf);','return buf + suf;'))
ed('00714f60',('class CWideStringText {                            // the message text as stored (converted by 0x0099B720)\npublic:\n    void* PStringData;\n};\n',''),('CWideString(const CWideStringText& other);     //','CWideString(const CWideString& other);         //'),('CWideStringText Text;  ','CWideString     Text;  '),('CWideString(const CWideStringText&) @','CWideString(const CWideString&) @'))
ed('009a64b0',('namespace N_0099af00 { struct CWideString {','struct CWideString {'),('}; } using N_0099af00::CWideString;','};'))
