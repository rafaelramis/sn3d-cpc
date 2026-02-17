/*PMQQG*/
#include "D.h"
/*C*/
#include <stdio.h>
#include <string.h>
#include <ctype.h>

D *GeneraPrologo();
D *GeneraFuncion();
D *GeneraHead();
D *GeneraLiberador();
D *GeneraCabezera();
D *GeneraFirst();
D *GeneraStart();
D *GeneraTail();
D *GeneraBlock();
D *GeneraSentencia();
D *GeneraExpresion();
D *GeneraIgualdad();
D *GeneraReferencia();
D *GeneraOperacion();
D *GeneraLlamada();
D *GeneraLista();
D *GeneraExtrae();
D *GeneraSaca();
D *GeneraSacaMember();
D *GeneraGetType();
D *GeneraGetSize();
D *GeneraItem();
D *GeneraDefinition();
D *GeneraTabla();

D *FormateaChar();
D *FormateaInt();
D *LeeFuente();

void TextosFrecuentes();
int LocalizaInserta();
int LocalizaNombre();

D *C_flist;
D *C_slist;
D *C_clist;
D *C_alist;
D *C_vlist;
D *C_glist;
D *C_dlist;
D *C_elist;

D *_genera_C1(r)
D *r;
{
   D *a,*b,*todo,*tabla;
   int i;
   if(!DRun)return(r);
   TextosFrecuentes();
   C_flist=DCreaLista();
   C_slist=DCreaLista();
   C_dlist=DCreaLista();
   C_elist=DCreaLista();
   b=DCreaLista();
   for(i=0;i<r->n;i++){
      DInserta(b,GeneraFuncion(r->p.l[i]));
   }
   a=GeneraPrologo();
   tabla=GeneraTabla();
   todo=DCreaLista2(tabla,DCreaLista2(a,b));
   DLibera(C_flist);
   DLibera(C_slist);
   DLibera(C_dlist);
   DLibera(C_elist);
   DLibera(r);
   return(todo);
}

D *T_NL;
D *T_LB;
D *T_RB;
D *T_COMA;
D *T_LP;
D *T_RP;
D *T_PC;
D *T_RPPCNL;
D *T_COMILLAS;

void TextosFrecuentes()
{
   static int ivez=1;
   if(ivez){
      T_NL=DText("\n");
      T_LB=DText("{");
      T_RB=DText("}");
      T_COMA=DText(",");
      T_LP=DText("(");
      T_RP=DText(")");
      T_PC=DText(";");
      T_RPPCNL=DText(");\n");
      T_COMILLAS=DText("\"");
      static_count+=18;
   ivez=0;}
}

D *GeneraPrologo()
{
   int i;
   D *r;
   r=DCreaLista();
   DInserta(r,DText("/*PMQQG*/\n"));
   DInserta(r,DText("#include \"D.h\"\n"));
   DInserta(r,DText("#define C(a) DLink(c[a])\n"));
   DInserta(r,DText("#define F(a) DLibera(a)\n"));
   DInserta(r,DText("#define V(a) DLink(v[a])\n"));
   DInserta(r,DText("#define G(a) DLink(*g[a])\n"));
   for(i=0;i<C_flist->n;i++){
      if(LocalizaNombre(C_slist,C_flist->p.l[i])>=0){
         DInserta(r,DText("static "));
      }
      DInserta(r,DText("D*"));
      DInserta(r,DLink(C_flist->p.l[i]));
      DInserta(r,DText("();\n"));
   }
   DInserta(r,DLink(T_NL));
   DInserta(r,DLink(T_NL));
   return(r);
}

