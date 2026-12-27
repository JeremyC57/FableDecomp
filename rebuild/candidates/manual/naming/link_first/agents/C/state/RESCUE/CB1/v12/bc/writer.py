import os,glob,re,subprocess
L=os.environ['L']; B=L+'/v12/bc/'; N='PKSerialiseCWriter'
def hd(a):
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.split()[0]
    return subprocess.run(['git','show','HEAD:'+f],capture_output=True).stdout.decode().replace('\r\n','\n')
t=open(L+'/v12/pk7/inc/libpk/PKCBinaryDataWriterStream.h').read()
t=t.replace('''each: 0x012B1B40 (0x00C088B0, 0x00C09AE0) and the interface's 0x012B1AA0 (pure, 0x00C09860). Descriptive names: libpk has no PDB and no RTTI. The interface
// keeps the name under which 0x00C09110, 0x00C172F0 and 0x00C17260 are landed.
struct CRequest_00c09110 {
    virtual''','''each: 0x012B1B40 (0x00C088B0, 0x00C09AE0) and the interface's 0x012B1AA0 (pure, 0x00C09860). Descriptive names: libpk has no PDB and no RTTI. The interface
// is the writer that PKSerialiseCParser keeps (0x00C31990) and ValidateWriter 0x00C31A70 returns.
class PKSerialiseCWriter { public:
    virtual''').replace('CRequest_00c09110',N)
assert 'class PKSerialiseCWriter' in t; open(B+'inc/libpk/PKCBinaryDataWriterStream.h','w').write(t)
t=open(L+'/v12/rv/inc/engine/PKSerialiseCParser.h').read()
a=''' IDataStream* pWriter;
'''
assert t.count(a)==1
t=t.replace(a,'''#ifndef FABLE_RETAIL_PKSERIALISECPARSER_CONSTRUCTORS
 IDataStream* pWriter;
#else   // Retail opt-in: the two constructors, and the writer by its class.
 class PKSerialiseCWriter* pWriter;
 PKSerialiseCParser(IDataStream* reader);         // 0x00C31970
 PKSerialiseCParser(PKSerialiseCWriter* writer);  // 0x00C31990
#endif
''')
open(B+'inc/engine/PKSerialiseCParser.h','w').write(t)
t=open(L+'/v12/pk7/src/00c09110.cpp').read(); t=t.replace('CRequest_00c09110',N); open(B+'src/00c09110.cpp','w').write(t)
t=open(L+'/v12/pk7/src/00c09860.cpp').read()
i=t.index('// Name (NE3'); j=t.index('// Shape:',i)
t=t[:i]+'// Name: the class is the writer of libpk\'s serialise parser; ValidateWriter 0x00C31A70 returns it, and SerialiseBankMetaData 0x00C17820 makes the parser from it. Descriptive: libpk has no PDB.\n'+t[j:]
t=t.replace('CRequest_00c09110',N); t=t.replace('??_GU','??_G').replace('??_GPK','??_GPK'); open(B+'src/00c09860.cpp','w').write(t)
f=lambda t:t.replace('struct CRequest_00c09110;','class PKSerialiseCWriter;').replace('PAUCRequest_00c09110','PAVPKSerialiseCWriter').replace('CRequest_00c09110',N)
t=f(open(B+'src/00c172f0.cpp').read()); open(B+'src/00c172f0.cpp','w').write(t)
open(B+'src/00c17260.cpp','w').write(f(hd('00c17260')))
