import glob,re,sys; W=__import__('os').environ['W']+'/rebuild/'
h=W+'include/engine/CMeshDataBankEntry.h'; s=open(h).read(); a="    friend class C3DMeshLODInfo;\n#endif\n"; assert s.count(a)==1
if 'BANK_FRIEND' not in s:
    s=s.replace(a,a+"""#ifdef FABLE_RETAIL_CMESHDATABANKENTRY_BANK_FRIEND
    // Opt-in (row 0x00A243B0 CMeshDataBank::NotifyEntryUpdated): the bank calls the private virtual Reset (slot 3; both PDBs give `EAEXXZ` to the three overrides).
    friend class CMeshDataBank;
#endif
"""); open(h,'w').write(s)
h=W+'include/engine/CGraphicInfo.h'; s=open(h).read(); a="private:\n#if defined(FABLE_RETAIL_CGRAPHICINFO_CONSTRUCT) || defined(FABLE_RETAIL_CGRAPHICINFOFRAME_FREE) || defined(FABLE_RETAIL_CGRAPHICINFO_SPRITE)\n    CGraphicDataBank::CGraphicHeader Header;\n"; assert s.count(a)==1
if 'CGRAPHICINFO_ISVALID' not in s:
    s=s.replace(a,"""#ifdef FABLE_RETAIL_CGRAPHICINFO_ISVALID
    // Opt-in (row 0x009FD910 CGraphicDataBank::NotifyEntryUpdated): FableWin.pdb ?IsValid@CGraphicInfo@@ABE_NXZ, private, so the bank is a friend. Expanded in
    // Fable.exe (0x009FD942: the word at +0x24 compared with -1, the Index of an empty entry); the body is read from there. No layout change.
private:
    friend class CGraphicDataBank;
    bool IsValid() const {return Index!=-1;}
#endif
"""+a); open(h,'w').write(s)
f=glob.glob(W+'src/compiled/*/*/*_00a243b0.cpp')[0]; s=open(f).read(); i=s.index("struct CBankEntry_00a243b0 {")
s=s[:i]+"""#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_VT_CMESHDATABANK                  // every override with its access of both PDBs and its slot of table 0x0129CE94
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANKENTRY_BANK_FRIEND
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD            // CMeshDataBankEntry with Sizeof (slot 2) and Reset (slot 3)
#include "fable_string.h"
#include "engine/CMeshDataBank.h"
#include "engine/CMeshDataBankEntry.h"

void CMeshDataBank::NotifyEntryUpdated(unsigned long type, unsigned long index, const CArray<char>& data)
{
    CMeshDataBankEntry* entry = index < MeshesAndAnimations.size() ? MeshesAndAnimations[index] : 0;
    if (entry) {
        entry->Reset();
        InitialiseEntry(type, index, data);
    } else {
        NotifyEntryAdded(type, index, data);
    }
}
"""; open(f,'w').write(s)
f=glob.glob(W+'src/compiled/*/*/*_009fd910.cpp')[0]; s=open(f).read(); i=s.index("struct CArrayChar;")
s=s[:i]+"""#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CGRAPHICINFO_ISVALID
#include "engine/CGraphicInfo.h"

void CGraphicDataBank::NotifyEntryUpdated(unsigned long type, unsigned long index, const CArray<char>& data)
{
    if (index < GraphicList.size() && GraphicList[index].IsValid())
        NotifyEntryRemoved(index);
    NotifyEntryAdded(type, index, data);
}
"""; open(f,'w').write(s)
