#!/usr/bin/env python3
"""pdbtypes.py: class records of FableWin.pdb: bases and member functions, written back as C++. methods(cls) -> list of dicts
(name, access, prop: ''|virtual|static|friend|intro|pure|pureintro, slot (byte offset or None), text (C++ declaration without `virtual`), key)."""
import os,sys,struct,pickle,collections,re
S=os.environ['S']; sys.path.insert(0,S+'/wt_gen/tools/decomp_pipeline/linux_lane/lane_tools/link_first/gen')
import pdbdata
class P(pdbdata.Pdb):
    def _vars(self): pass
PRIM={3:'void',0x10:'signed char',0x20:'unsigned char',0x70:'char',0x11:'short',0x21:'unsigned short',0x71:'wchar_t',0x72:'short',0x73:'unsigned short',0x12:'long',0x22:'unsigned long',
0x74:'int',0x75:'unsigned int',0x13:'__int64',0x23:'unsigned __int64',0x76:'__int64',0x77:'unsigned __int64',0x30:'bool',0x40:'float',0x41:'double',8:'long'}
PROP={0:'',1:'virtual',2:'static',3:'friend',4:'intro',5:'pure',6:'pureintro'}; ACC={0:'public',1:'private',2:'protected',3:'public'}
u4=lambda b,o:struct.unpack_from('<I',b,o)[0]; u2=lambda b,o:struct.unpack_from('<H',b,o)[0]
class T:
    def __init__(s,path=S+'/pdb/debug tlc/FableWin.pdb'):
        s.p=P(path); s.t=s.p.t; s.full=s.p.full; s.used=collections.defaultdict(set)
    def ty(s,i,inner='',use=None):
        """C++ text of type i around the declarator `inner`"""
        j=lambda a,b:a+(' '+b if b and not b.startswith((')',',')) else b)
        if i<0x1000:
            m=i>>8&15; n=PRIM.get(i&0xff,'?%x'%i)
            return j(n+('*' if m else ''),inner)
        k,b=s.t[i]
        if k==0x1001:
            c=u2(b,4)&1; x=u4(b,0); q='const ' if c else ''
            if x>=0x1000 and s.t[x][0]==0x1002: return s.ty(x,(('const '+inner).strip() if c else inner),use)
            return q+s.ty(x,inner,use)
        if k==0x1002:
            x,a=u4(b,0),u4(b,4); mode=a>>5&7
            if mode>1: return '?memberpointer '+inner
            sg='&' if mode==1 else '*'; cq=' const' if a>>10&1 and mode==0 else ''
            y=x
            fn=y>=0x1000 and s.t[y][0] in (0x1008,0x1503)
            d=sg+cq+((' ' if cq else '')+inner if inner else '')
            return s.ty(x,'('+d+')' if fn else d,use)
        if k in (0x1504,0x1505,0x1506,0x1507):
            if k==0x1507: nm=b[12:].split(b'\0')[0].decode('latin1') if False else s.enumname(b); tag='enum'
            else: nm=s.p._class(i)[1]; tag={0x1504:'class',0x1505:'struct',0x1506:'union'}[k]
            if use is not None: use.add((tag,nm))
            return j(nm,inner)
        if k==0x1008:
            rv,al=u4(b,0),u4(b,8)
            if inner.startswith('(*') and b[4]==4: inner='(__fastcall '+inner[1:]
            return s.ty(rv,inner+'('+s.args(al,use)+')',use)
        if k==0x1503: return s.ty(u4(b,0),inner+'[]',use)
        return '?%x'%k+inner
    def enumname(s,b): return b[12:].split(b'\0')[0].decode('latin1')
    def args(s,i,use=None):
        k,b=s.t[i]; n=u4(b,0); L=[u4(b,4+4*q) for q in range(n)]
        return ', '.join('...' if x==0 else s.ty(x,'',use) for x in L)
    def fields(s,i):
        while i:
            k,b=s.t[i]; o,i=0,0
            while o<len(b):
                if b[o]>=0xF0: o+=b[o]&15; continue
                k=u2(b,o)
                nul=lambda q:b.index(b'\0',q)
                if k==0x1400: v,q=s.p._num(b,o+8); yield ('base',u4(b,o+4),v,u2(b,o+2)&3); o=q
                elif k==0x150D: v,q=s.p._num(b,o+8); e=nul(q); yield ('member',b[q:e].decode('latin1'),v,u4(b,o+4),u2(b,o+2)&3); o=e+1
                elif k in(0x1401,0x1402): yield ('vbase',u4(b,o+4)); o=s.p._num(b,s.p._num(b,o+12)[1])[1]
                elif k==0x1409: o+=8
                elif k==0x1404: i,o=u4(b,o+4),len(b)
                elif k==0x150F:
                    e=nul(o+8); nm=b[o+8:e].decode('latin1'); ml=s.t[u4(b,o+4)][1]; q=0
                    while q+8<=len(ml):
                        at,ix=u2(ml,q),u4(ml,q+4); q+=8; off=None
                        if at>>2&7 in(4,6): off=u4(ml,q); q+=4
                        yield ('method',nm,at,ix,off)
                    o=e+1
                elif k==0x1511:
                    at,ix=u2(b,o+2),u4(b,o+4); q=o+8; off=None
                    if at>>2&7 in(4,6): off=u4(b,q); q+=4
                    e=nul(q); yield ('method',b[q:e].decode('latin1'),at,ix,off); o=e+1
                elif k==0x150E: o=nul(o+8)+1
                elif k==0x1510: o=nul(o+8)+1
                elif k==0x1502: o=nul(s.p._num(b,o+4)[1])+1
                else: raise ValueError(hex(k))
    def cls(s,name):
        """(bases [(name, offset)], methods)"""
        if name not in s.full: return None
        k,b=s.t[s.full[name]]; B=[];M=[]
        for f in s.fields(u4(b,4)):
            if f[0]=='base': B.append((s.p._class(f[1])[1],f[2]))
            elif f[0]=='method':
                _,nm,at,ix,off=f; mk,mb=s.t[ix]; use=set()
                if mk!=0x1009: continue
                rv,th,al=u4(mb,0),u4(mb,8),u4(mb,16); const=False
                if th>=0x1000:
                    pk,pb=s.t[th]; x=u4(pb,0)
                    const=x>=0x1000 and s.t[x][0]==0x1001 and u2(s.t[x][1],4)&1
                a=s.args(al,use); 
                if a=='void': a=''
                short=name.split('::')[-1] if '<' not in name else None
                d=nm+'('+a+')'+(' const' if const else '')
                if nm.startswith('~') or nm==short or nm.startswith('__') : txt=d
                elif nm.startswith('operator ') and re.match(r'operator [A-Za-z_]',nm): txt=d
                else: txt=s.ty(rv,d,use)
                M.append(dict(name=nm,access=ACC[at&3],prop=PROP[at>>2&7],slot=off,text=txt,key=(nm,a,bool(const)),use=use,artificial=bool(at>>8&1)))
        return B,M
if __name__=='__main__':
    t=T(); 
    for c in sys.argv[1:]:
        r=t.cls(c); print(c,r and r[0]); [print('  ',m['access'],m['prop'],m['slot'],m['text'],sorted(m['use'])) for m in (r[1] if r else []) if m['prop'] not in('','static','friend')]
