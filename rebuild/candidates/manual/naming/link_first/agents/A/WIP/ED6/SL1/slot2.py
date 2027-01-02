import sys,os,struct,re,glob; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
TB={'00d906d0':0x12d5a5c,'00d90770':0x12d5a5c,'00d90790':0x12d5a5c,'00d90a50':0x12d5a78,'00d90af0':0x12d5a78,'00d90b10':0x12d5a78,'00e02870':0x12df55c,'00e02930':0x12df55c,'00ea7a60':0x12ee4dc,'00ea7b00':0x12ee4dc,'00ea7b20':0x12ee4dc,'00ef3e20':0x12f6450,'00ef3ec0':0x12f6450,'00ef3ee0':0x12f6450}
for a,t in TB.items():
    N=['%08x'%struct.unpack('<I',rd(t+4*i,4))[0] for i in range(7)]; nm=[sorted(x for x in BY.get(x,[]) if x[0]=='?') for x in N]; assert all(len(n)==1 for n in nm),(a,N,nm); nm=[n[0] for n in nm]
    p=glob.glob('w/SL1/s2/rebuild/tests/*/*/*_%s_test.cpp'%a)[0]; s=open(p).read(); assert 'slot_' not in s
    cls=re.match(r'\?\?_G(.*)@@UAEPAXI@Z',nm[0])[1]; names=list(enumerate(nm))[1:]; lines=['extern "C" void slot_0();                                            // the deleting destructor in the object']; chk=['own_table[0] == (void*)slot_0']
    for i,n in names:
        x='"/alternatename:%s=_not_called"'%n
        if x in s: s=s.replace(x,'"/alternatename:%s=_slot_%d"'%(n,i)); lines.append('extern "C" void slot_%d() { not_called(); }'%i); chk.append('own_table[%d] == (void*)slot_%d'%(i,i))
        else: print(a,'slot',i,'is in the object itself',n[:70])
    assert 'slot_2' in ' '.join(chk),a
    i=s.index('extern "C" void not_called()'); j=s.index('\n',i)+1
    al='' if '_own_table=' in s else '#pragma comment(linker, "/alternatename:_own_table=??_7%s@@6B@")\n'%cls
    al+='#pragma comment(linker, "/alternatename:_slot_0=%s")\n'%nm[0]
    dc='extern "C" void* own_table[];                                       // the class table in the row\'s object\n'
    s=s[:j]+'// The class table as in Fable.exe (0x%08X): each slot leads to the function that the exe has there, slot 2 to the Init of the class itself (0x%s).\n'%(t,N[2].upper())+al+dc+'\n'.join(lines)+'\nstatic int table_ok()\n{\n    return '+'\n        && '.join(chk)+';\n}\n'+s[j:]
    m=re.search(r'\n    std::printf\(ok \?',s); s=s[:m.start()]+'\n    ok &= table_ok();'+s[m.start():]; open(p,'w').write(s)
    print(a,N,nm[2][:60],len(chk))
