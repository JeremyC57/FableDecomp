"""build.py : writes the kit B_CHARLESS_1 (one new row) from kch/ into $FABLE_KITS_OUT; run with env2 on the tree W"""
import os,shutil,hashlib,struct,re,subprocess
K='/opt/fable_lane/p9_b7/kch/'; W=os.environ['W']+'/'; N='B_CHARLESS_1'; O=os.environ['FABLE_KITS_OUT']+'/'+N; A='0042a990'; S='??MCCharString@@QBE_NABV0@@Z'; FC='009e6530'
shutil.rmtree(O,ignore_errors=True); os.makedirs(O+'/logs')
d=open('/opt/fable_retail/Fable.exe','rb').read(); pe=struct.unpack_from('<I',d,60)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; vs,va,rs,rp=struct.unpack_from('<IIII',d,o+8); b=d[rp+int(A,16)-0x400000-va:][:39].hex()
src='00/42/CCharString_operator_0042a990.cpp'; tst='00/42/CCharString_operator_0042a990_test.cpp'
def w(f,t): open(O+'/'+f,'w').write(t)
F='staged_path\tsha1\tlines\tscratch_location\tkind\thead_sha1\n'
for p,q,k in (('rebuild/src/compiled/'+src,A+'.cpp','new row source'),('rebuild/tests/'+tst,A+'_test.cpp','new row test')):
    assert not os.path.exists(W+p),p
    x=open(K+'p/'+q,'rb').read(); os.makedirs(os.path.dirname(O+'/stage/'+p),exist_ok=True); open(O+'/stage/'+p,'wb').write(x); F+='\t'.join([p,hashlib.sha1(x).hexdigest(),str(x.count(b'\n')),'stage/'+p,k,''])+'\n'
w('FILES.tsv',F)
w('NEW_ROWS.tsv','address\tmodule\tname\tlength\tbytes\tsource\ttest\tpass\tflags\tcompiler\tmanifest\n'+'\t'.join([A,'CCharString','operator<','39',b,src,tst,A+'_TEST PASS','','','add'])+'\n')
w('BOUNDS.tsv','start\tlength\tname\tevidence\n%s\t39\tCCharString::operator<\t%s: FableWin.pdb; 16-byte boundary after padding that follows the ret of 0x0042A961; extent = the tail jump before the next start 0x0042A9B7; gap line of rebuild/manifest/manifest-gaps.tsv\n'%(A,N))
w('LABELS.tsv','address\tname\tevidence\n%s\tCCharString::operator<\tlanded self (FableWin.pdb, one PDB), kit %s\n'%(A,N))
w('SELF_SYMBOLS.tsv','%s\t%s\tRELOCATION_MATCH\t%s\n'%(A,S,S))
L=[l.split('\t') for l in open(W+'rebuild/oracles/reloc_bindings.tsv',errors='replace').read().splitlines()]; h=[q for q in L if q[0]==S]; assert [q[1] for q in h]==[FC],h
w('TABLE_CHANGES.tsv','action\tsymbol\ttarget\twitness\tnote\ndelete\t%s\t%s\t%s\t0x009E6530 is CCharString::FastCompare; no landed row binds operator< there\nadd\t%s\t%s\t0042d131\tthe home of operator<; 0x0042D131 holds the first landed copy in catalog order, identical\n'%(S,FC,h[0][2],S,A))
w('ROWS.txt',A+'\n'); w('rows.txt',A+'\n')
for f,t in (('CATALOG_EDITS.tsv','address\tfield\told\tnew'),('DESCRIPTIVE.tsv','action\taddress\tsymbol\tbasis\tnote'),('GAPS.tsv','host_addr\thost_name\thost_len_raw\thost_len_trimmed\tgap_addr\tgap_len\tgap_bytes'),('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now'),('OPTION_S.tsv','thin\tparent'),('ORACLE_EDITS.tsv','address\tfield\told\tnew'),('OWNERS.tsv','address\tleaf'),('PK_DEBT.tsv','address\tsymbol\temitter'),('RENAMED.tsv','old_symbol\ttarget'),('RESIDUAL_OK.tsv','symbol\treason'),('VT_ACCEPT.tsv',open(W+'rebuild/candidates/manual/naming/link_first/agents/B/kits/B_SPEECH_1/VT_ACCEPT.tsv').readline().rstrip('\n'))): w(f,t+'\n')
for f in ('BOOK_EXTRA.txt','DEFINERS.txt','HDR_AS_HEAD.txt','OWNER_DEFINERS.txt'): w(f,'')
w('EXPECTED_MOVES.tsv',open(K+'MOVES.tsv').read() if os.path.exists(K+'MOVES.tsv') else 'address\tfrom\tto\n')
w('RESIDUAL_OK.tsv','symbol\treason\n%s\tthe name stays, only its address changes: the hits are comments and calls of the inline member CCharString::operator<, whose home is 0x0042A990 now; no table line is left at 0x009E6530\n'%S)
shutil.copy(K+'DIFFCOPY_REF.tsv',O); shutil.copy(K+'DIFFCOPY_OK.txt',O); shutil.copy(K+'COPIES_TO_CURE.tsv',O)
shutil.copy(W+'rebuild/candidates/manual/naming/link_first/agents/B/kits/B_SPEECH_1/land_check.sh',O+'/land_check.sh')
base=subprocess.run(['git','-C',W,'rev-parse','--short=10','HEAD'],capture_output=True,text=True).stdout.strip(); w('README.md',open(K+'README.md').read().replace('__BASE__',base)); print(O,base)
