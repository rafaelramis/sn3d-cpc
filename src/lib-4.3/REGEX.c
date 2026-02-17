/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_regex2();


/*C*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#ifdef HPUX
#define MACHINE 1
#endif

#ifdef Solaris
#define MACHINE 2
#endif

#ifndef MACHINE
#define MACHINE 3
#endif

#if MACHINE==1

#include <regex.h>

D *_regex2(rex,lista) D *rex,*lista;
{
   regex_t re;
   int status;
   if(!DRun){
      DLibera(rex);return(lista);
   }
   {
      rex=Char(rex);
      if(!DRun){
         DError("regex");
         DLibera(rex);return(lista);
      }
      status=regcomp(&re,rex->p.c,REG_EXTENDED|REG_NOSUB);
      if(status!=NULL){
         DError("regex : syntax error");
         DLibera(rex);return(lista);
      }
      if(lista->t<D_TIPO_LISTA){
         DError("regex : arg2 is not a list");
         DLibera(rex);return(lista);
      }
      {
         D *res,*name;
         int i;
         res=DCreaInt(lista->n);
         for(i=0;i<lista->n;i++){
            name=Char(DLink(lista->p.l[i]));
            if(!DRun){
               DError("regex");
               DLibera(name);
               break;
            }
            res->p.i[i]=regexec(&re,name->p.c,(size_t)0,NULL,0)==0;
            DLibera(name);
         }
	 regfree(&re);
         DLibera(rex);DLibera(lista);
         return(res);
      }
   }
}

#elif MACHINE==2

#include <libgen.h>

D *_regex2(rex,lista) D *rex,*lista;
{
   char *re;
   int status;
   if(!DRun){
      DLibera(rex);return(lista);
   }
   {
      rex=Char(rex);
      if(!DRun){
         DError("regex");
         DLibera(rex);return(lista);
      }
      re=regcmp(rex->p.c,(char*)0);
      if(re==NULL){
         DError("regex : syntax error");
         DLibera(rex);return(lista);
      }
      if(lista->t<D_TIPO_LISTA){
         DError("regex : arg2 is not a list");
         free(re);
         DLibera(rex);return(lista);
      }
      {
         D *res,*name;
         int i;
         res=DCreaInt(lista->n);
         for(i=0;i<lista->n;i++){
            name=Char(DLink(lista->p.l[i]));
            if(!DRun){
               DError("regex");
               DLibera(name);
               break;
            }
            res->p.i[i]=regex(re,name->p.c)!=NULL;
            DLibera(name);
         }
	 free(re);
         DLibera(rex);DLibera(lista);
         return(res);
      }
   }
}

#else

char *re_comp();
int re_exec();

D *_regex2(rex,lista) D *rex,*lista;
{
   if(!DRun){
      DLibera(rex);return(lista);
   }
   {
      char *compiled_expresion;
      rex=Char(rex);
      if(!DRun){
         DError("regex");
         DLibera(rex);return(lista);
      }
      compiled_expresion=re_comp(rex->p.c);
      if(compiled_expresion!=NULL){
         DError("regex : syntax error");
         DLibera(rex);return(lista);
      }
      if(lista->t<D_TIPO_LISTA){
         DError("regex : arg2 is not a list");
         DLibera(rex);return(lista);
      }
      {
         D *res,*name;
         int i;
         res=DCreaInt(lista->n);
         for(i=0;i<lista->n;i++){
            name=Char(DLink(lista->p.l[i]));
            if(!DRun){
               DError("regex");
               DLibera(name);
               break;
            }
            res->p.i[i]=(re_exec(name->p.c)!=0);
            DLibera(name);
         }
         DLibera(rex);DLibera(lista);
         free(compiled_expresion);
         return(res);
      }
   }
}

#endif

/*C*/


