/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_input0();
D*_print1();
D*_display2();
D*_display1();
D*_encode2();
D*_decode1();
D*_p1();
D*_directory1();
D*_stat1();
D*_filesize1();
D*_filewrite3();
D*_graba2();
D*_carga1();
D*_fileread3();
D*_sgraba2();
D*_scarga1();


/*C*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <stdint.h>

D* _input0()
{
   if(!DRun)return(DCreaNulo());
   {
      D *res;char alfa[256];
      if(fgets(alfa,256,stdin)==NULL){
         DError("input : EOF");
         return(DCreaNulo());
      }
      res=DCreaChar(strlen(alfa));
      strcpy(res->p.c,alfa);
      return(res);
   }
}

/*C*/


/*C*/

D *_print1(a) D *a;
{
   if(!DRun)return(a);
   if(a->t!=D_TIPO_CHAR){
      DError("print: arg is not character");
      return(a);
   }
   printf("%s",a->p.c);
   return(a);
}

/*C*/


#define FREE_LOCALS {F(a0);}
D*_display1(a0)D*a0;{
static D *nulo;static D*c[1];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1000000);
static_count+=2;
ivez=0;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(_display2(DLink(a0),C(0)));
if(!DRun)DError("display");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/

static D *display(a,max) D*a;int max;
{
   int i,j;
   static int number=0;
   if(a->t==D_TIPO_NULO){
      for(i=0;i<number;i++)putchar(' ');
      printf("nulo: *\n");
   }
   else if(a->t==D_TIPO_CHAR){
      for(i=0;i<number;i++)putchar(' ');
      printf("char[%d]: ",a->n);
      for(i=0;i<a->n;i++){
         int cc;
         if(i==4*max){
            printf(" ...");
            break;
         }
         cc=a->p.c[i];
         if(cc<32||cc>127)printf("[%d]",cc);
         else putchar(cc);
      }
      putchar('\n');
   }
   if(a->t==D_TIPO_INT){
      for(i=0;i<number;i++)putchar(' ');
      printf("int[%d]:",a->n);
      for(i=0;i<a->n;i++){
         if(i==max){
            printf(" ...");
            break;
         }
         printf(" %d",a->p.i[i]);
      }
      putchar('\n');
   }
   if(a->t==D_TIPO_REAL){
      for(i=0;i<number;i++)putchar(' ');
      printf("real[%d]:",a->n);
      for(i=0;i<a->n;i++){
         if(i==max){
            printf(" ...");
            break;
         }
         printf(" %g",a->p.r[i]);
      }
      putchar('\n');
   }
  if(a->t==D_TIPO_DOUBLE){
      for(i=0;i<number;i++)putchar(' ');
      printf("double[%d]:",a->n);
      for(i=0;i<a->n;i++){
         if(i==max){
            printf(" ...");
            break;
         }
         printf(" %.12g",a->p.d[i]);
      }
      putchar('\n');
   }
   if(a->t==D_TIPO_FUNCION){
      for(i=0;i<number;i++)putchar(' ');
      printf("funcion: narg=%d addr=%p\n",a->n,(void *)(uintptr_t)&a->p.f);
   }
   if(a->t==D_TIPO_LISTA){
      for(i=0;i<number;i++)putchar(' ');
      printf("lista[%d]:\n",a->n);
      number=number+3;
      for(i=0;i<a->n;i++){
         if(i==max){
            printf(" ... \n");
            break;
         }
         display(a->p.l[i],max);
      }
      number=number-3;
   }
   if(a->t>D_TIPO_LISTA){
      for(i=0;i<number;i++)putchar(' ');
      printf("object:\n");
      number=number+3;
      for(i=0;i<a->p.l[0]->n;i++){
         for(j=0;j<number;j++)putchar(' ');
         printf("member %s:\n",a->p.l[0]->p.l[i]->aux.c);
         if(i+1<a->n){
            if(i==max){
               printf(" ... \n");
               break;
            }
            number=number+3;
            display(a->p.l[i+1],max);
            number=number-3;
         }
      }
      number=number-3;
   }
   return(a);
}

D *_display2(a,max) D *a,*max;
{
   if(!DRun){DLibera(max);return(a);}
   max=__int1(max);
   if(!DRun||max->n!=1){
      DError("display : bad argument");
      DLibera(max);return(a);
   }
   display(a,max->p.i[0]);
   DLibera(max);return(a);
}

