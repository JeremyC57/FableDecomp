exec(open(__import__('os').environ['L']+'/v12/pk1/w.py').read())
com='''class CString {
public:
    char* m_pBuffer;
    CString(char* buffer) : m_pBuffer(buffer) { }
    CString& __fastcall operator<<(const char* text); // 0x00C0DEC0
    CString& __fastcall operator<<(long value);       // 0x00C0DF00
    ~CString();                                       // 0x00C0BA40
};
struct CDebugBreak { CDebugBreak(); };                     // 0x00C16750
extern char* _afxPchNil;                                   // 0x0139C900
extern void (__fastcall* g_pfnAssertHook)(const char*);    // 0x0143BB2C
#include "libpk/PKCOneShotQueue.h"

'''
for a,m,sig,line,txt,cond,body in (
 ('00c3a330','Take','?Take@?$PKCOneShotQueue@USInstanceStartMessage@@@@UAE?AUSInstanceStartMessage@@XZ',28,'Nothing to return!','Filled == 0','    Filled = 0;\n    return Value;\n'),
 ('00c3a420','Put','?Put@?$PKCOneShotQueue@USInstanceStartMessage@@@@UAEXABUSInstanceStartMessage@@@Z',35,'Already filled this queue!','Filled != 0','    Value = value;\n    Filled = 1;\n')):
    o=[l for l in open(path(a),encoding='latin-1').read().split('\n') if l.startswith('//')]
    keep=[l for l in o if not l.startswith(('// Leaf','// Flags','// PKCOneShotQueue<'))]
    keep='\n'.join(keep).replace('slot 1 Push 0x00C3A420','slot 1 Put 0x00C3A420').replace(', Pop 0x00C1DD70','').replace('next to Pop 0x00C3A330','next to Take 0x00C3A330').replace("template's Push (as 0x00C1DE50 for SFileReply)","template's second function (as 0x00C1DE50 for SFileReply)")
    d='T PKCOneShotQueue<T>::Take()' if m=='Take' else 'void PKCOneShotQueue<T>::Put(const T& value)'
    inst='SInstanceStartMessage PKCOneShotQueue<SInstanceStartMessage>::Take()' if m=='Take' else 'void PKCOneShotQueue<SInstanceStartMessage>::Put(const SInstanceStartMessage&)'
    w(a,'''// PKCOneShotQueue<SInstanceStartMessage>::%s -- %s
// Leaf: %s
// Flags: /EHsc
'''%(m,'take the message; an empty queue is reported' if m=='Take' else 'keep the message; a filled queue is reported',sig)+nm(a)+'''// Name (kit C_PKTABLES_1): the four other queues of CInstance's channels (tables 0x012B5484, 0x012B5494, 0x012B54A4, 0x012B54C4) have Take and Put in the slots 0 and 1;
//   one template, one pair of names. The class comes from libpk/PKCOneShotQueue.h now.
'''+keep+'\n'+com+'''template <class T> %s
{
    if (%s) {
        {
            CString s(_afxPchNil);
            s << "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCOneShotQueue.h" << "(" << %d << ") : " << "%s" << "\\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(s.m_pBuffer);
        }
        CDebugBreak();
    }
%s}

template %s;
'''%(d,cond,line,txt,body,inst))
for a in ('01214c90','01214cb0'): w(a,open(path(a),encoding='latin-1').read())