D *GeneraFuncion(f)
D *f;
{
   D *r,*exec,*head,*tail;
   if(f->t==D_TIPO_CHAR){
      r=DCreaLista();
      DInserta(r,DLink(f));
      DInserta(r,DLink(T_NL));
      DInserta(r,DLink(T_NL));
      return(r);
   }
   if(f->t==303||f->t==304){
      return(GeneraDefinition(f));
   }
   C_alist=DLink(f->p.l[0]->p.l[1]);
   C_clist=DCreaLista();
   C_vlist=DCreaLista();
   C_glist=DCreaLista();
   exec=GeneraBlock(f->p.l[1]);
   head=GeneraHead(f);
   tail=GeneraTail(f->p.l[0]->p.l[0]);
   r=DCreaLista3(head,exec,tail);
   DLibera(C_alist);
   DLibera(C_clist);
   DLibera(C_vlist);
   DLibera(C_glist);
   return(r);
}

D *GeneraDefinition(e)
D *e;
{
   D *name;
   char a[256];
   int tipo;
   tipo=e->t;
   e=e->p.l[0];
   sprintf(a,"_%s%d",e->p.l[0]->p.c,e->p.l[1]->n);
   name=DText(a);
   LocalizaInserta(C_flist,DLink(name));
   if(tipo==303)LocalizaInserta(C_slist,DLink(name));
   LocalizaInserta(C_dlist,DLink(name));
   DLibera(name);
   return(DText(""));
}

D *GeneraHead(h)
D *h;
{
   D *r;
   r=DCreaLista();
   DInserta(r,GeneraLiberador());
   DInserta(r,GeneraCabezera(h));
   DInserta(r,GeneraFirst());
   DInserta(r,GeneraStart());
   return(r);
}

D *GeneraLiberador()
{
   D *r;
   int i;
   r=DCreaLista();
   DInserta(r,DText("#define FREE_LOCALS {"));
   if(C_vlist->n>0){
      DInserta(r,FormateaInt("int i;for(i=0;i<%d;i++)F(v[i]);",C_vlist->n));
   }
   for(i=0;i<C_alist->n;i++){
      DInserta(r,FormateaInt("F(a%d);",i));
   }
   DInserta(r,DLink(T_RB));
   DInserta(r,DLink(T_NL));
   return(r);
}

D *GeneraCabezera(e)
D *e; 
{
   D *r,*name;
   int i,tipo;
   tipo=e->t;
   e=e->p.l[0];
   r=DCreaLista();
   if(tipo==302)DInserta(r,DText("static "));
   DInserta(r,DText("D*"));
   {
      char a[256];
      sprintf(a,"_%s%d",e->p.l[0]->p.c,e->p.l[1]->n);
      name=DText(a);
      if(tipo==302)LocalizaInserta(C_slist,DLink(name));
      LocalizaInserta(C_flist,DLink(name));
      if(tipo==301)LocalizaInserta(C_elist,DLink(name));
      LocalizaInserta(C_dlist,DLink(name));
   }
   DInserta(r,name);
   DInserta(r,DLink(T_LP));
   if(C_alist->n>0){
      DInserta(r,DText("a0"));
      for(i=1;i<C_alist->n;i++){
         DInserta(r,FormateaInt(",a%d",i));
      }
   }
   DInserta(r,DLink(T_RP));
   if(C_alist->n>0){
      DInserta(r,DText("D*a0"));
      for(i=1;i<C_alist->n;i++){
         DInserta(r,FormateaInt(",*a%d",i));
      }
      DInserta(r,DLink(T_PC));
   }
   DInserta(r,DLink(T_LB));
   DInserta(r,DLink(T_NL));
   DInserta(r,DText("static D *nulo;"));
   if(C_vlist->n>0){
      DInserta(r,FormateaInt("D*v[%d];",C_vlist->n));
   }
   if(C_clist->n>0){
      DInserta(r,FormateaInt("static D*c[%d];",C_clist->n));
   }
   if(C_glist->n>0){
      DInserta(r,FormateaInt("static D**g[%d];",C_glist->n));
   }
   DInserta(r,DLink(T_NL));
   return(r);
}

