#ifndef FABLE_ENGINE_CFILEFORMATBRUSH_H
#define FABLE_ENGINE_CFILEFORMATBRUSH_H
// (chunk 2055 overlay: one nested opt-in FABLE_RETAIL_CFILEFORMAT_MAPHEADER added at the end of the pack(1) scope; default text unchanged.)
// Retail serialized file records (header wave 2026-11-03, Codex pass 12 row 0x00821010 CMap::LoadBrushesFromFile): define
// FABLE_RETAIL_CFILEFORMATBRUSH. Packing (owner rule 2026-11-03; evidence rows/00821010/PACKING_EVIDENCE.md of the Codex pass 12
// handoff): Ego_r.pdb and FableWin.pdb both keep these records byte-aligned -- CReplaceSerialise / CBaseSerialise 5 bytes
// (ByteLength +0, SerialiseVersionNumber +4), CFileFormatLevel 25 (BrushDataOffset +13), CFileLargeThemePaletteEntry 132,
// CFileFormatBrushHeader 33801, CFileFormatBrush 73 (GameArea +5, ScriptName +21), CFileFormatBrushCell 14 (Height +5),
// CFileFormatBrushThingToMove 37 (UniqueID +5, Position +13), ...ThingToDelete / ...ThingToAdd 13 -- and retail 0x00821010
// addresses every record field at those unaligned displacements (all 2101 bytes graded RELOCATION_MATCH); helper 0x00826A00
// allocates the 73-byte CFileFormatBrush, 0x0051A240 the 25-byte CFileFormatLevel. The pack(1) scope covers exactly these
// records (the class's own header, owner convention); the static asserts below pin every size and the unaligned offsets.
#ifndef FABLE_RETAIL_CFILEFORMATBRUSH
#error engine/CFileFormatBrush.h holds the packed retail file records only: define FABLE_RETAIL_CFILEFORMATBRUSH
#endif
#include <stddef.h>
#ifdef FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5
#include "engine/CCountedPointer.h"
#endif
#include "engine/CAFile.h"
#include "engine/C2DBoxI.h"
#include "engine/C3DVector.h"
#include "engine/C3DAngles.h"
#ifdef FABLE_RETAIL_CFILELARGETHEMEPALETTEENTRY_CTOR_BODY
#include <string.h>
#ifdef _MSC_VER
#pragma intrinsic(memset)
#endif
#endif
#pragma pack(push,1)
template<class T,unsigned short Version>class CBaseSerialise {public:
 unsigned long ByteLength;unsigned char SerialiseVersionNumber;
 CBaseSerialise():SerialiseVersionNumber(Version){}
#ifdef FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5
 static unsigned short FABLE_FASTCALL GetClassVersionNumber(){return Version;}
#endif
#ifdef FABLE_RETAIL_CFILEFORMAT_OLDMAPHEADER12
 // hand4e nested opt-in (row 0x005148D0): FableWin.pdb / Ego_r.pdb ?ConvertPreviousUnknownVersionUp@?$CBaseSerialise@VCOldFileFormatMapHeader1@@$00@@
 // SI?AV?$CCountedPointer@VCOldFileFormatMapHeader1@@@@PBX@Z -- the first step of a version chain (out of line, retail 0x00512C70).
 static CCountedPointer<T> FABLE_FASTCALL ConvertPreviousUnknownVersionUp(const void* old_void);
#endif
 bool ReadFromFile(CAFile&file,CASuspendableProcess*psuspendable_process){
  unsigned long length;file.ReadVar(length,psuspendable_process);
  long old_pos=file.GetPosition();unsigned char version;
  file.ReadVar(version,psuspendable_process);file.SetPosition(old_pos);
  ByteLength=length;file.Read((char*)this+sizeof(ByteLength),length-sizeof(ByteLength),psuspendable_process);
  return true;
 }
};
template<class T,class Old>class CReplaceSerialise {public:
 unsigned long ByteLength;unsigned char SerialiseVersionNumber;
 void ReadFromFile(CAFile&,CASuspendableProcess*);
#ifdef FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5
 static unsigned short FABLE_FASTCALL GetClassVersionNumber(){return (unsigned short)(Old::GetClassVersionNumber()+1);}
 static CCountedPointer<T> FABLE_FASTCALL ConvertPreviousUnknownVersionUp(void* old_void);
#endif
};
class COldFileFormatLevel3;class COldFileFormatBrush;
class CFileFormatLevel:public CReplaceSerialise<CFileFormatLevel,COldFileFormatLevel3>{public:
 long MapDataOffset,ThingDataOffset,BrushDataOffset,NavigationDataOffset,NavigationSectionsOffset;
};
#ifdef FABLE_RETAIL_CFILELARGETHEMEPALETTEENTRY_CTOR_BODY   // opt-in (row 0x0050EE40): Fable.exe expands this constructor there
class CFileLargeThemePaletteEntry {public:
 CFileLargeThemePaletteEntry(){ThemePaletteThemeDefIndex=0;memset(ThemePaletteEntryName,0,sizeof(ThemePaletteEntryName));}
 char ThemePaletteEntryName[128];long ThemePaletteThemeDefIndex;};
