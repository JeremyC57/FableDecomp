"""Type records -> C++ text and -> VC7.1 decorated name. A class key (class / struct / enum) comes from the record itself."""
from common import *
import pdbdata
class Ty:
    PR={0x03:('void','X'),0x10:('signed char','C'),0x20:('unsigned char','E'),0x70:('char','D'),0x71:('__wchar_t','_W'),0x11:('short','F'),0x21:('unsigned short','G'),0x72:('short','F'),0x73:('unsigned short','G'),
        0x12:('long','J'),0x22:('unsigned long','K'),0x74:('int','H'),0x75:('unsigned int','I'),0x13:('__int64','_J'),0x23:('unsigned __int64','_K'),0x76:('__int64','_J'),0x77:('unsigned __int64','_K'),0x40:('float','M'),0x41:('double','N'),0x30:('bool','_N'),0x08:('HRESULT','J')}
    def __init__(s,p): s.p=p; s.used=set()
    def rec(s,i): return s.p.t[i]
    def u(s,b,o=0): return struct.unpack_from('<I',b,o)[0]
    def name(s,i):
        k,b=s.rec(i)
        if k==0x1507:
            q=12; return b[q:].split(b'\0')[0].decode('latin-1')
        return s.p._class(i)[1]
    def key(s,i):
        k=s.rec(i)[0]; return {0x1504:'class',0x1505:'struct',0x1506:'union',0x1507:'enum'}[k]
    def args(s,al):
        k,b=s.rec(al); n=s.u(b); return list(struct.unpack_from('<%dI'%n,b,4))
    def cpp(s,i,d=''):
        """declaration text of declarator d with type i"""
        if i<0x1000:
            t=s.PR.get(i&0xFF)
            if not t: raise ValueError('prim %x'%i)
            return t[0]+(' *' if i&0xF00 else ' ')*1+d if d or i&0xF00 else t[0]
        k,b=s.rec(i)
        if k==0x1001:
            t=s.u(b); a=struct.unpack_from('<H',b,4)[0]; q=('const ' if a&1 else '')+('volatile ' if a&2 else '')
            if t>=0x1000 and s.rec(t)[0]==0x1002 or t<0x1000 and t&0xF00: return s.cpp(t,q+d)
            return q+s.cpp(t,d)
        if k==0x1002:
            t,a=s.u(b),s.u(b,4); m=a>>5&7; w={0:'*',1:'&'}.get(m); q=' const ' if a&0x400 else ''
            if w is None: raise ValueError('member pointer')
            x=w+q+d
            if t>=0x1000 and s.rec(t)[0] in(0x1008,0x1503):
                if s.rec(t)[0]==0x1008:
                    cc=s.rec(t)[1][4]; c={0:'__cdecl ',4:'__fastcall ',7:'__stdcall '}.get(cc,'')
                    return s.cpp(t,'('+c+x+')')
                return s.cpp(t,'('+x+')')
            return s.cpp(t,x)
        if k==0x1503:
            e=s.u(b); n,_=s.p._num(b,8); z=s.p.size(e) or 1; return s.cpp(e,'%s[%d]'%(d,n//z))
        if k in(0x1504,0x1505,0x1506,0x1507):
            n=s.name(i); s.used.add((s.key(i),n)); return n+(' '+d if d else '')
        if k==0x1008:
            r,cc,at,np,al=struct.unpack_from('<IBBHI',b); return s.cpp(r,d+'('+s.alist(al)+')')
        raise ValueError('rec %x'%k)
    def alist(s,al):
        a=s.args(al); return ', '.join('...' if x==0 else s.cpp(x) for x in a) if a else ''
    def mf(s,ty):
        """(return type, class, const, calling convention, arg list)"""
        k,b=s.rec(ty)
        if k!=0x1009: raise ValueError('static')
        r,c,th,cc,at,np,al,adj=struct.unpack('<IIIBBHIi',b[:24]); cst=False
        if th>=0x1000:
            t=s.u(s.rec(th)[1]); 
            if t<0x1000: pass
            elif s.rec(t)[0]==0x1001: cst=bool(struct.unpack_from('<H',s.rec(t)[1],4)[0]&1)
        return r,c,cst,cc,al
    def decl(s,nm,ty,pure=False):
        r,c,cst,cc,al=s.mf(ty); w={7:'__stdcall ',0:'__cdecl '}.get(cc,'')
        if nm.startswith('operator ') and nm.split()[1] not in('new','delete') and re.match(r'operator [A-Za-z_]',nm):
            return 'virtual %s()%s%s;'%(nm,' const' if cst else '',' = 0' if pure else '')
        return 'virtual '+s.cpp(r,w+nm+'('+s.alist(al)+')')+(' const' if cst else '')+(' = 0' if pure else '')+';'
    # ---- decorated names
    def mname(s,q,names):
        """scope text of 'A::B' with back references; templates only as in the record (not supported: None)"""
        if '<' in q: raise ValueError('template')
        o=''
        for x in reversed(q.split('::')):
            if x=='`anonymous-namespace\'' or x.startswith('?A0x'): x='?A0x'
            if x in names: o+=str(names.index(x))
            else:
                if len(names)<10: names.append(x)
                o+=x+'@'
        return o+'@'
    def m(s,i,names,top=True):
        if i<0x1000:
            t=s.PR.get(i&0xFF)
            if not t: raise ValueError('prim')
            return ('PA' if i&0xF00 else '')+t[1]
        k,b=s.rec(i)
        if k==0x1001:
            t=s.u(b); a=struct.unpack_from('<H',b,4)[0]&3
            if t<0x1000 and t&0xF00 or t>=0x1000 and s.rec(t)[0]==0x1002:
                x=s.m(t,names); return 'PQRS'[a]+x[1:] if x[0]=='P' else x
            return s.m(t,names)     # cv of the pointee is written by the pointer
        if k==0x1002:
            t,a=s.u(b),s.u(b,4); mo=a>>5&7; w='P' if mo==0 else 'A' if mo==1 else None
            if w is None: raise ValueError('mptr')
            if a&0x400 and w=='P': w='Q'
            if t>=0x1000 and s.rec(t)[0]==0x1008:
                b2=s.rec(t)[1]; r,cc,at,np,al=struct.unpack_from('<IBBHI',b2); return w+'6'+{0:'A',4:'I',7:'G'}[cc]+s.ret(r,names)+s.margs(al,names)+'Z'
            cv=0
            if t>=0x1000 and s.rec(t)[0]==0x1001: cv=struct.unpack_from('<H',s.rec(t)[1],4)[0]&3; 
            if t>=0x1000 and s.rec(t)[0]==0x1503: raise ValueError('arrptr')
            return w+'ABCD'[cv]+s.m(t,names)
        if k==0x1503: return 'Q'+'A'+s.m(s.u(b),names)
        if k in(0x1504,0x1505,0x1506,0x1507): return {0x1504:'V',0x1505:'U',0x1506:'T',0x1507:'W4'}[k]+s.mname(s.name(i),names)
        raise ValueError('mrec %x'%k)
    def ret(s,r,names):
        x=s.m(r,names); pre=''
        if r>=0x1000 and s.rec(r)[0] in(0x1504,0x1505,0x1506,0x1507): pre='?A'
        if r>=0x1000 and s.rec(r)[0]==0x1001:
            t=s.u(s.rec(r)[1])
            if t>=0x1000 and s.rec(t)[0] in(0x1504,0x1505,0x1506,0x1507): pre='?'+'ABCD'[struct.unpack_from('<H',s.rec(r)[1],4)[0]&3]
        return pre+x
    def margs(s,al,names):
        a=s.args(al)
        if not a: return 'X'
        o='';seen=[]
        for x in a:
            if x==0: return o+'Z'
            t=s.m(x,names)
            if len(t)>1:
                if t in seen: o+=str(seen.index(t)); continue
                # same type written with other back references counts as the same argument
                kx=s.m(x,[]) 
                ks=[z for z,_ in seen_k] if False else None
                if len(seen)<10: seen.append(t)
            o+=t
        return o+'@'
    def decorate(s,cls,nm,ty,acc):
        r,c,cst,cc,al=s.mf(ty); names=[nm] if not nm.startswith('operator') else []
        if nm.startswith('operator'): raise ValueError('operator')
        q=s.mname(cls,names); L={1:'E',2:'M',3:'U'}[acc]
        # one argument table by type index, since the text of a repeated class changes with the back references
        ra=s.ret(r,names); a=s.args(al); o='';tab=[]
        if not a: o='X'
        else:
            for x in a:
                if x==0: o+='Z';break
                key=s.canon(x)
                if key in tab: o+=str(tab.index(key)); continue
                t=s.m(x,names); o+=t
                if len(t)>1 and len(tab)<10: tab.append(key)
            else: o+='@'
        return '?%s@%s%s%s%s%s%sZ'%(nm,q,L,'B' if cst else 'A',{11:'E',7:'G',0:'A'}[cc],ra,o)
    def canon(s,x): return s.m(x,[])