D *GeneraFirst()
{
   D *r;
   int i,mc=0;
   r=DCreaLista();
   DInserta(r,DText("static int ivez=1;if(ivez){\n"));
   DInserta(r,DText("nulo=DCreaNulo();\n"));
   for(i=0;i<C_clist->n;i++){
      D *c;
      c=C_clist->p.l[i];
      switch(c->p.c[0]){
      case '"' :
         DInserta(r,FormateaInt("c[%d]=DText(",i));
         DInserta(r,DLink(c));
         mc+=2;
         break;
      case ' ' :
         DInserta(r,FormateaInt("c[%d]=DReal(",i));
         DInserta(r,DLink(c));
         mc+=2;
         break;
      case '_' :
         DInserta(r,FormateaInt("c[%d]=DCreaFuncion(",i));
         DInserta(r,DLink(c));
         {
            int na;
            na=c->p.c[c->n-1]-'0';
            DInserta(r,FormateaInt(",%d",na));
         }
         LocalizaInserta(C_flist,DLink(c));
         mc+=1;
         break;
      default:
         DInserta(r,FormateaInt("c[%d]=DInt(",i));
         DInserta(r,DLink(c));
         mc+=2;
         break;
      }
      DInserta(r,DLink(T_RPPCNL));
   }
   DInserta(r,FormateaInt("static_count+=%d;\n",mc));
   for(i=0;i<C_glist->n;i++){
      D *c;
      c=C_glist->p.l[i];
      DInserta(r,FormateaInt("g[%d]=DGlobal(\"",i));
      DInserta(r,DLink(c));
      DInserta(r,DLink(T_COMILLAS));
      DInserta(r,DLink(T_RPPCNL));
   }
   DInserta(r,DText("ivez=0;}\n"));
   return(r);
}

D *GeneraStart()
{
   D *r;
   r=DCreaLista();
   if(C_vlist->n>0){
       DInserta(r,FormateaInt("{int i;for(i=0;i<%d;i++)v[i]=nulo;}\n",
       C_vlist->n));
   }
   DInserta(r,DText("if(!DRun){FREE_LOCALS;return(nulo);}\n"));
   return(r);
}

D *GeneraTail(name)
D *name;
{
   D *r;
   r=DCreaLista();
   DInserta(r,DText("if(!DRun)DError(\""));
   DInserta(r,DLink(name));
   DInserta(r,DText("\");\n"));
   DInserta(r,DText("FREE_LOCALS;return(nulo);}\n"));
   DInserta(r,DText("#undef FREE_LOCALS\n\n\n"));
   return(r);
}

D *GeneraBlock(b)
D *b;
{
   int i;
   D *r;
   r=DCreaLista();
   for(i=0;i<b->n;i++){
      DInserta(r,GeneraSentencia(b->p.l[i]));
   }
   return(r);
}

D *GeneraSentencia(s)
D *s;
{
   D *r;
   if(s->t==100){
      r=DCreaLista();
      DInserta(r,DLink(T_LB));
      DInserta(r,DLink(T_NL));
      DInserta(r,GeneraBlock(s));
      DInserta(r,DLink(T_RB));
      DInserta(r,DLink(T_NL));
      return(r);
   }
   if(s->t==101){
      r=DCreaLista();
      DInserta(r,DText("F("));
      DInserta(r,GeneraExpresion(s->p.l[0]));
      DInserta(r,DLink(T_RPPCNL));
      return(r);
   }
   if(s->t==102){
      return(DText("if(DRun){FREE_LOCALS;return(nulo);}\n"));
   }
   if(s->t==103){
      r=DCreaLista();
      DInserta(r,DText("if(DRun){D*r;\nr="));
      DInserta(r,GeneraExpresion(s->p.l[0]));
      DInserta(r,DText(";\nFREE_LOCALS;return(r);}\n"));
      return(r);
   }
   if(s->t==104){
      r=DCreaLista();
      DInserta(r,DText("while(DRun&&DTest("));
      DInserta(r,GeneraExpresion(s->p.l[0]));
      DInserta(r,DText("))\n"));
      DInserta(r,GeneraSentencia(s->p.l[1]));
      return(r);
   }
   if(s->t==105){
      return(DText("break;\n"));
   }
   if(s->t==106){
      r=DCreaLista();
      DInserta(r,DText("if(DRun&&DTest("));
      DInserta(r,GeneraExpresion(s->p.l[0]));
      DInserta(r,DText("))\n"));
      DInserta(r,GeneraSentencia(s->p.l[1]));
      if(s->n==3){
         DInserta(r,DText("else\n"));
         DInserta(r,GeneraSentencia(s->p.l[2]));
      }
      return(r);
   }
   if(s->t==107){
      r=DCreaLista();
      DInserta(r,DText("for(\nF("));
      DInserta(r,GeneraExpresion(s->p.l[0]));
      DInserta(r,DText(");\nDRun&&DTest("));
      DInserta(r,GeneraExpresion(s->p.l[1]));
      DInserta(r,DText(");\nF("));
      DInserta(r,GeneraExpresion(s->p.l[2]));
      DInserta(r,DText("))\n"));
      DInserta(r,GeneraSentencia(s->p.l[3]));
      return(r);
   }
   return(DCreaNulo());
}