#else
class CFileLargeThemePaletteEntry {public:CFileLargeThemePaletteEntry();char ThemePaletteEntryName[128];long ThemePaletteThemeDefIndex;};
#endif
class CFileLargeThemePalette {CFileLargeThemePaletteEntry FileThemePaletteEntry[256];public:
 CFileLargeThemePalette();
 CFileLargeThemePaletteEntry&GetThemePaletteEntry(long index){return FileThemePaletteEntry[index];}
 const CFileLargeThemePaletteEntry&PeekThemePaletteEntry(long index)const{return FileThemePaletteEntry[index];}
};
class CFileFormatBrushHeader:public CBaseSerialise<CFileFormatBrushHeader,1>{public:unsigned long NoBrushes;CFileLargeThemePalette LargeThemePalette;};
class CFileFormatBrush:public CReplaceSerialise<CFileFormatBrush,COldFileFormatBrush>{public:
 C2DBoxI GameArea;char ScriptName[32];float CreationTimeSeconds;long CreationPattern;
 long NumberOfThingsToMove,NumberOfThingsToDelete,NumberOfThingsToAdd;
#ifdef FABLE_RETAIL_CFILEFORMATBRUSH_CONVERTFROMOLD_ONE
 void ConvertFromOld(const COldFileFormatBrush* old_thing);   // opt-in (row 0x0081E4F0): FableWin.pdb and Ego_d.pdb, 0x0081E4F0. Declaration only.
#endif
};
class CFileFormatBrushCell:public CBaseSerialise<CFileFormatBrushCell,1>{public:float Height;unsigned char Theme[3],ThemeBlend[2];};
class CFileFormatBrushThingToMove:public CBaseSerialise<CFileFormatBrushThingToMove,1>{public:unsigned __int64 UniqueID;C3DVector Position;C3DAngles FacingAngles;};
class CFileFormatBrushThingToDelete:public CBaseSerialise<CFileFormatBrushThingToDelete,1>{public:unsigned __int64 UniqueID;};
class CFileFormatBrushThingToAdd:public CBaseSerialise<CFileFormatBrushThingToAdd,1>{public:unsigned __int64 UniqueID;};
#ifdef FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5
// Retail opt-in (Codex 2026-11-10): both PDBs prove sizes9/10/15/17/25,
// Height+5, SoundLayer+17 and MinimapZone+21. These original file records
// reuse this header's existing byte-aligned serialization scope.
class COldFileFormatHeightMapCell1:public CBaseSerialise<COldFileFormatHeightMapCell1,1>{public:
 float Height;
};
class COldFileFormatHeightMapCell2:public CReplaceSerialise<COldFileFormatHeightMapCell2,COldFileFormatHeightMapCell1>{public:
 float Height;unsigned char TextureBlendAlpha;
};
class COldFileFormatHeightMapCell3:public CReplaceSerialise<COldFileFormatHeightMapCell3,COldFileFormatHeightMapCell2>{public:
 float Height;unsigned char TextureBlendAlpha,EngineTheme[3],EngineBlend[2];
#ifdef FABLE_RETAIL_HEIGHTMAP_CELL3_UPGRADE_PASS32
 void ConvertFromOld(const COldFileFormatHeightMapCell2* old_thing) {
    Height = old_thing->Height;
    TextureBlendAlpha = old_thing->TextureBlendAlpha;
    EngineTheme[0] = 1;
    for (long c = 1; c < 3; ++c)
        EngineTheme[c] = 0;
    EngineBlend[0] = 255;
    for (long c = 1; c < 2; ++c)
        EngineBlend[c] = 0;
 }
#endif
};
class COldFileFormatHeightMapCell4:public CReplaceSerialise<COldFileFormatHeightMapCell4,COldFileFormatHeightMapCell3>{public:
 float Height;unsigned char TextureBlendAlpha,EngineTheme[3],EngineBlend[2],Passable,CameraPassable;
};
class COldFileFormatHeightMapCell5:public CReplaceSerialise<COldFileFormatHeightMapCell5,COldFileFormatHeightMapCell4>{public:
 float Height;unsigned char TextureBlendAlpha,EngineTheme[3],EngineBlend[2],Passable,CameraPassable;
 long SoundLayer,MinimapZone;
 void ConvertFromOld(const COldFileFormatHeightMapCell4* old_thing){
  long count=0;
  Height=old_thing->Height;TextureBlendAlpha=old_thing->TextureBlendAlpha;
  count=3;
  for(long c1=0;c1<count;++c1)EngineTheme[c1]=old_thing->EngineTheme[c1];
  count=2;
  for(long c1=0;c1<count;++c1)EngineBlend[c1]=old_thing->EngineBlend[c1];
  Passable=old_thing->Passable;CameraPassable=old_thing->CameraPassable;
  SoundLayer=MinimapZone=0;
 }
};
FABLE_STATIC_ASSERT_AT(96, sizeof(COldFileFormatHeightMapCell5)==25);
FABLE_STATIC_ASSERT_AT(97, offsetof(COldFileFormatHeightMapCell5,SoundLayer)==17);
#endif
#ifdef FABLE_RETAIL_CFILEFORMAT_MAPHEADER
// Nested opt-in (chunk 2055 scout, row 0x00821A80 CMap::LoadFromFile): the three map-file records that row reads, in this header's
// byte-aligned scope. Ego_r.pdb layouts (struct_layouts_egor.tsv): CFileFormatMapHeader 67618 = 0x10822 (retail `push 10822h` at
// 0x00821A9D; ThingUIDCount +5 / +9 read at 0x00821B48, UsingExtraMapCells +0x15 at 0x00821F95, LargeThemePalette +0x16 at 0x00821B54,
// VersionNumber +0x8416 at 0x00821B5D, NoSoundThemeEntries +0x841A at 0x00821DD5, AtmosThemePalette +0x841E (ctor 0x00821ABE; entries'
// ThemePaletteThemeDefIndex at +0x849E, 0x008221BB)); CFileFormatHeightMapCell 21 (fields read at [record+5..+0x14], 0x00821FE3..
// 0x00822098; the same layout as the landed 0x008275B0 model); CFileFormatGameMapCell 11 (AtmosThemes +5, AtmosBlends +8,
// SoundThemePaletteIndex +10: 0x0082238F..0x008223F9). Base templates: FableWin/Ego_r ?ReadFromFile@?$CReplaceSerialise@VCFileFormatMapHeader@@
// VCOldFileFormatMapHeader8@@@@..(0x0051CBB0), ..VCFileFormatHeightMapCell@@VCOldFileFormatHeightMapCell6@@..(0x008275B0, same TU),
// ?ReadFromFile@?$CBaseSerialise@VCFileFormatGameMapCell@@$00@@QAE_NAAVCAFile@@PAVCASuspendableProcess@@@Z (inline in retail).
// No user constructors: FableWin's ??0CFileFormatMapHeader@@QAE@XZ (14i/39b) and ??0CFileFormatGameMapCell@@QAE@XZ (10i/22b) equal the
// implicit ones at plain /Od (fwsize SAME, scout/fwsize.txt); retail expands the map header's (two out-of-line
// ??0CFileLargeThemePalette@@QAE@XZ 0x0050EE40 calls at +0x16 / +0x841E, 0x00821AB6..0x00821AC4) and the game-map cell's (version byte 1,
// 0x00822223).
class COldFileFormatMapHeader8;class COldFileFormatHeightMapCell6;
#ifdef FABLE_RETAIL_CFILEFORMAT_MAPHEADER_CONVERT
// Opt-in (rows 0x004FA7F0, 0x004FA860): the versions 7 and 8 of the map header, 33822 and 67614 bytes in Ego_r.pdb. ConvertFromOld: public in Ego_r.pdb and
// FableWin.pdb, bodies in the header (FableWin.pdb: file_format_map.hpp 173-182 and 201-211); here they stand below, behind _CONVERT_BODY.
class COldFileFormatMapHeader6;
class COldFileFormatMapHeader7:public CReplaceSerialise<COldFileFormatMapHeader7,COldFileFormatMapHeader6>{public:
 unsigned __int64 ThingUIDCount;unsigned long WorldSizeX,WorldSizeY;bool UsingExtraMapCells;
 CFileLargeThemePalette LargeThemePalette;unsigned long VersionNumber,NoSoundThemeEntries;
};
class COldFileFormatMapHeader8:public CReplaceSerialise<COldFileFormatMapHeader8,COldFileFormatMapHeader7>{public:
 unsigned __int64 ThingUIDCount;unsigned long WorldSizeX,WorldSizeY;bool UsingExtraMapCells;
 CFileLargeThemePalette LargeThemePalette;unsigned long VersionNumber,NoSoundThemeEntries;CFileLargeThemePalette AtmosThemePalette;
 void ConvertFromOld(const COldFileFormatMapHeader7* old);                  // 0x004FA7F0
};
#endif
class CFileFormatMapHeader:public CReplaceSerialise<CFileFormatMapHeader,COldFileFormatMapHeader8>{public:
#ifdef FABLE_RETAIL_CFILEFORMAT_MAPHEADER_CONVERT
 void ConvertFromOld(const COldFileFormatMapHeader8* old);                  // 0x004FA860
#endif
 unsigned __int64 ThingUIDCount;unsigned long WorldSizeX,WorldSizeY;bool UsingExtraMapCells;
 CFileLargeThemePalette LargeThemePalette;unsigned long VersionNumber,NoSoundThemeEntries;CFileLargeThemePalette AtmosThemePalette;
 unsigned long StaticMapChecksum;
};
#ifdef FABLE_RETAIL_CFILEFORMAT_MAPHEADER_CONVERT_BODY
// Nested opt-in (rows 0x004FA7F0, 0x004FA860 themselves). Fable.exe calls both out of line (0x0051B940, 0x0051C2F0). Include <stdio.h> before this header.
inline void COldFileFormatMapHeader8::ConvertFromOld(const COldFileFormatMapHeader7* old){
 ThingUIDCount=old->ThingUIDCount;WorldSizeX=old->WorldSizeX;WorldSizeY=old->WorldSizeY;UsingExtraMapCells=old->UsingExtraMapCells;
 LargeThemePalette=old->LargeThemePalette;VersionNumber=old->VersionNumber;NoSoundThemeEntries=old->NoSoundThemeEntries;
 sprintf(AtmosThemePalette.GetThemePaletteEntry(0).ThemePaletteEntryName,"UNINITIALISED");
}
inline void CFileFormatMapHeader::ConvertFromOld(const COldFileFormatMapHeader8* old){
 ThingUIDCount=old->ThingUIDCount;WorldSizeX=old->WorldSizeX;WorldSizeY=old->WorldSizeY;UsingExtraMapCells=old->UsingExtraMapCells;
 LargeThemePalette=old->LargeThemePalette;VersionNumber=old->VersionNumber;NoSoundThemeEntries=old->NoSoundThemeEntries;
 AtmosThemePalette=old->AtmosThemePalette;StaticMapChecksum=0;
}
#endif
class CFileFormatHeightMapCell:public CReplaceSerialise<CFileFormatHeightMapCell,COldFileFormatHeightMapCell6>{public:
 float Height;unsigned char TextureBlendAlpha,EngineTheme[3],EngineBlend[2],Passable,CameraPassable;
 signed char SoundLayerPaletteIndex,MinimapZone;bool ShorePoint,NavPreferred;
};
class CFileFormatGameMapCell:public CBaseSerialise<CFileFormatGameMapCell,1>{public:
 unsigned char AtmosThemes[3],AtmosBlends[2];signed char SoundThemePaletteIndex;
};
#endif
#pragma pack(pop)
#ifdef FABLE_RETAIL_CFILEFORMAT_MAPHEADER
FABLE_STATIC_ASSERT_AT(129, sizeof(CFileFormatMapHeader)==0x10822);
FABLE_STATIC_ASSERT_AT(130, offsetof(CFileFormatMapHeader,ThingUIDCount)==5);
FABLE_STATIC_ASSERT_AT(131, offsetof(CFileFormatMapHeader,UsingExtraMapCells)==0x15);
FABLE_STATIC_ASSERT_AT(132, offsetof(CFileFormatMapHeader,LargeThemePalette)==0x16);
FABLE_STATIC_ASSERT_AT(133, offsetof(CFileFormatMapHeader,VersionNumber)==0x8416);
FABLE_STATIC_ASSERT_AT(134, offsetof(CFileFormatMapHeader,NoSoundThemeEntries)==0x841A);
FABLE_STATIC_ASSERT_AT(135, offsetof(CFileFormatMapHeader,AtmosThemePalette)==0x841E);
FABLE_STATIC_ASSERT_AT(136, sizeof(CFileFormatHeightMapCell)==21);
FABLE_STATIC_ASSERT_AT(137, offsetof(CFileFormatHeightMapCell,SoundLayerPaletteIndex)==17);
FABLE_STATIC_ASSERT_AT(138, offsetof(CFileFormatHeightMapCell,NavPreferred)==20);
FABLE_STATIC_ASSERT_AT(139, sizeof(CFileFormatGameMapCell)==11);
FABLE_STATIC_ASSERT_AT(140, offsetof(CFileFormatGameMapCell,SoundThemePaletteIndex)==10);
#endif
FABLE_STATIC_ASSERT_AT(142, sizeof(CFileFormatLevel)==25);
FABLE_STATIC_ASSERT_AT(143, sizeof(CFileLargeThemePaletteEntry)==132);
FABLE_STATIC_ASSERT_AT(144, sizeof(CFileLargeThemePalette)==33792);
FABLE_STATIC_ASSERT_AT(145, sizeof(CFileFormatBrushHeader)==33801);
FABLE_STATIC_ASSERT_AT(146, sizeof(CFileFormatBrush)==73);
FABLE_STATIC_ASSERT_AT(147, sizeof(CFileFormatBrushCell)==14);
FABLE_STATIC_ASSERT_AT(148, sizeof(CFileFormatBrushThingToMove)==37);
FABLE_STATIC_ASSERT_AT(149, sizeof(CFileFormatBrushThingToDelete)==13);
FABLE_STATIC_ASSERT_AT(150, sizeof(CFileFormatBrushThingToAdd)==13);
FABLE_STATIC_ASSERT_AT(151, offsetof(CFileFormatLevel,BrushDataOffset)==13);
FABLE_STATIC_ASSERT_AT(152, offsetof(CFileFormatBrush,GameArea)==5);
FABLE_STATIC_ASSERT_AT(153, offsetof(CFileFormatBrush,ScriptName)==21);
FABLE_STATIC_ASSERT_AT(154, offsetof(CFileFormatBrushCell,Height)==5);
FABLE_STATIC_ASSERT_AT(155, offsetof(CFileFormatBrushThingToMove,UniqueID)==5);
FABLE_STATIC_ASSERT_AT(156, offsetof(CFileFormatBrushThingToMove,Position)==13);
#endif
#if defined(FABLE_RETAIL_CFILEFORMAT_OLDMAPHEADER12) && !defined(FABLE_RETAIL_CFILEFORMAT_OLDMAPHEADER12_DEFINED)
#define FABLE_RETAIL_CFILEFORMAT_OLDMAPHEADER12_DEFINED
// hand4e opt-in (row 0x005148D0, with FABLE_RETAIL_CFILEFORMAT_HEIGHTMAP_V5): the first two map-header versions, Ego_r.pdb / FableWin.pdb
// COldFileFormatMapHeader1 : CBaseSerialise<COldFileFormatMapHeader1,1> and COldFileFormatMapHeader2 : CReplaceSerialise<..2, ..1>, no
// members of their own (5 bytes each, byte-aligned like the other records). COldFileFormatMapHeader2::ConvertFromOld(const
// COldFileFormatMapHeader1* old_header) (FableWin 0x01CC8670) holds only a debug ASSERT: empty in the release build.
#pragma pack(push,1)
class COldFileFormatMapHeader1:public CBaseSerialise<COldFileFormatMapHeader1,1>{};
class COldFileFormatMapHeader2:public CReplaceSerialise<COldFileFormatMapHeader2,COldFileFormatMapHeader1>{public:
 void ConvertFromOld(const COldFileFormatMapHeader1* old_header){}
};
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(1001, sizeof(COldFileFormatMapHeader1)==5);
FABLE_STATIC_ASSERT_AT(1002, sizeof(COldFileFormatMapHeader2)==5);
#endif
