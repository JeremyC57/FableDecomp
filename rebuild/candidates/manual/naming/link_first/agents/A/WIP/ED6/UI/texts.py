"""texts.py DIR : texts of C_UISTATE_1 from HEAD's (lanes/ED2/snap): 005ff190 (switches of its sibling 0060c900, seven pragma pairs) and 00429cfb"""
import os,sys,re,glob,subprocess
S=os.environ['S']; K=S+'/keep/ED6/'; d=sys.argv[1]; drop=open(K+'UI/drop.txt').read().split()+['-FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22','-FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26']
subprocess.check_call(['python3',K+'UI/t.py',d,'p']+drop); f=glob.glob(d+'/rebuild/src/compiled/*/*/*_005ff190.cpp')[0]; t=open(f,encoding='latin1').read()
def r(a,b,n=1):
    global t; assert t.count(a)==n,(t.count(a),a[:90]); t=t.replace(a,b)
i=t.index('// Inferred: loop entry tests'); j=t.index('#define FABLE_'); t=t[:i]+'''// Inferred: loop entry tests, their presence MEASURED (without them: DIFFER 4176v4176), their spelling inferred; c2 folds each into its loop's test:
//   - the three cards loops: `if (!cards.empty())` -- STLport's list::empty() is the same `_M_next == _M_node` test as
//     `begin() != end()`. The iterator stays declared with the list (in the for-init: DIFFER 4176v4176).
//   - the regions loop (least usual spelling) `unsigned long i = 0; if (i < regions.size()) for (; i < regions.size(); ++i)` -- the guard must be the
//     loop's own condition: `!regions.empty()`, `regions.size() > 0`, `!= 0`, `regions.size()` each add a separate test (DIFFER 4192v4176).
// Out-of-line copies with the bodies of their homes: the switches with which the row 0x0060C900 carries this function and the map<unsigned long, CUIState>.
// Inline-budget: inline_depth(0), seven pairs, each round one call of CCountedPointer<CComponent>::Reset 0x00429C6F that Fable.exe makes, in the order of the text: 0x005FF208,
//   0x005FF454, 0x005FF4E2, 0x005FF571, 0x005FF978, 0x005FF9B3, 0x005FF9E1. At 0x005FF8EC and 0x005FFD4B Fable.exe expands it, there is no pair. Reset has the size body of its home
//   here, so its cost is lower and VC7.1 expands all nine: without the pairs 4,788 bytes for 4,176, without a single one 4,288, 4,244, 4,244, 4,244, 4,288, 4,288, 4,272.
//   No flag does it: /d2inlT20, 30, 40, 50, 56, 60, 64, 68, 72, 76, 80, 90 give 3,316 to 4,788 bytes, never the function. The same pairs stand in 0x0060C900.
// Inline-budget: FABLE_RETAIL_STLP_CUISTATE_MAP_GETSIZE_OUTOFLINE (shared header) -- Fable.exe calls map<unsigned long, CUIState>::operator[] 0x0042D5B1 at every state lookup
//   here; without the switch VC7.1 expands the size body (4,568 bytes for 4,176).
// Inline-budget: FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE (shared header) -- operator[] 0x0042D5B1 calls the tree walk 0x0042AD6C.
'''+t[j:]
i=t.index('// Inline-budget: FABLE_RETAIL_TARGET_GETTC_LOOKUP_PASS33'); j=t.index('#define',i); t=t[:i]+t[j:]
i=t.index("// The unit's earlier use of the implicit std::map<long"); j=t.index('void CTCInventoryMap::CreateMapMarkers(',i); t=t[:i]+t[j:]
for x in ['stlport/fable_action_params_list.h','rebuild_abi.h']+sys.argv[2:]: r('#include "%s"\n'%x,'')
open(f,'w',encoding='latin1').write(t)
x=open(K+'L3/e2.py').read(); i=x.index("T['00429cfb']='''")+len("T['00429cfb']='''"); h=glob.glob(S+'/lanes/ED2/snap/rebuild/src/compiled/*/*/*_00429cfb.cpp')[0]; g=d+'/'+h.split('/snap/')[1]; os.makedirs(os.path.dirname(g),exist_ok=True); open(g,'w',encoding='latin1').write(x[i:x.index("'''",i)]); open(d+'/rows','w').write('00429cfb\n005ff190\n')
