$$=input()
$$    a=input()
$$
$$    This routine reads a string (max. 255 chars) from stdin
$$       a    - character array

input();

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

$$=print()
$$    print(a)
$$
$$    This routine prints a string to stdout.
$$       a    - character array

print(a);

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

$$=display() 
$$    a=display(a)
$$    a=display(a,max)
$$
$$    This routine prints a r94-data to stdout. 'a' is returned.
$$    max    - maximum number of elements to be printed.
$$             (4*nmax elements if 'a' is a text array)

display(a){display(a,1000000);}
display(a,max);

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

$$=encode()
$$    s=encode(f,v)
$$
$$    This routine applies a C-format (for float types such as
$$    "%g" or "%10.4e") to each element of vector "v". The resulting 
$$    strings are joined together in string "s".
$$    "f" is either a string or a list of strings.

encode(a,b);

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

$$=decode()
$$    v=decode(s)
$$
$$    "s" is a string with several coded numbers separated by <sp>, <,> <:>,
$$    <tab>, or <nl> characters. The numbers are decoded 
$$    in a real (or double, if a field has more than 10 characters)
$$    vector "v". 

decode(a);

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

$$=p() 
$$    p(a)
$$
$$    Print a 
$$       string  -> print string and newline
$$       null    -> print "*"
$$       funtion -> print "-funtion-"
$$       vector  -> convert by "%g" and print
$$       list    -> print elements

p(a)
{
   if(?a==?""){
      print(a);print("\n");
   }
   else if(?a>=?[]){
      for(i=1;i<=#a;i=i+1){
         p(a#i);
      }
   }
   else if(?a==0){
      print("*\n");
   }
   else if(?a==?'p(1)'){
      print("-funcion-\n");
   }
   else{
      print(encode("%g ",a));print("\n");
   }
}

$$=directory() c=library
$$    l=directory(d)
$$
$$    Returs a list of filenames in the directory specified by string "d"

directory(a);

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

$$=stat()
$$    l=stat(fn)
$$
$$    This routine returns a description of a file with name "fn".
$$    Returs a list of three members coded as integers : mode,
$$    size, and modification time, or a null if file does not exists

stat(a);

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

$$=filesize()
$$    l=filesize(fn)
$$
$$    Returns the lenght of the file with name "fn"

filesize(a);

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

$$=filewrite()
$$    filewrite(fn,mode,a)
$$
$$    write to "fn" with string "a".
$$      mode=-1  -  open file for writing
$$      mode=-2  -  open file for append
$$      mode>=0  -  put data at this position

filewrite(fn,mode,a);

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

$$=graba()
$$    graba(fn,a)
$$
$$    write to "fn" with string "a".

graba(fn,a){filewrite(fn,-1,a);}

$$=carga()
$$    d=carga(fn)
$$
$$    Reads contents of file with name "fn" as a string of bytes.

carga(a);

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

$$=fileread()
$$    s=fileread(fn,b,n)
$$
$$    Reads string "s" from file with name "fn", begining from position "b"
$$    (first character b=0), and number of bytes "n". The file is opened and
$$    closed by this routine.

fileread(a,b,c);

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

$$=sgraba()
$$    sgraba(fn,d)
$$
$$    Writes data "d" to file with name "fn". The file will be overwritten.
$$    "d" is a vector, or list including vectors. No support is given to
$$    r94-function type (It is written as null)

sgraba(a,b);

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

$$=scarga()
$$    d=scarga(fn)
$$
$$    Reads data "d" from file with name "fn". Previously written by a call 
$$    to "sgraba()".

scarga(a);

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
