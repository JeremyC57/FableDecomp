"""makes the header edits of C_BANK_CLASS_1 neutral for rows that set no switch (run once, 26 Dec)"""
import os,re,subprocess
I=os.environ['L']+'/v12/bc/inc/'; W=os.environ['W']
B={'libpk/CSoundEventManager.h':'pk7','libpk/CDriverGroup.h':'pkl3','libpk/CItem.h':None}
def head(f):
    b=B.get(f); p=f"{os.environ['L']}/v12/{b}/inc/{f}" if b else ''
    if b and os.path.exists(p): return open(p,encoding='latin-1',newline='').read()
    return subprocess.run(['git','-C',W,'show','origin/FullDecomp-C:rebuild/include/'+f],capture_output=True).stdout.decode('latin-1')
def rd(f): return open(I+f,encoding='latin-1',newline='').read()
def wr(f,t): open(I+f,'w',encoding='latin-1',newline='').write(t)
def sub(t,*prs):
    for a,b in prs: assert t.count(a)==1,(a[:80],t.count(a)); t=t.replace(a,b)
    return t
wr('libpk/CBankClassName.h','''#ifndef FABLE_LIBPK_CBANKCLASSNAME_H
#define FABLE_LIBPK_CBANKCLASSNAME_H
// The sound bank (class table 0x012B25A8) had two class names in the landed rows: CScriptHost in the bank's own functions and CStreamSoundBank in the event manager's.
// CStreamSoundBank is the one that stays (libpk/CStreamSoundBank.h with FABLE_RETAIL_BANK_CLASS). The rows of kit C_BANK_CLASS_1 set the switch below, so the
// headers that both kinds of rows include mean the same class for them. The rows that still write CScriptHost are those of C_BANK_CLASS_2; that kit respells the
// headers and removes this file.
#ifdef FABLE_RETAIL_BANK_CLASS
#define FABLE_RETAIL_BANK_CLASS_NAME
#endif
#ifdef FABLE_RETAIL_BANK_CLASS_NAME
#define CScriptHost CStreamSoundBank
#endif
#endif
''')
N='#include "libpk/CBankClassName.h"\n'
# CDriverGroup.h: base text + the switch
t=head('libpk/CDriverGroup.h'); t=sub(t,('#include "libpk/CPtrArray.h"\n','#include "libpk/CPtrArray.h"\n'+N),('#ifdef FABLE_RETAIL_BANK_LISTS\n','#if defined(FABLE_RETAIL_BANK_LISTS) || defined(FABLE_RETAIL_BANK_CLASS)\n')); wr('libpk/CDriverGroup.h',t)
t=head('libpk/PKCCustomDrivers.h'); wr('libpk/PKCCustomDrivers.h',sub(t,('class CScriptHost;\n',N+'class CScriptHost;\n')))
# visitors
t=head('libpk/CSoundSystemVisitors.h'); n=rd('libpk/CSoundSystemVisitors.h'); i=n.index('// The visitor that a sound bank sends over its drivers'); add=n[i:n.index('#endif // FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H')]
wr('libpk/CSoundSystemVisitors.h',sub(t,('class CScriptHost;\n',N+'class CScriptHost;\n'),('#endif // FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H','#ifdef FABLE_RETAIL_CDRIVERVISITOR_CLASSES\n'+add+'#endif\n#endif // FABLE_LIBPK_CSOUNDSYSTEMVISITORS_H')))
# CCustomDriver.h: new text with the old name back, options only for BANK_CLASS
t=rd('libpk/CCustomDriver.h'); t=sub(t,('#if defined(FABLE_RETAIL_BANK_CLASS) || defined(FABLE_RETAIL_BANK_LISTS)      //','#ifdef FABLE_RETAIL_BANK_CLASS      //')); t=t.replace('CStreamSoundBank*','CScriptHost*'); t=sub(t,('class CStreamSoundBank;\n',N+'class CScriptHost;\n')); wr('libpk/CCustomDriver.h',t)
# CItem.h
t=rd('libpk/CItem.h'); a='    void Lock();                                    // 0x00C10100: before a bank is loaded, the lists become trees\n    void Unlock();                                  // 0x00C100F0: after it\n'
wr('libpk/CItem.h',sub(t,(a,'#ifdef FABLE_RETAIL_CITEMDISPATCHER_LOCK\n'+a+'#endif\n')))
# CString.h
t=head('engine/CString.h') if False else rd('engine/CString.h'); new='    CString& __fastcall operator<<(const void* pointer);       // 0x00C0DF20: appends the pointer itself with "%p"\n'; old='    CString& __fastcall operator<<(const unsigned short* text); // Native C0DF20 wide appender.\n'
wr('engine/CString.h',sub(t,(new,'#ifdef FABLE_RETAIL_CSTRING_APPEND_POINTER\n'+new+'#else\n'+old+'#endif\n')))
# CAudioFormat.h: landed opt-in back
h=head('libpk/CAudioFormat.h'); i=h.index('#ifdef FABLE_RETAIL_CAUDIOFORMAT_PCM_CTOR'); blk=h[i:h.index('#endif\n',i)+7]
t=rd('libpk/CAudioFormat.h'); assert t.count('};\n#endif')==1; wr('libpk/CAudioFormat.h',t.replace('};\n#endif',blk+'};\n#endif'))
# CBankProcessor.h
t=rd('libpk/CBankProcessor.h'); t=sub(t,('#define FABLE_RETAIL_BANK_LOAD_LOG\n','#ifdef FABLE_RETAIL_BANK_CLASS\n#define FABLE_RETAIL_BANK_LOAD_LOG\n#else\n#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23\n#endif\n'),
 ('#include "libpk/CStreamSoundBank.h"\n','#ifdef FABLE_RETAIL_BANK_CLASS\n#include "libpk/CStreamSoundBank.h"\n#else\n#include "libpk/CScriptHost.h"\n#endif\n'),
 (' CBankProcessor(CBankData*,class CStreamSoundBank*,CLoadLog*);~CBankProcessor();\n','#ifdef FABLE_RETAIL_BANK_CLASS\n CBankProcessor(CBankData*,CStreamSoundBank*,CLoadLog*);~CBankProcessor();\n#else\n CBankProcessor(CBankData*,void*,CLoadLog*);~CBankProcessor();\n#endif\n'),
 (' CBankData*m_pData;CStreamSoundBank*m_pManager;CLoadLog*m_pLog;\n',' CBankData*m_pData;CScriptHost*m_pManager;CLoadLog*m_pLog;\n'),
 (' // The driver-group step of the bank loader (descriptive name). It has no switch any more: the declaration changes no layout and no code,\n // and each row that calls it needs the same one.\n void AddDriverToGroup(unsigned long number,unsigned long group);     // 0x00C2E5A0\n','#if defined(FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS) || defined(FABLE_RETAIL_BANK_CLASS)\n void AddDriverToGroup(unsigned long number,unsigned long group);     // 00C2E5A0\n#endif\n'))
wr('libpk/CBankProcessor.h',t)
