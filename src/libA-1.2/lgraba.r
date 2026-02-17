$$=lgraba()
$$    lgraba(fn,d)
$$
$$    Writes data "d" to file with name "fn". The file will be overwritten.
$$    "d" is a vector, or list including vectors. No support is given to
$$    r94-function-type (It is written as null). Differently with sgraba(),
$$    multiply referenced data (data->l > 1) are writen only once.

lgraba(a,b);

/*C*/

static int nitems;
static int *buffer_l;
static D  **buffer_e;
static int  ibuffer;
static int  nbuffer;

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static void SGrabaItem(fp,d) FILE *fp; D *d;
{
   long tipo,numero,link;
   tipo=d->t; numero=d->n; link=d->l;
/* For null elements, d->l field is meaningless */
   if(tipo==0)link=1;    
/* This element has been already stored */
   if(link<=0){
/* Negative value means that has been already written */
      tipo=-2;
      link=-link;
      fwrite(&tipo,sizeof(long),1,fp);
      fwrite(&link,sizeof(long),1,fp);
      return;
   }
/* It can be referenced later */
   if(link>1){
/* if necessary reallocate buffers */
      if(ibuffer==nbuffer){
         nbuffer*=2;
         buffer_l=(int*)DRealloc((char*)buffer_l,nbuffer*sizeof(int));
         buffer_e=(D**) DRealloc((char*)buffer_e,nbuffer*sizeof(D*));
      }
/* put in buffer */
      buffer_e[ibuffer]=d;
      buffer_l[ibuffer]=link;
      ibuffer++;
/* change link field */
      d->l=-nitems;
   }
/* Increment counter of written elements */
   nitems++;
/* Write the element */
   if(d->t==D_TIPO_CHAR){
      fwrite(&tipo,sizeof(long),1,fp);
      fwrite(&numero,sizeof(long),1,fp);
      fwrite(d->p.c,1,d->n,fp);
   }
   else if(d->t==D_TIPO_INT){
      if(d->aux.c!=0){
         tipo=-1;
         numero=strlen(d->aux.c)+1;
         fwrite(&tipo,sizeof(long),1,fp);
         fwrite(&numero,sizeof(long),1,fp);
         fwrite(d->aux.c,1,numero,fp);
      }
      else{
         fwrite(&tipo,sizeof(long),1,fp);
         fwrite(&numero,sizeof(long),1,fp);
         fwrite((char*)(d->p.i),sizeof(int),d->n,fp);
      }
   }
   else if(d->t==D_TIPO_REAL){
      fwrite(&tipo,sizeof(long),1,fp);
      fwrite(&numero,sizeof(long),1,fp);
      fwrite((char*)(d->p.r),sizeof(real),d->n,fp);
   }
   else if(d->t==D_TIPO_DOUBLE){
      fwrite(&tipo,sizeof(long),1,fp);
      fwrite(&numero,sizeof(long),1,fp);
      fwrite((char*)(d->p.d),sizeof(double),d->n,fp);
   }
   else if(d->t>=D_TIPO_LISTA){
      int i;
      fwrite(&tipo,sizeof(long),1,fp);
      fwrite(&numero,sizeof(long),1,fp);
      for(i=0;i<d->n;i++){
         SGrabaItem(fp,d->p.l[i]);
      }
   }
   else{
      fwrite(&tipo,sizeof(long),1,fp);
      fwrite(&numero,sizeof(long),1,fp);
   }
}

