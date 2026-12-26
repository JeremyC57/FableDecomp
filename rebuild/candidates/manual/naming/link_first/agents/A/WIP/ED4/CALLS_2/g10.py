"""E4_CALLS_2, part 10: callees declared as the PDBs have them (static members of CAFile / CBankFileAsyncData, CTCScriptedControl::CActionBase, CTCGatherPointBase)"""
import os,sys,re; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
from g1 import sub
fresh('004a3200','00904030','0094b740','00bdc450','00ae8810')
sub('004a3200',(r'^bool __fastcall IsPathFile\(const CWideString& path\);.*\n',''),
 (r'^(    static bool __fastcall PathExists\(const CWideString&\);.*)$',lambda m:m[1]+'\n    static bool __fastcall IsPathFile(const CWideString& path);   // 0x00999A30'),(r'&& IsPathFile\(path\)','&& CAFile::IsPathFile(path)'))
sub('0094b740',(r'^struct CTCPub \{.*\n    void RemoveCustomer\(CThing\* customer\);.*\n','class CTCGatherPointBase { public:\n    void RemoveAsUser(const CThing& thing);     // 0x007FFDB0\n};\nstruct CTCPub : public CTCGatherPointBase {      // interface 0x7B on the pub building\n'),(r'pub->RemoveCustomer\(PBrain->PCreature\)','pub->RemoveAsUser(*PBrain->PCreature)'))
sub('00bdc450',(r'^void __fastcall DiscardAsyncData\(CCountedPointer<CBankFileAsyncData>\* data\);.*$','class CBankFileAsyncData { public:\n    static void __fastcall DiscardAsyncData(CCountedPointer<CBankFileAsyncData>& data);   // 0x009D68A0\n};'),(r'DiscardAsyncData\(&LoadingPatches\)','CBankFileAsyncData::DiscardAsyncData(LoadingPatches)'))
sub('00904030',(r'^namespace NTCScriptedControl \{\nstruct CActionBase \{(.*)\n    virtual void v00\(\);\n\};\n\}\n\n',''),
 (r'^(class CTCScriptedControl \{ public:.*)$',lambda m:m[1]+'\n    class CActionBase { public:                    // vtable 0x01265504\n        virtual void v00();\n    };'),
 (r'AddAction\(NTCScriptedControl::CActionBase\* action\)','AddAction(CActionBase* action)'),(r'struct CActionFollowCreature : CActionBase \{','struct CActionFollowCreature : CTCScriptedControl::CActionBase {'))