/*C*/


/*C*/

D *_encode2(fmt,a) D *fmt,*a;
{
   if(!DRun){DLibera(fmt);return(a);}
   if(fmt->t==D_TIPO_CHAR){
      fmt=DCreaLista1(fmt);
   }
   else if(fmt->t>=D_TIPO_LISTA){
      int i;
      for(i=0;i<fmt->n;i++){
         if(fmt->p.l[i]->t!=D_TIPO_CHAR){
            DError("encode : bad format");
            DLibera(fmt);return(a);
         }
      }
   }
   else{
      DError("encode : bad format");
      DLibera(fmt);return(a);
   }
   if(a->t<D_TIPO_CHAR||a->t>D_TIPO_DOUBLE){
      DError("encode : bad argument");
      DLibera(fmt);return(a);
   }
   {
      D *res;
      char text[1024];
      int i,n=0,j=0,m=0;
      res=DCreaChar(0);
      for(i=0;i<a->n;i++){
         char *format;
         format=fmt->p.l[j]->p.c;
         j++;
         if(j==fmt->n)j=0;
         if(a->t==D_TIPO_CHAR)sprintf(text,format,(float)(a->p.c[i]));
         if(a->t==D_TIPO_INT)sprintf(text,format,(double)(a->p.i[i]));
         if(a->t==D_TIPO_REAL)sprintf(text,format,a->p.r[i]);
         if(a->t==D_TIPO_DOUBLE)sprintf(text,format,a->p.d[i]);
         n+=strlen(text);
         DAmplia(res,n);
         strcpy(res->p.c+m,text);
         m=n;
      }
      DLibera(fmt);DLibera(a);return(res);
   }
}

/*C*/


/*C*/

static int separador(a) char a;
{
   if(a==0)return(0);
   else if(a==' ')return(2);
   else if(a==':')return(2);
   else if(a==',')return(2);
   else if(a=='\n')return(2);
   else if(a=='\t')return(2);
   else if(a==13)return(2);
   else if(a==26)return(2);
   return(1);
}

D* _decode1(s) D* s;
{
   if(!DRun)return(s);
   if(s->t!=D_TIPO_CHAR){
      DError("decode: arg is not character");
      return(s);
   }
   {
      D *rv; char *a;int n=0,imax=0;
      static char form[]="%lf";
      a=s->p.c;
      rv=DCreaDouble(0);
      while(1){
         double valor; int ibuffer; char buffer[1024];
         while(separador(a[0])==2)a++;
         if(a[0]==0)break;
         ibuffer=0;
         while(separador(a[0])==1){buffer[ibuffer++]=a[0];a++;}
         buffer[ibuffer]=0;
         if(ibuffer>imax)imax=ibuffer;
         if(sscanf(buffer,form,&valor)!=1)valor=0;
         n++;
         DAmplia(rv,n);
         rv->p.d[n-1]=valor;
      }
      DLibera(s);
      if(imax<=10)rv=__real1(rv);
      return(rv);
   }
}

/*C*/


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);F(a0);}
D*_p1(a0)D*a0;{
static D *nulo;D*v[1];static D*c[8];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("");
c[1]=DText("\n");
c[2]=DInt(1);
c[3]=DInt(0);
c[4]=DText("*\n");
c[5]=DCreaFuncion(_p1,1);
c[6]=DText("-funcion-\n");
c[7]=DText("%g ");
static_count+=15;
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun&&DTest(Eq(GetType(DLink(a0)),GetType(C(0)))))
{
F(_print1(DLink(a0)));
F(_print1(C(1)));
}
else
if(DRun&&DTest(Ge(GetType(DLink(a0)),GetType(DCreaLista()))))
{
for(
F(DAsigna(v+0,C(2)));
DRun&&DTest(Ge(GetSize(DLink(a0)),V(0)));
F(DAsigna(v+0,Add(V(0),C(2)))))
{
F(_p1(SacaElemento(DLink(a0),V(0))));
}
}
else
if(DRun&&DTest(Eq(GetType(DLink(a0)),C(3))))
{
F(_print1(C(4)));
}
else
if(DRun&&DTest(Eq(GetType(DLink(a0)),GetType(C(5)))))
{
F(_print1(C(6)));
}
else
{
F(_print1(_encode2(C(7),DLink(a0))));
F(_print1(C(1)));
}
if(!DRun)DError("p");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/


