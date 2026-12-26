"""0x0129AAF4: CCharString::NullChar in rows with a class CCharString of their own"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
R='00407e10 004380a0 004b64e0 004fb880 005dc020 0069d090 00830150 009cc750 009ecb70 0099f4d0 006ba030 00995ae0 00702d10 0083b3e0 0083d710 009bba40 00402130 004138d0 0076d640 00997bb0 00998010 00a36140 00a36350 00a38420 00aaf5b0 008e72d0 00404720 004b7980 00995f50 00998250 00cd5170 009ce050 009eb2c0 0099f450'.split()
fresh(*R)
for a in R:
    t,n=rd(path(a))
    m=re.search(r'^extern (?:const )?char (\w*(?:mpty|0129aaf4|0129AAF4)\w*)\[1?\];.*\n',t,re.M); s=m[1]; t=t[:m.start()]+t[m.end():]
    k=re.search(r'^class CCharString\s*\{',t,re.M); one='}' in t[k.end():t.index('\n',k.end())]
    fr='    friend class CDataOutputStream;\n' if a=='00995ae0' else ''
    ins='protected: static const char NullChar; ' if one else '\nprotected:\n    static const char NullChar;                        // 0x0129AAF4\n'+fr
    rest=t[k.end():]
    if one: assert rest.startswith('public:'),a
    elif rest.startswith(' public:'): rest='public:'+rest[8:]
    elif rest.startswith('protected:'): pass
    elif rest.startswith('\n'):
        rest=rest[1:]
        if not re.match(r'(public|protected|private):',rest): rest='private:\n'+rest
    else: raise SystemExit(a+repr(rest[:40]))
    c=t[:k.end()].replace(s,'CCharString::NullChar')+ins; e=rest.index('\n};\n') if not one else rest.index('}};')
    rest=re.sub(r'\b%s\b'%s,'&NullChar',rest[:e])+re.sub(r'\b%s\b'%s,'&CCharString::NullChar',rest[e:])
    if a in ('009bba40','00404720'): rest=rest.replace('    char* GetString() const','    const char* GetString() const')
    if a=='009bba40': rest=rest.replace('char* text = PStringToClean->GetString();','char* text = const_cast<char*>(PStringToClean->GetString());')
    t=c+rest; assert s not in t,(a,s); wr(path(a),t,n)