D *GeneraExpresion(e)
D *e;
{
   D *r;
   if(e->t==200){
      return(GeneraIgualdad(e));
   }
   if(e->t==201){
      return(GeneraLlamada(e));
   }
   else if(e->t==202){
      return(GeneraOperacion(e));
   }
   else if(e->t==203){
      return(GeneraLista(e->n,e->p.l));
   }
   else if(e->t==204){
      return(GeneraExtrae(e));
   }
   else if(e->t==205){
      return(GeneraSaca(e));
   }
   else if(e->t==206){
      return(GeneraGetSize(e));
   }
   else if(e->t==207){
      return(GeneraGetType(e));
   }
   else if(e->t==208){
      return(GeneraSacaMember(e));
   }
   else{
      r=GeneraItem(e);
   }
   return(r);
}

D *GeneraExtrae(e)
D *e;
{
   D *r;
   r=DCreaLista();
   DInserta(r,DText("Extrae("));
   DInserta(r,GeneraExpresion(e->p.l[0]));
   DInserta(r,DLink(T_COMA));
   DInserta(r,GeneraExpresion(e->p.l[1]));
   DInserta(r,DLink(T_RP));
   return(r);
}

D *GeneraSaca(e)
D *e;
{
   D *r;
   r=DCreaLista();
   DInserta(r,DText("SacaElemento("));
   DInserta(r,GeneraExpresion(e->p.l[0]));
   DInserta(r,DLink(T_COMA));
   DInserta(r,GeneraExpresion(e->p.l[1]));
   DInserta(r,DLink(T_RP));
   return(r);
}

D *GeneraSacaMember(e)
D *e;
{
   D *r;
   r=DCreaLista();
   DInserta(r,DText("SacaItem("));
   DInserta(r,GeneraExpresion(e->p.l[0]));
   DInserta(r,DLink(T_COMA));
   DInserta(r,GeneraExpresion(e->p.l[1]));
   DInserta(r,DLink(T_RP));
   return(r);
}

D *GeneraGetSize(e)
D *e;
{
   D *r;
   r=DCreaLista();
   DInserta(r,DText("GetSize("));
   DInserta(r,GeneraExpresion(e->p.l[0]));
   DInserta(r,DLink(T_RP));
   return(r);
}

D *GeneraGetType(e)
D *e;
{
   D *r;
   r=DCreaLista();
   DInserta(r,DText("GetType("));
   DInserta(r,GeneraExpresion(e->p.l[0]));
   DInserta(r,DLink(T_RP));
   return(r);
}