D *_directory1(name) D *name;
{
   DIR *directorio;
   if(!DRun){
      return(name);
   }
   name=Char(name);
   if(!DRun){
      DError("directory : bad argument");
      return(name);
   }
   directorio=opendir(name->p.c);
   if(directorio==NULL){
      DError("directory : Can't be read");
      return(name);
   }
   {
      D *res;
      res=DCreaLista();
      while(1){
         struct dirent *entrada;
         entrada=readdir(directorio);
         if(entrada==NULL)break;
         DInserta(res,DText(entrada->d_name));
      }
      closedir(directorio);
      DLibera(name);
      return(res);
   }
}

/*C*/


/*C*/
 
D *_stat1(a) D *a;
{
   if(!DRun){return(a);}
   if(a->t!=D_TIPO_CHAR){
      DError("stat : bad argument");
      return(a);
   }
   {
      int rv;
      D *res;
      struct stat buf;
      rv=stat(a->p.c,&buf);
      if(rv==0){
         res=DCreaLista();
         DInserta(res,DInt((int)(buf.st_mode)));
         DInserta(res,DInt((int)(buf.st_size)));
         DInserta(res,DInt((int)(buf.st_mtime)));
      }
      else {
         res=DCreaNulo();
      }
      DLibera(a);return(res);
   }
}

/*C*/


/*C*/

D *_filesize1(name) D *name;
{
   if(!DRun){
      return(name);
   }
   name=Char(name);
   if(!DRun){
      DError("filesize : bad argument");
      return(name);
   }
   {
      FILE *fd;
      int n;
      fd=fopen(name->p.c,"r");
      if(fd==NULL){
         DLibera(name);
         return(DInt(0));
      }
      fseek(fd,0,2);
      n=ftell(fd);
      fclose(fd);
      DLibera(name);
      return(DInt(n));
   }
}

/*C*/


/*C*/

D *_filewrite3(name,mode,a) D *name,*mode,*a;
{
   if(!DRun){
      DLibera(name); DLibera(mode); return(a);
   }
   name=__char1(name);
   mode=__int1(mode);
   a=__char1(a);
   if(!DRun||mode->n!=1){
      DError("filewrite : bad argument");
      DLibera(name); DLibera(mode); return(a);
   }
   {
      FILE *fp;
      int pos;
      pos=mode->p.i[0];
      if(pos==-1)
         fp=fopen(name->p.c,"w");
      else if(pos==-2)
         fp=fopen(name->p.c,"a");
      else
         fp=fopen(name->p.c,"r+");
      if(fp==NULL){
         char buffer[1024];
         sprintf(buffer,"filewrite : can't open file \"%s\"",name->p.c);
         DError(buffer);
         DLibera(name); DLibera(mode); return(a);
      }
      if(pos<0){
         fwrite(a->p.c,1,a->n,fp);
      }
      else{
         int i;
         i=fseek(fp,pos,0);
         if(i!=0){
            DError("filewrite : can't seek");
            DLibera(name); DLibera(mode); return(a);
         }
         fwrite(a->p.c,1,a->n,fp);
      }
      fclose(fp);
      DLibera(name); DLibera(mode); return(a);
   }
}

/*C*/


