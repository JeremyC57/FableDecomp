import os,glob,re
D=os.environ['L']+'/v12/pk1/'; W={}
for l in open(D+'hand2.tsv'):
    q=l.rstrip('\n').split('\t')
    if len(q)==4 and q[0]==q[3]: W[q[0]]=(q[1],q[2])
def sub(a,*p):
    f=D+'src/%s.cpp'%a; s=open(f).read(); o=s
    for x,y in p:
        if x not in s: print(a,'NOT FOUND',x[:60])
        s=s.replace(x,y)
    open(f,'w').write(s)
for f in sorted(glob.glob(D+'src/00c3*.cpp')):
    s=open(f).read(); o=s
    for x,y in (('SetupEventNotification 0x00C3C4E0','SetLocalDesc 0x00C3C4E0'),('landed Close 0x00C3C450','landed Release 0x00C3C450'),('and Close 0x00C3C450','and Release 0x00C3C450'),('Close @ 0x00C3C450','Release @ 0x00C3C450')): s=s.replace(x,y)
    if s!=o: open(f,'w').write(s); print(f[-12:-4],end=' ')
sub('00c3c7a0',("buffer's Destroy 0x00C4D9B0 (stand-in spelling, the create unit)","buffer's Release 0x00C4D9B0"),(', was the stand-in ?Rebuild@CDeviceBuffer_00c3c7a0)',')'))
sub('00c3cd00',('CSalBuffer::CreateCombatAction(void*)','CodaCreateBuffer(const _CBUFFERDESC* pDesc)'),("so the classes are named after their vtables; the catalog's member name\n// is kept, the real one is unknown.","GameCODA's buffers; the names are the SDK's."),('Initialise(void*) @ 0x00C3C6B0','CSalBuffer::Create @ 0x00C3C6B0'))
sub('00c3c4e0',("the class is named after its vtable. The member name is the catalog's; the real one is unknown.","the names are those of GameCODA SDK 2.10 (CSalBufferBase)."))
sub('00c3c4b0',("Identity (descriptive; libpk has no PDB or RTTI): the class named by its vtable 0x012B4F74","Identity (GameCODA SDK 2.10, CSalBufferBase; no PDB or RTTI): the class with the vtable 0x012B4F74"),(" `SetDesc` is a descriptive name (NOTES).",""))
sub('00c33120',("under the class's established descriptive name CSalBufferBase","(GameCODA SDK 2.10: CSalBufferBase)"))
for f in sorted(glob.glob(D+'src/*.cpp')):
    a=f[-12:-4]; s=open(f).read()
    if a not in W: continue
    o,n=W[a]; m=re.search(r'// Naming \(([^)]*)\): the self was (\S+?)\.?\n',s)
    if o==n and m: s=s.replace(m[0],''); print(a,'self line dropped')
    elif m and m[2]!=o: s=s.replace(m[0],'// Naming (%s): the self was %s.\n'%(m[1],o)); print(a,'self line put right')
    open(f,'w').write(s)