D *_lgraba2(a,b) D *a,*b;
{
   if(!DRun){DLibera(a);return(b);}
   if(a->t!=D_TIPO_CHAR){
      DError("lgraba : arg1 is not character");
      DLibera(a);return(b);
   }
   {
      FILE *fp;
      fp=fopen(a->p.c,"w");
      if(fp==NULL){
         char buffer[1024];
         sprintf(buffer,"lgraba : can't open file \"%s\"",a->p.c);
         DError(buffer);
         DLibera(a);return(b);
      }
/* Magic number */
      fwrite("r94B",1,4,fp);
/* Create buffer */
      nbuffer=1;
      buffer_l=(int*)DMalloc(nbuffer*sizeof(int));
      buffer_e=(D**)DMalloc(nbuffer*sizeof(D*));
      ibuffer=0;
/* Number of stored items */
      nitems=0;
/* Store data */
      SGrabaItem(fp,b);
      fclose(fp);
/* Restore link fields */
      {
         int i;
         for(i=0;i<ibuffer;i++){
            buffer_e[i]->l=buffer_l[i];
         }
      }
/* Free memory */
      DFree((char*)buffer_l);
      DFree((char*)buffer_e);
      DLibera(a);return(b);
   }
}

/*C*/

$$=lcarga()
$$    d=lcarga(fn)
$$
$$    Reads data "d" from file with name "fn". Previously written by a call
$$    to "sgraba()" or "lgraba()".

lcarga(a);

/*C*/

static D *SCargaItem(fp) FILE *fp;
{
   D *res;
   long tipo,numero,position,dummy;
   dummy=fread(&tipo,sizeof(long),1,fp);
   dummy=fread(&numero,sizeof(long),1,fp);
   if(tipo==-2){
      res=DLink(buffer_e[numero]);
      return(res);
   }
/* if necessary reallocate buffers */
   if(ibuffer==nbuffer){
      nbuffer*=2;
      buffer_e=(D**) DRealloc((char*)buffer_e,nbuffer*sizeof(D*));
   }
   position=ibuffer;
   ibuffer++;
   if(tipo>=D_TIPO_LISTA){
      int i;
      res=DCreaLista();
      res->t=tipo;
      for(i=0;i<numero;i++){
         DInserta(res,SCargaItem(fp));
      }
   }
   else if(tipo==D_TIPO_CHAR){
      res=DCreaChar(numero);
      dummy=fread(res->p.c,1,numero,fp);
   }
   else if(tipo==D_TIPO_INT){
      res=DCreaInt(numero);
      dummy=fread((char*)(res->p.i),sizeof(int),numero,fp);
   }
   else if(tipo==D_TIPO_REAL){
      res=DCreaReal(numero);
      dummy=fread((char*)(res->p.r),sizeof(real),numero,fp);
   }
   else if(tipo==D_TIPO_DOUBLE){
      res=DCreaDouble(numero);
      dummy=fread((char*)(res->p.d),sizeof(double),numero,fp);
   }
   else if(tipo==-1){
      char a[128];
      dummy=fread(a,1,numero,fp);
      res=DLink(*DGlobal(a));
   }
   else{
      res=DCreaNulo();
   }
   if(dummy==-1){printf("error 250716D in SCargaItem\n");exit(0);}
   buffer_e[position]=res;
   return(res);
}

D *_lcarga1(a) D *a;
{
   if(!DRun){return(a);}
   if(a->t!=D_TIPO_CHAR){
      DError("lcarga : arg is not character");
      return(a);
   }
   {
      FILE *fp;
      char magic[5];
      D *res;
/* Open file */
      fp=fopen(a->p.c,"r");
      if(fp==NULL){
         char buffer[1024];
         sprintf(buffer,"lcarga : can't open file \"%s\"",a->p.c);
         DError(buffer);
         return(a);
      }
      int dummy=fread(magic,1,4,fp);magic[4]=0;
      if(dummy==-1){printf("error 250716E in SCargaItem\n");exit(0);}
      if(strcmp(magic,"r94A")!=0&&strcmp(magic,"r94B")){
         DError("lcarga : bad file format");
         return(a);
      }
/* Create buffer */
      nbuffer=1;
      buffer_e=(D**)DMalloc(nbuffer*sizeof(D*));
      ibuffer=0;
/* Read data */
      res=SCargaItem(fp);
/* Free memory */
      DFree((char*)buffer_e);
/* Close file */
      fclose(fp);
      DLibera(a);return(res);
   }
}

/*C*/
