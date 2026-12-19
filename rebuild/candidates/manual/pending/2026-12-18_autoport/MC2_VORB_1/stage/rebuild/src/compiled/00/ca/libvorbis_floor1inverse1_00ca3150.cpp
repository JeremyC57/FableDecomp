// floor1_inverse1(vorbis_block*,vorbis_look_floor*) -- Unpack one channel's floor-1 posts from the packet: endpoint amplitudes, the partition class cascades, then every post unwrapped against the line predicted from its neighbours (unused posts flagged 0x8000); NULL when the floor is unused or the packet ends early.
// Source: libvorbis 1.0.1 lib/floor1.c floor1_inverse1, unchanged (the lane holds no libvorbis vendor tree, so no lib_verify
//   proof line; the body byte-matches the binary as written).
// Leaf: @floor1_inverse1@8
// Flags: /TC /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA3150, 707 bytes, `__fastcall` (vb in ecx, look in edx). libpk's statically linked Xiph
//   libvorbis 1.0.1 ("Xiph.Org libVorbis I 20030909"), lib/floor1.c, reached only through floor1_exportbundle's inverse1 slot.
// Callees: oggpack_read 0x00C915A0, _vorbis_block_alloc 0x00C8F0D0, vorbis_book_decode 0x00C96430 and the floor1.c statics
//   ilog 0x00CA1790 / render_point 0x00CA1E00 (local copies `static __declspec(noinline)`, as the landed floor1_encode
//   0x00CA2BB0 and floor1_inverse2 0x00CA3420).
// Layout: engine/Vorbis.h (look->posts +0x504, quant_q +0x50C, vi +0x510; ci->fullbooks +0xB20).
#include "engine/Vorbis.h"
#include <stdlib.h>
long __fastcall oggpack_read(oggpack_buffer*,int);
void* __fastcall _vorbis_block_alloc(vorbis_block*,long);
long __fastcall vorbis_book_decode(codebook*,oggpack_buffer*);
// Fidelity: Original C file-local helpers retain their source names and local linkage.
static __declspec(noinline) int ilog(unsigned int v){
  int ret=0;
  while(v){
    ret++;
    v>>=1;
  }
  return(ret);
}
static __declspec(noinline) int render_point(int x0,int x1,int y0,int y1,int x){
  y0&=0x7fff; /* mask off flag */
  y1&=0x7fff;
    
  {
    int dy=y1-y0;
    int adx=x1-x0;
    int ady=abs(dy);
    int err=ady*(x-x0);
    
    int off=err/adx;
    if(dy<0)return(y0-off);
    return(y0+off);
  }
}
void *floor1_inverse1(vorbis_block *vb,vorbis_look_floor *in){
  vorbis_look_floor1 *look=(vorbis_look_floor1 *)in;
  vorbis_info_floor1 *info=look->vi;
  codec_setup_info   *ci=vb->vd->vi->codec_setup;
  
  int i,j,k;
  codebook *books=ci->fullbooks;   

  /* unpack wrapped/predicted values from stream */
  if(oggpack_read(&vb->opb,1)==1){
    int *fit_value=_vorbis_block_alloc(vb,(look->posts)*sizeof(*fit_value));

    fit_value[0]=oggpack_read(&vb->opb,ilog(look->quant_q-1));
    fit_value[1]=oggpack_read(&vb->opb,ilog(look->quant_q-1));

    /* partition by partition */
    /* partition by partition */
    for(i=0,j=2;i<info->partitions;i++){
      int class=info->partitionclass[i];
      int cdim=info->class_dim[class];
      int csubbits=info->class_subs[class];
      int csub=1<<csubbits;
      int cval=0;

      /* decode the partition's first stage cascade value */
      if(csubbits){
	cval=vorbis_book_decode(books+info->class_book[class],&vb->opb);

	if(cval==-1)goto eop;
      }

      for(k=0;k<cdim;k++){
	int book=info->class_subbook[class][cval&(csub-1)];
	cval>>=csubbits;
	if(book>=0){
	  if((fit_value[j+k]=vorbis_book_decode(books+book,&vb->opb))==-1)
	    goto eop;
	}else{
	  fit_value[j+k]=0;
	}
      }
      j+=cdim;
    }

    /* unwrap positive values and reconsitute via linear interpolation */
    for(i=2;i<look->posts;i++){
      int predicted=render_point(info->postlist[look->loneighbor[i-2]],
				 info->postlist[look->hineighbor[i-2]],
				 fit_value[look->loneighbor[i-2]],
				 fit_value[look->hineighbor[i-2]],
				 info->postlist[i]);
      int hiroom=look->quant_q-predicted;
      int loroom=predicted;
      int room=(hiroom<loroom?hiroom:loroom)<<1;
      int val=fit_value[i];

      if(val){
	if(val>=room){
	  if(hiroom>loroom){
	    val = val-loroom;
	  }else{
	    val = -1-(val-hiroom);
	  }
	}else{
	  if(val&1){
	    val= -((val+1)>>1);
	  }else{
	    val>>=1;
	  }
	}

	fit_value[i]=val+predicted;
	fit_value[look->loneighbor[i-2]]&=0x7fff;
	fit_value[look->hineighbor[i-2]]&=0x7fff;

      }else{
	fit_value[i]=predicted|0x8000;
      }
	
    }

    return(fit_value);
  }
 eop:
  return(NULL);
}