D *GeneraIgualdad(e)
D *e;
{
   D *r;
   r=DCreaLista();
   if(e->p.l[0]->t==D_TIPO_CHAR){
      if(isalpha(e->p.l[0]->p.c[0])){
          DInserta(r,DText("DAsigna("));
          DInserta(r,GeneraReferencia(e->p.l[0]));
          DInserta(r,DLink(T_COMA));
          DInserta(r,GeneraExpresion(e->p.l[1]));
          DInserta(r,DLink(T_RP));
          return(r);
      }
   }
   if(e->p.l[0]->t==204){
      DInserta(r,DText("Reinserta("));
      DInserta(r,GeneraExpresion(e->p.l[0]->p.l[0]));
      DInserta(r,DLink(T_COMA));
      DInserta(r,GeneraExpresion(e->p.l[0]->p.l[1]));
      DInserta(r,DLink(T_COMA));
      DInserta(r,GeneraExpresion(e->p.l[1]));
      DInserta(r,DLink(T_RP));
      return(r);
   }
   if(e->p.l[0]->t==205){
      DInserta(r,DText("PoneElemento("));
      DInserta(r,GeneraExpresion(e->p.l[0]->p.l[0]));
      DInserta(r,DLink(T_COMA));
      DInserta(r,GeneraExpresion(e->p.l[0]->p.l[1]));
      DInserta(r,DLink(T_COMA));
      DInserta(r,GeneraExpresion(e->p.l[1]));
      DInserta(r,DLink(T_RP));
      return(r);
   }
   if(e->p.l[0]->t==206){
      DInserta(r,DText("SetSize("));
      DInserta(r,GeneraExpresion(e->p.l[0]->p.l[0]));
      DInserta(r,DLink(T_COMA));
      DInserta(r,GeneraExpresion(e->p.l[1]));
      DInserta(r,DLink(T_RP));
      return(r);
   }
   if(e->p.l[0]->t==207){
      DInserta(r,DText("SetType("));
      DInserta(r,GeneraExpresion(e->p.l[0]->p.l[0]));
      DInserta(r,DLink(T_COMA));
      DInserta(r,GeneraExpresion(e->p.l[1]));
      DInserta(r,DLink(T_RP));
      return(r);
   }
   if(e->p.l[0]->t==208){
      DInserta(r,DText("PoneItem("));
      DInserta(r,GeneraExpresion(e->p.l[0]->p.l[0]));
      DInserta(r,DLink(T_COMA));
      DInserta(r,GeneraExpresion(e->p.l[0]->p.l[1]));
      DInserta(r,DLink(T_COMA));
      DInserta(r,GeneraExpresion(e->p.l[1]));
      DInserta(r,DLink(T_RP));
      return(r);
   }
   DInserta(r,DText("Coma("));
   DInserta(r,GeneraExpresion(e->p.l[0]));
   DInserta(r,DLink(T_COMA));
   DInserta(r,GeneraExpresion(e->p.l[1]));
   DInserta(r,DLink(T_RP));
   return(r);
}

D *GeneraReferencia(name)
D *name;
{
   int number;
   number=LocalizaNombre(C_alist,name);
   if(number<0){
      if(isupper(name->p.c[0])){
         number=LocalizaInserta(C_glist,DLink(name));
         return(FormateaInt("g[%d]",number));
      }
      else{
         number=LocalizaInserta(C_vlist,DLink(name));
         return(FormateaInt("v+%d",number));
      }
   }
   else{
      return(FormateaInt("&a%d",number));
   }
}

D *GeneraLlamada(e)
D *e;
{
   D *r,*name;
   int n,i;
   n=e->p.l[1]->n;
   {
      char a[256];
      sprintf(a,"_%s%d",e->p.l[0]->p.c,n);
      name=DText(a);
      LocalizaInserta(C_flist,DLink(name));
   }
   r=DCreaLista();
   DInserta(r,name);
   DInserta(r,DLink(T_LP));
   if(n>0){
      DInserta(r,GeneraExpresion(e->p.l[1]->p.l[0]));
      for(i=1;i<n;i++){
         DInserta(r,DLink(T_COMA));
         DInserta(r,GeneraExpresion(e->p.l[1]->p.l[i]));
      }
   }
   DInserta(r,DLink(T_RP));
   return(r);
}

D *GeneraOperacion(e)
D *e;
{
   D *r;
   r=DCreaLista();
   DInserta(r,DLink(e->p.l[0]));
   DInserta(r,DLink(T_LP));
   if(e->n==2){
      DInserta(r,GeneraExpresion(e->p.l[1]));
   }
   if(e->n==3){
      DInserta(r,GeneraExpresion(e->p.l[1]));
      DInserta(r,DLink(T_COMA));
      DInserta(r,GeneraExpresion(e->p.l[2]));
   }
   DInserta(r,DLink(T_RP));
   return(r);
}

