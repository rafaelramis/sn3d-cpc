/*PMQQG*/
#include "D.h"
/*C*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <memory.h>

D *_parser1();
D *_genera_C1();
D *LeeFuente();
int convierte();
int GrabaCodigo();
int muestra();

D *_r940()
{
   D **args;
   FILE *fp;int l;
   char name[256],namet[256];  
   args=DGlobal("Arguments");
   strcpy(name,args[0]->p.l[1]->p.c);
   l=strlen(name);
   if(l<3){
      printf("error : incorrect filename : %s\n",name);
      exit(-1);
   }
   if(name[l-2]!='.'||name[l-1]!='r'){
      printf("error : incorrect filename : %s\n",name);
      exit(-1);
   }
   name[l-1]='c';
   strcpy(namet,name);
   namet[l-1]='t';
#ifdef MSDOS
   fp=fopen(name,"rb");
#else
   fp=fopen(name,"r");
#endif
   if(fp!=NULL){
      char magic[256]; int flag;
      flag=fread(magic,1,9,fp);
      if(flag!=9){
         printf("error : file already exists : %s\n",name);
         exit(-1);
      }
      fclose(fp);
      if(memcmp(magic,"/*PMQQG*/",9)!=0){
         printf("error : file already exists : %s\n",name);
         exit(-1);
      }
   }
   convierte(args[0]->p.l[1]->p.c,name,namet);
   exit(0);
}

int convierte(source,target,table)
char *source,*target,*table;
{
   D *r;
   r=LeeFuente(source);
   r=_parser1(r);
   if(!DRun){
      printf("Error : translating file : %s\n",source);
      exit(-1);
   }
   r=_genera_C1(r);
   if(!DRun){
      printf("Error : translating file : %s\n",source);
      exit(-1);
   }
   GrabaCodigo(target,r->p.l[1]);
   GrabaCodigo(table,r->p.l[0]);
   DLibera(r);
   return(1);
}

int GrabaCodigo(target,r)
char *target;
D *r;
{
   FILE *fd;
#ifdef MSDOS
   fd=fopen(target,"wb");
#else
   fd=fopen(target,"w");
#endif
   muestra(fd,r);
   fclose(fd);
   return(1);
}

int muestra(fd,a)
FILE *fd;
D *a;
{
   int i;
   switch(a->t){
   case D_TIPO_NULO :
      break;
   case D_TIPO_CHAR :
      fprintf(fd,"%s",a->p.c);
      break;
   case D_TIPO_LISTA :
      for(i=0;i<a->n;i++) muestra(fd,a->p.l[i]);
      break;
   default :
      printf("muestra : tipo invalido \n");
      exit(-1);
   }
   return(1);
}

D *LeeFuente(name)
char *name;
{
   FILE *fp;
   D *res;
   int ncar,dummy;
#ifdef MSDOS
   fp=fopen(name,"rb");
#else
   fp=fopen(name,"r");
#endif
   if(fp==NULL){
      printf("error : cannot open file : %s\n",name);
      exit(-1);
   }
   fseek(fp,0,2);
   ncar=ftell(fp);
   fseek(fp,0,0);
   res=DCreaChar(ncar);     
   dummy=fread(res->p.c,1,ncar,fp);
   if(dummy!=ncar){
      printf("error 250716 in LeeFuente");
      exit(0);
   }
   fclose(fp);
   return(res);
}
/*C*/
