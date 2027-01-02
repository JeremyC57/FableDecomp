import os,glob,re,struct,sys
W=os.environ['W']+'/rebuild/src/compiled/'
F=lambda a:glob.glob(W+'*/*/*_%s.cpp'%a)[0]
PICK={'00aab110':'00aa9650','00aaee70':'00aae090','00aaeeb0':'00aae2a0','00ac1900':'00abfb90','007ada80':'007abb80','00bba240':'00bb8690'}
MV=open('w/SL1/thin.tsv','w')
for l in open('w/SL1/callee.tsv'):
    a,g,n,c,us=l.rstrip('\n').split('\t'); g=g.replace('??_E','??_G'); us=us.split(); u=PICK.get(a,us[0]); q=F(u)[len(W):]
    cls=re.match(r'\?\?_G(.*)@@UAEPAXI@Z',g)[1]; cn='::'.join(reversed(cls.split('@'))); own=[x for x in c.split(';') if '??1' in x or '??_' in x]
    own=[x for x in c.split(';')][:-1]; d=own[-1].split(' ')
    # the class tables that hold the address in slot 0
    isown=('??1'+cls+'@@') in own[-1]
    t=open(F(a)).read(); print(a,u,cn,'own dtor' if isown else 'base dtor',d[0], re.findall(r'0x01[0-9A-Fa-f]{6}',t)[:2])
    how=('calls the destructor of the class, 0x%s'%d[0].upper()) if isown else ('calls the destructor of the base directly (0x%s); the class has no destructor of its own in its source'%d[0].upper())
    if len(own)>1: how='destroys the members (0x%s), then '%own[0].split(' ')[0].upper()+how
    open(F(a),'w',newline='\n').write('''// %s::`scalar deleting destructor'(unsigned int flags) -- %s;
//   then operator delete when bit 0 of flags is set; returns this
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s bytes; slot 0 of the class table of %s.
// TU: VC7.1 writes the function beside the class table. The file of 0x%s stores the table; that file is included with no code of its own.
#include "../src/compiled/%s"
'''%(cn,how,g,a.upper(),n,cn,u.upper(),q)); MV.write('\t'.join((a,g,u,cn,'own' if isown else 'base',d[0],n))+'\n')
for a,c in (('00aa9650','C3DMeshFileHelpersChunk'),('00aae090','C3DAnimFileHelpersChunk'),('00aae2a0','C3DAnimFileMovementVectorChunk'),('00abfb90','C3DMeshFileMaterialListChunk')):
    s=open(F(a)).read(); s,k=re.subn(r'    virtual ~%s\(\); +// slot 0  (0x\w+)\n'%c,r'    // slot 0: the implicit destructor, \1'+'\n',s); assert k==1; open(F(a),'w',newline='\n').write(s)