#define FREE_LOCALS {F(a0);F(a1);}
D*_graba2(a0,a1)D*a0,*a1;{
static D *nulo;static D*c[1];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
static_count+=2;
ivez=0;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(_filewrite3(DLink(a0),Minus(C(0)),DLink(a1)));
if(!DRun)DError("graba");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/

D *_carga1(name) D *name;
{
   if(!DRun)return(name);
   name=Char(name);
   if(!DRun){
      DError("carga: bad argument");
      return(name);
   }
   {
      FILE *fp;
      D *res;
      int ncar;
      fp=fopen(name->p.c,"r");
      if(fp==NULL){
         char buffer[1024];
         sprintf(buffer,"carga : can't open file \"%s\"",name->p.c);
         DError(buffer);
         return(name);
      }
      fseek(fp,0,2);
      ncar=ftell(fp);
      fseek(fp,0,0);
      res=DCreaChar(ncar);     
      int dummy=fread(res->p.c,1,ncar,fp);
      if(dummy==-1){printf("error 250716A\n");exit(0);}
      fclose(fp);
      DLibera(name);
      return(res);
   }
}

/*C*/


/*C*/

D *_fileread3(name,begin,number) D *name,*begin,*number;
{
   if(!DRun){
      DLibera(name);DLibera(begin);return(number);
   }
   name=Char(name);
   begin=Int(begin);
   number=Int(number);
   if(!DRun||begin->n!=1||number->n!=1){
      DError("fileread : bad argument");
      DLibera(name);DLibera(begin);return(number);
   }
   {
      D *res;
      FILE *fd;
      fd=fopen(name->p.c,"r");
      if(!fd){
         char buffer[1024];
         sprintf(buffer,"fileread : can't open file \"%s\"",name->p.c);
         DError(buffer);
         DLibera(name);DLibera(begin);return(number);
      }
      res=DCreaChar(number->p.i[0]);
      fseek(fd,begin->p.i[0],0);
      int dummy=fread(res->p.c,1,number->p.i[0],fd);
      if(dummy==-1){printf("error 250716A\n");exit(0);}
      fclose(fd);
      DLibera(name);DLibera(begin);DLibera(number);
      return(res);
   }
}

/*C*/


/*C*/

static void SGrabaItem(fp,d) FILE *fp; D *d;
{
   long tipo,numero;
   tipo=d->t; numero=d->n;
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

D *_sgraba2(a,b) D *a,*b;
{
   if(!DRun){DLibera(a);return(b);}
   if(a->t!=D_TIPO_CHAR){
      DError("sgraba : arg1 is not character");
      DLibera(a);return(b);
   }
   {
      FILE *fp;
      fp=fopen(a->p.c,"w");
      if(fp==NULL){
         char buffer[1024];
         sprintf(buffer,"fileread : can't open file \"%s\"",a->p.c);
         DError(buffer);
         DLibera(a);return(b);
      }
      fwrite("r94A",1,4,fp);
      SGrabaItem(fp,b);
      fclose(fp);
      DLibera(a);return(b);
   }
}

/*C*/


/*C*/

static D *SCargaItem(fp) FILE *fp;
{
   D *res;
   long tipo,numero,dummy;
   dummy=fread(&tipo,sizeof(long),1,fp);
   dummy=fread(&numero,sizeof(long),1,fp);
   if(tipo>=D_TIPO_LISTA){
      int i;
      res=DCreaLista();
      res->t=tipo;
      for(i=0;i<numero;i++){
         DInserta(res,SCargaItem(fp));
      }
      return(res);
   }
   else if(tipo==D_TIPO_CHAR){
      res=DCreaChar(numero);
      dummy=fread(res->p.c,1,numero,fp);
      return(res);
   }
   else if(tipo==D_TIPO_INT){
      res=DCreaInt(numero);
      dummy=fread((char*)(res->p.i),sizeof(int),numero,fp);
      return(res);
   }
   else if(tipo==D_TIPO_REAL){
      res=DCreaReal(numero);
      dummy=fread((char*)(res->p.r),sizeof(real),numero,fp);
      return(res);
   }
   else if(tipo==D_TIPO_DOUBLE){
      res=DCreaDouble(numero);
      dummy=fread((char*)(res->p.d),sizeof(double),numero,fp);
      return(res);
   }
   else if(tipo==-1){
      char a[128];
      dummy=fread(a,1,numero,fp);
      return(DLink(*DGlobal(a)));
   }
   if(dummy==-1){printf("error 250716A\n");exit(0);}
   return(DCreaNulo());
}

D *_scarga1(a) D *a;
{
   if(!DRun){return(a);}
   if(a->t!=D_TIPO_CHAR){
      DError("sgarga : arg is not character");
      return(a);
   }
   {
      FILE *fp;
      char magic[5];
      D *res;
      fp=fopen(a->p.c,"r");
      if(fp==NULL){
         char buffer[1024];
         sprintf(buffer,"scarga : can't open file \"%s\"",a->p.c);
         DError(buffer);
         return(a);
      }
      int dummy=fread(magic,1,4,fp);magic[4]=0;
      if(strcmp(magic,"r94A")!=0){
         DError("scarga : bad file format");
         return(a);
      }
      res=SCargaItem(fp);
      fclose(fp);
      if(dummy==-1){printf("error 250716A\n");exit(0);}
      DLibera(a);return(res);
   }
}

/*C*/


