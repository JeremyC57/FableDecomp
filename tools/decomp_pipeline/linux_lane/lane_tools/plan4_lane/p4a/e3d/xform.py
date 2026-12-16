# xform.py ADDR CLASS VFT HEADSRC OUT : factory row -> class const virtual CreateNewInstance on the shared retail chunk bases
import sys,re,subprocess,os
a,cls,vft,src,out=sys.argv[1:6]
S=os.environ['S']; t=open(src).read()
# slots -> virtual decls of this class
sl=subprocess.run([sys.executable,S+'/p4a/vft2/slots.py',vft],capture_output=True,text=True).stdout
decl={}
for l in sl.splitlines():
    m=re.match(r'\s+(\d+) ([0-9a-f]{8}) (\S+)',l)
    if not m: continue
    s,ad,n=int(m.group(1)),m.group(2),m.group(3)
    if '@'+cls+'@@' not in n or n.startswith('??_'): continue
    meth=n[1:n.index('@')]
    D={'GetChunkDescription':'virtual const CCharString GetChunkDescription() const;',
       'GetChunkInfo':'virtual const CCharString GetChunkInfo() const;',
       'ReadFromFile':'virtual void ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&);',
       'WriteToFile':'virtual void WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const;',
       'CreateNewInstance':'virtual CChunkedFileChunk* CreateNewInstance() const;',
       'IsSuperChunk':'virtual int IsSuperChunk() const;','IsUnknownType':'virtual int IsUnknownType() const;'}
    decl[s]='    %s%s// slot %d 0x%s'%(D[meth],' '*max(1,88-len(D[meth])),s,ad.upper())
def cut_block(t,start_re):
    m=re.search(start_re,t,re.M)
    if not m: return t,False
    i=m.start(); j=t.index('\n};',i)+3
    return t[:i]+t[j:].lstrip('\n') if False else t[:i]+t[j+1:],True
for pat in [r'^class CCharString \{',r'^class CChunkedFileChunk \{',r'^class CChunkedFileSuperChunk \{',r'^struct C3DMeshFileChunk \{',r'^struct CChunkedFileChunkFactory \{',r'^struct '+cls+r'Factory\b']:
    t,_=cut_block(t,pat)
t=re.sub(r'^\S[^\n]*'+cls+r'Factory::CreateNewInstance\(\)\n\{\n.*?\n\}\n?','',t,flags=re.M|re.S)
t=t.replace('C3DMeshFileChunk','CChunkedFileSuperChunk')
# derived class: drop plain decls of slot methods, add the virtuals
m=re.search(r'^class '+cls+r' : public (CChunkedFile\w+) \{ public:\n',t,re.M)
assert m, 'class header line'
i=m.end(); j=t.index('\n};',i)
body=t[i:j]
body='\n'.join(l for l in body.split('\n') if not re.match(r'\s+(const )?(void|CCharString|const CCharString) (WriteToFile|ReadFromFile|GetChunkInfo|GetChunkDescription)\(',l))
decl[9]='    virtual CChunkedFileChunk* CreateNewInstance() const;'+' '*42+'// slot 9 0x'+a.upper()
body+='\n'+'\n'.join(decl[s] for s in sorted(decl))
t=t[:i]+body+t[j:]
inc='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CCHUNKEDFILECHUNK\n#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK\n#include "engine/CChunkedFileSuperChunk.h"\n'
k=[mm.start() for mm in re.finditer(r'^(#|class|struct|typedef|CCharString)',t,re.M)][0]
t=t[:k]+inc+t[k:]
newexpr=re.findall(r'return RegisterNewChunk\((.*)\);',open(src).read())[-1]
newexpr=re.sub(r'^\((CChunkedFileChunk|CChunkedFileSuperChunk|C3DMeshFileChunk)\*\)(\(void\*\))?','',newexpr)
t=t.rstrip('\n')+'\n\nCChunkedFileChunk* %s::CreateNewInstance() const\n{\n    return InitNewInstance(%s);\n}\n'%(cls,newexpr)
# leaf + identity
t=re.sub(r'^// Leaf:[^\n]*\n','',t,flags=re.M)
first=t.index('\n')+1
t=t[:first]+'''// Leaf: ?CreateNewInstance@%s@@UBEPAVCChunkedFileChunk@@XZ
// Identity (P4A_E3D): slot 9 of %s's vftable 0x%s; the Ego_r.pdb and FableWin.pdb name sets (a public const virtual: the
//   prototype chunk creates its sibling). Was the made-up ?CreateNewInstance@%sFactory@@... on a factory stand-in whose slot-10
//   RegisterNewChunk is the chunk's own protected virtual InitNewInstance. The bases are the shared retail engine/CChunkedFileChunk.h /
//   engine/CChunkedFileSuperChunk.h (their vftable names every slot); the class keeps its row-local retail-layout model, now with the PDB
//   virtuals of its vftable (the shared class header does not expand the constructor here as retail does).
'''%(cls,cls,vft.upper(),cls)+t[first:]
t=t.replace('%sFactory::CreateNewInstance()'%cls,'%s::CreateNewInstance() const'%cls,1) if t.count('// '+cls+'Factory::CreateNewInstance()') else t
open(out,'w').write(t)