#define MAXLISTE 8

D *GeneraLista(n,p)
int n;
D **p;
{
   D *r;
   r=DCreaLista();
   if(n==0){
      DInserta(r,DText("DCreaLista()"));
      return(r);
   }
   if(n<=MAXLISTE){
      int i;
      DInserta(r,FormateaInt("DCreaLista%d(",n));
      DInserta(r,GeneraExpresion(p[0]));
      for(i=1;i<n;i++){
         DInserta(r,DLink(T_COMA));
         DInserta(r,GeneraExpresion(p[i]));
      }
      DInserta(r,DLink(T_RP));
      return(r);
   }
   {
      DInserta(r,DText("Cat("));
      DInserta(r,GeneraLista(MAXLISTE,p));
      DInserta(r,DLink(T_COMA));
      DInserta(r,GeneraLista(n-MAXLISTE,p+MAXLISTE));
      DInserta(r,DLink(T_RP));
      return(r);
   }
}

D *GeneraItem(c)
D *c;
{
   int number;
   if(c->t==D_TIPO_NULO){
      number=0;
      return(DText("nulo"));
   }
   else {
      if(isalpha(c->p.c[0])){
         number=LocalizaNombre(C_alist,c);
         if(number<0){
            if(isupper(c->p.c[0])){
               number=LocalizaInserta(C_glist,DLink(c));
               return(FormateaInt("G(%d)",number));
            }
            else{
               number=LocalizaInserta(C_vlist,DLink(c));
               return(FormateaInt("V(%d)",number));
            }
         }
         else{
            return(FormateaInt("DLink(a%d)",number));
         }
      }
      else if(c->p.c[0]=='<'){
         number=LocalizaInserta(C_glist,DLink(c));
         return(FormateaInt("G(%d)",number));
      }
      else{
         number=LocalizaInserta(C_clist,DLink(c));
         return(FormateaInt("C(%d)",number));
      }
   }
}

D *GeneraTabla()
{
   D *tabla;
   int i;
   tabla=DCreaLista();
   for(i=0;i<C_elist->n;i++){
      DInserta(tabla,DText("E"));
      DInserta(tabla,DLink(C_elist->p.l[i]));
      DInserta(tabla,DText("\n"));
   }
   for(i=0;i<C_dlist->n;i++){
      if(LocalizaNombre(C_slist,C_dlist->p.l[i])<0){
         DInserta(tabla,DText("D"));
         DInserta(tabla,DLink(C_dlist->p.l[i]));
         DInserta(tabla,DText("\n"));
      }
   }
   for(i=0;i<C_flist->n;i++){
      if(LocalizaNombre(C_dlist,C_flist->p.l[i])<0){
         DInserta(tabla,DText("U"));
         DInserta(tabla,DLink(C_flist->p.l[i]));
         DInserta(tabla,DText("\n"));
      }
   }
   return(tabla);
}

int LocalizaNombre(t,c)
D *t,*c;
{
   int i;
   for(i=0;i<t->n;i++){
      if(t->p.l[i]->n==c->n){
         if(strcmp(t->p.l[i]->p.c,c->p.c)==0) return(i);
      }
   }
   return(-1);
}

int LocalizaInserta(t,c)
D *t,*c;
{
   int i;
   for(i=0;i<t->n;i++){
      if(t->p.l[i]->n==c->n){
         if(strcmp(t->p.l[i]->p.c,c->p.c)==0){
            DLibera(c);
            return(i);
         }
      }
   }
   DInserta(t,c);
   return(t->n-1);
}

D *FormateaChar(a,b)
char *a,*b;
{
   char name[256];
   sprintf(name,a,b);
   return(DText(name));
}

D *FormateaInt(a,b)
char *a;
int b;
{
   char name[256];
   sprintf(name,a,b);
   return(DText(name));
}
/*C*/
