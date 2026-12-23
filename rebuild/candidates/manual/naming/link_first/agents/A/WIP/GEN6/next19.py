import os,shutil
K=os.environ['KEEP']+'/GEN_OPEN_1'; N=K+'/next'
for f in ('HAND.tsv','DATA_ADDEND.tsv','SELF_MULTI_OK.in','RESIDUAL_OK.in','MOVES_ADD.tsv','DESCRIPTIVE.in','TABLE_ADD.tsv','FUNCLETS.in','VT_ACCEPT.in','README.md','HANDOWN.in'): shutil.copy(K+'/'+f,N+'/'+f)
L=[l for l in open(N+'/HANDOWN.in').read().splitlines() if l[:8] not in ('00c4c8b0','00c62e20')]
LS='?LoadScriptInfo@CMasterObject_00c4c8b0@@QAEXPAUIScriptReader_00c4c8b0@@PAXKPAD1K@Z'
C='??0PKRASlaveObject_Local@@QAE@PAXKKK0@Z'; D='??1PKRASlaveObject_Local@@UAE@XZ'; B='??1PKRASlaveObject@@UAE@XZ'; V='??_7PKRASlaveObject_Local@@6B@'
def a(*q): L.append('\t'.join(q))
a('00c4c8b0',LS,LS,'?g_slaveClass_0139ca38@@3UCSlaveClass_00c4c8b0@@A','?g_RASlaveCallback@@3VPKRASlaveCallback@@A','0139ca38')
a('00c4c8b0',LS,LS,'??0CSBAgents_00c4c8b0@@QAE@PAUCMasterObject_00c4c8b0@@KPAX11@Z',C,'00c62c70')
a('00c4c8b0',LS,LS,'?GetBuffer@CSBAgents_00c4c8b0@@QAEPAXXZ','?GetBuffer@PKRASlaveObject_Local@@QAEPAXXZ','00c62c20')
a('00c62e10','??1T@@QAE@XZ',B,'??_7T@@6B@','??_7PKRASlaveObject@@6B@','012b93d4')
a('00c62e20','??0PKRASlaveObject@@QAE@PAX@Z','??0PKRASlaveObject@@QAE@PAX@Z')
a('00c62e40','?OnComplete@PKRASlaveObject@@UAEX_NJ@Z','?OnComplete@PKRASlaveObject@@UAEX_NJ@Z')
a('00c62f30','?VecDel@T@@QAEPAXI@Z','??_GPKRASlaveObject@@UAEPAXI@Z','?Dtor_00c62e10@T@@QAEXXZ',B,'00c62e10')
a('00c62c20','?M@C_00c62c20@@QAEKXZ','?GetBuffer@PKRASlaveObject_Local@@QAEPAXXZ')
a('00c62c30','?OnComplete@CVtable_012b938c@@UAEX_NJ@Z','?OnComplete@PKRASlaveObject_Local@@UAEX_NJ@Z')
O='??1CTCInventoryItem_00c62bb0@@QAE@XZ'
a('00c62bb0',O,D,'__ehhandler$'+O,'__ehhandler$'+D,'-'); a('00c62bb0',O,D,'??_7CTCInventoryItem_00c62bb0@@6B@',V,'012b938c'); a('00c62bb0',O,D,'??1CInventoryItemBase_00c62bb0@@QAE@XZ',B,'00c62e10')
P='??0CSBAgents_00c62c70@@QAE@PAXK000@Z'
a('00c62c70',P,C,'__ehhandler$'+P,'__ehhandler$'+C,'-'); a('00c62c70',P,C,'??_7CSBAgents_00c62c70@@6B@',V,'012b938c')
a('00c62df0','?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z','??_GPKRASlaveObject_Local@@UAEPAXI@Z','?CLandscapeBackgroundPatch_dtor_00c62bb0@@YIXPAVCLandscapeBackgroundPatch@@@Z',D,'00c62bb0')
F=open(N+'/FUNCLETS.in').read().splitlines(); M=open(N+'/SELF_MULTI_OK.in').read().splitlines(); R='PLAN5 section 0.4: an unwind row is graded inside its parent object and carries the parent symbol. Parent 0x%s.'
for f,o,n,p in (('01216480',O,D,'00c62bb0'),('01216492',P,C,'00c62c70'),('0121649a',P,C,'00c62c70'),('012164a2',P,C,'00c62c70')): a(f,o,n); F.append('\t'.join((f,o,n))); M.append('\t'.join((n,f,R%p.upper())))
for n,p in ((D,'00c62bb0'),(C,'00c62c70')): M.append('\t'.join((n,p,R%p.upper())))
open(N+'/HANDOWN.in','w').write('\n'.join(L)+'\n'); open(N+'/FUNCLETS.in','w').write('\n'.join(F)+'\n'); open(N+'/SELF_MULTI_OK.in','w').write('\n'.join(M)+'\n')
w='libpk has no PDB. '
d=[('00c62e10',B,w+'The destructor of PKRASlaveObject (0x00C62E20, 0x00C62E40, class table 0x012B93D4): it stores that table; its slot 0 calls it.'),
('00c62f30','??_GPKRASlaveObject@@UAEPAXI@Z',w+'Compiler-generated: slot 0 of the class table 0x012B93D4, calls the destructor 0x00C62E10.'),
('012b93d4','??_7PKRASlaveObject@@6B@',w+'The class table of PKRASlaveObject, two slots; stored by 0x00C62E20 and 0x00C62E10.'),
('00c62c70',C,w+'The class is named after the file string ".\\PKRASlaveObject_Local.cpp" of this constructor; it derives from PKRASlaveObject and stores the table 0x012B938C.'),
('00c62bb0',D,w+'The destructor that stores the table 0x012B938C, frees the buffer of 0x00C62C70 and calls the base destructor 0x00C62E10.'),
('00c62df0','??_GPKRASlaveObject_Local@@UAEPAXI@Z',w+'Compiler-generated: slot 0 of the class table 0x012B938C, calls the destructor 0x00C62BB0.'),
('00c62c20','?GetBuffer@PKRASlaveObject_Local@@QAEPAXXZ',w+'Returns the buffer (+0x14) that 0x00C62C70 allocates; its caller 0x00C4C8B0 hands it to the reader.'),
('00c62c30','?OnComplete@PKRASlaveObject_Local@@UAEX_NJ@Z',w+'Slot 1 of the class table 0x012B938C, the override of PKRASlaveObject::OnComplete 0x00C62E40.'),
('012b938c',V,w+'The class table of PKRASlaveObject_Local, two slots; stored by 0x00C62C70 and 0x00C62BB0.')]
open(N+'/DESCRIPTIVE.in','a').write(''.join('add\t%s\t%s\tstyle\t%s\n'%x for x in d))
v=[l for l in open(N+'/VT_ACCEPT.in').read().splitlines() if not l.startswith('00c62e20')]; open(N+'/VT_ACCEPT.in','w').write('\n'.join(v)+'\n')
