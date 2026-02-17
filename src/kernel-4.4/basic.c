/*PMQQG*/
#include "D.h"
/*C*/

/*
$$=r94_kernel() 
$$   Module [kernel-4.3]
$$
$$   The 'r94 programing system' is structured in levels. The root level is
$$   called the 'kernel'. This module contains the routines that perform
$$   elementary tasks:
$$      file 'D.h'     - include file with all needed definitions
$$      file 'basic.r' - intrisic-routines
$$      files '*.r'    - additional files, with library routines
$$                       (binary.r, conversion.r, manipulate.r)
$$   Files with suffix 'r' have to be converted (translated) to C-source files
$$   Normally this is done by the translator program 'r94'. However, this 
$$   program uses also the routines in [kernel-4.3].
$$   The routines in this package, although formally are 'r94' source
$$   files, contain only C-routines. They can be converted to C-source files
$$   by copying the files to 'c' files and adding the first line 
$$   '#include "D.h"' 
$$
$$                     EMBEDDED C-CODE
$$
$$   r94-language allows the inclusion of C-code. A line with the C-comment 
$$   [/][*][C][*][/] switches between r94-syntax and C-syntax.  
$$      
$$                     DOCUMENTATION BY COMMENT LINES
$$
$$   Comment lines beginning with two consecutive dolar signs can be extracted 
$$   automatically to generate documentation.
$$   An equal sign in third position marks the title the issue.
$$
$$                     DEFINITIONS
$$
$$   Types, global valriables, and alias are defined in file [kernel-4.3]/D.h 
$$   Other modules use a local copy of this file
$$
$$      Start and stop  
$$         void DStart(int argc,char *argv[])
$$         void DStops() 
$$      Memory management
$$         char *DMalloc(int n)
$$         char *DRealloc(char *a,int n,) 
$$         void DFree(char *a) 
$$         void DMallocPrint() 
$$
$$                     ERROR MANAGEMENT
$$ 
$$   The global integer variable 'DRun' is normally set to 1, in case of
$$   error is set to 0. This can be done by routine DError(char *msg),
$$   that in addition prints a text message.
$$                      
$$
$$                     DATA STRUCTURES
$$
$$    The r94-routines manage all data through descriptors, structures of a 
$$    type called D, that contains the following fields:
$$     t     data type, one of:
$$             D_TIPO_NULO    : nothing
$$             D_TIPO_BIT     : bit array (actually not implemented)
$$             D_TIPO_CHAR    : character array
$$             D_TIPO_INT     : integer array
$$             D_TIPO_REAL    : single precission real array
$$             D_TIPO_FLOAT   : the same as D_TIPO_REAL 
$$             D_TIPO_DOUBLE  : double precission array
$$             D_TIPO_FUNCION : pointer to function
$$             D_TIPO_LISTA   : array of pointers to "D" structures
$$     p.n   Not used
$$     p.c   Pointer to data (character)
$$     p.i   Pointer to data (integer)
$$     p.r   Pointer to data (real)
$$     p.d   Pointer to data (double precision)
$$     p.l   Pointer to data (pointer to an "D" array)
$$     p.f   Pointer to function
$$     n     Number data items or number of arguments (function)
$$     l     Number of times this structure is referenced
$$     aux.c Auxiliar pointer to character (normally NULL)
$$     free  Pointer to free resources routine (only in lists)
$$   The types from D_TIPO_CHAR to D_TIPO_DOUBLE are called 'numerical arrays'
$$   or 'vectors' and contain numeric values in consecutive memory positions.
$$   Each data strcuture has a reference count 'l', normally set to 1 
$$   after creation. This count must be incremented when the data is 
$$   referenced in another place (e.g., included in a list). When the
$$   reference is not longer used, this counter must be decremented, 
$$   and the associated memory deallocated when the counter becomes zero. 
$$   The type D_TIPO_LISTA implements lists,
$$   through an array of pointers to data structures.
$$
$$                     DATA CREATION AND DELETION
$$
$$   The routines DCreaChar(int n), DCreaInt(int n), DCreaReal(int n),
$$   DCreaDouble(int n) create vectors of given size and type, and return
$$   a pointer to the corresponding D-structure. The convenience routines
$$   DText(char *a), DInt(int i), DReal(real r), and DDouble(double d)
$$   create a 'numerical array' of size one, with the specified value.
$$   The routine DCreaNulo() returns a pointer to a null D-structure.
$$   DCreaFuncion(D*(*f)(),int n) creates a 'function' D-structure and
$$   returns a pointer to it. 'f' is a pointer to a valid r94-function (see
$$   bellow) and 'n' the number of arguments.
$$   DCreaLista() creates and return a pointer to an empty list.
$$   DCreaLista1(D *a1) to DCreaLista8(D *a1, ..., D *a8) create lists 
$$   initializated with the given elements. 
$$   The macro DLink(D *a), increments the counter of a D-structure.
$$   To destroy a D-structure, the routine DLibera(D *a) can be used.
$$   The counter is decremented and the memory dealocated if the counter
$$   becomes zero. 
$$   In the case of a list, the member 'free' can be set to a one-argument 
$$   function (the list itself) that will be executed prior to deletion 
$$   (i.e. to deallocate miscelaneous computer resources). 
$$   Afterwards, routine DLibera() is called for each element of the list.
$$
$$                     MISCELLANEOUS DATA MANIPULATION
$$
$$   int DTest(D *a) - returns the 'logical' value of an r94-type. In the case
$$   of a vector is 1/0 if the first element, if any, is different to zero. In
$$   all other cases 0 is returned.
$$
$$   D *DAmplia(D *a,n) - increases the storage capacity of a vector or list
$$   In case of list, new elements are initilizated by DCreaNulo()
$$
$$   D *DInserta(D *l,D *a) - insert an additional element in a list
$$
$$   D *DAsigna(D **a,D *b) - free a, and then set a to b, return b
$$
$$   D *DExec(D *f,D *a) - execute the function 'f' using arguments in list 'a'
$$   and return the value returned by the function. A maximum of 8 arguments 
$$   are allowed.
$$
$$   D **DGlobal(char *a) - This routine returns a pointer to a pointer to
$$   an r94-type, associated with name a. The r94-type is automatically
$$   created the first time a new name appears. If the name begins with "<",
$$   the type is initially an one-element r94-integer with a unique value.
$$   Otherwise, a r94-null is created.
$$
$$   DGlobalClear() - Frees the space allocated by DGlobal calls.
$$
$$
$$                     r94-PROTOCOL
$$
$$   r94-routines are the ones that verify the following protocol:
$$
$$   1 - Result and all arguments are of type D* (pointers to D-structures)
$$   2 - The number of arguments is between 0 and 8
$$   3 - The name begins with "_" and ends with a digit (number of args.)
$$   4 - All arguments are "freeded" (by calling DLibera) and always a result
$$       is returned
$$   5 - Before to make its work the variable DRun is checked, if 0 return
$$       inmediatelly (after freeing the arguments)
$$   6 - In case of error, call DError and return
$$
$$   This is an example:
$$
$$      D *_printstring1(a) D*a;
$$      {
$$         if(!DRun){
$$            DLibera(a);
$$            return(DCreaNulo());
$$         }
$$         if(a->t!=D_TIPO_CHAR){
$$             DError("_printstring1 : invalid argument");
$$             DLibera(a);
$$             return(DCreaNulo());
$$         }
$$         printf("%s\n",a->p.c);
$$         DLibera(a);
$$         return(DCreaNulo());
$$      }
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
/*
$$=DStart()
$$   C-routine
$$
$$   void DStart(argc,argv) int argc; char *argv[];
$$
$$   This subroutine should be called before other r94 system routines.
$$   Everything is initialized (counters, global variables, etc).
$$      argc  - number of elements in argv
$$      argv  - array of null terminated text strings
$$
$$   Normally argc and argv are available as the arguments of the C main
$$   program.
*/

void DStart(argc,argv) int argc; char *argv[];
{
   DRun=1;
   alloc_count=0;
   free_count=0;
   static_count=0;
   {
      int i;
      D *x;
      x=DCreaLista();
      for(i=0;i<argc;i++){
         DInserta(x,DText(argv[i]));
      }
      DLibera(DAsigna(DGlobal("Arguments"),x));
   }
}

/*
$$=DStop()
$$   C-routine
$$
$$   void DStop() 
$$
$$   This subroutine can be before program exit.
$$   Deallocates memory and prints a summary of allocation/deallocation calls
$$   The neto value should be zero. Otherwise, a memory leak occurs in some
$$   part of the code.
*/

void DStop()
{
   DGlobalClear();
   MallocPrint();
   if(DRun)
      exit(0);
   else
      exit(-1);
}

/*
$$=DMalloc()
$$   C-routine
$$
$$   char *DMalloc(n) int n;
$$
$$   Interface to 'malloc' routine. Allocate n bytes of memory.
$$   Increment 'alloc_count' counter
*/

char *DMalloc(n) int n;
{
   char* p;
   if(n==0){
      printf("DMalloc(0) !!!!\n");exit(-1);
   }
   p=malloc(n);  
   if(p==NULL){
      printf("Out of memory (rs=%d)\n",n);
      exit(-1);
   }
   alloc_count++;
   return(p);
}

/*
$$=DMalloc()
$$   C-routine
$$
$$   char *DRealloc(q,n) char *q; int n;
$$
$$   Interface to 'remalloc' routine. Reallocate n bytes of memory.
*/

char *DRealloc(q,n) char *q; int n;
{
   char* p;
   if(q==NULL){
      printf("DRealloc(0,*) !!!!\n");exit(-1);
   }
   if(n==0){
      printf("DRealloc(*,0) !!!!\n");exit(-1);
   }
   p=realloc(q,n);  
   if(p==NULL){
      printf("Out of memory (rs=%d)\n",n);
      exit(-1);
   }
   return(p);
}

/*
$$=DFree()
$$   C-routine
$$
$$   void DFree(q) char *q; 
$$
$$   Interface to 'free' routine. Deallocate memory.
$$   Increment 'free_count' counter
*/

void DFree(p) char* p;
{
   if(p==NULL){
      printf("DFree(0) !!!!\n");exit(-1);
   }
   free(p);  
   free_count++;
}

/*
$$=MallocPrint()
$$   C-routine
$$
$$   void MallocPrint(q) char *q; 
$$
$$   Print 'free_count' and 'free_count'+'static_count' counters
$$   At program exit, both quantities should be equal
*/

void MallocPrint()
{
    printf("Allocated memory: %d-%d=%d\n",alloc_count,free_count+static_count,
    alloc_count-free_count-static_count);
}

void DError(a) char *a;
{
   printf("Error : %s\n",a);
   DRun=0;
}

D* DCreaNulo()
{
   static D EstructuraNula={D_TIPO_NULO};
   return(&EstructuraNula);
}  

D* DCreaChar(n) int n;
{
   D* retorno;
   retorno=(D*)DMalloc(sizeof(D));
   retorno->n=n;
   retorno->l=1;
   retorno->t=D_TIPO_CHAR;
   retorno->p.c=DMalloc(n+1);
   retorno->p.c[n]=0;
   retorno->aux.c=NULL;
   return(retorno);
}  

D* DCreaInt(n) int n;
{
   D* retorno;
   retorno=(D*)DMalloc(sizeof(D));
   retorno->n=n;
   retorno->l=1;
   retorno->t=D_TIPO_INT;
   retorno->p.i=(int*)DMalloc(n*sizeof(int)+1);
   retorno->aux.c=NULL;
   return(retorno);
}  

D* DCreaReal(n) int n;
{
   D* retorno;
   retorno=(D*)DMalloc(sizeof(D));
   retorno->n=n;
   retorno->l=1;
   retorno->t=D_TIPO_REAL;
   retorno->p.r=(real*)DMalloc(n*sizeof(real)+1);
   retorno->aux.c=NULL;
   return(retorno);
}  

D* DCreaDouble(n) int n;
{
   D* retorno;
   retorno=(D*)DMalloc(sizeof(D));
   retorno->n=n;
   retorno->l=1;
   retorno->t=D_TIPO_DOUBLE;
   retorno->p.d=(double*)DMalloc(n*sizeof(double)+1);
   retorno->aux.c=NULL;
   return(retorno);
}  

D* DText(a) char *a;
{
   D* res;
   res=DCreaChar(strlen(a));
   strcpy(res->p.c,a);
   return(res);
}

D* DInt(a) int a;
{
   D *res;
   res=DCreaInt(1);
   res->p.i[0]=a;
   return(res);
} 

D* DReal(a) real a;
{
   D *res;
   res=DCreaReal(1);
   res->p.r[0]=a;
   return(res);
} 

D* DDouble(a) double a;
{
   D *res;
   res=DCreaDouble(1);
   res->p.d[0]=a;
   return(res);
} 

D* DCreaFuncion(f,n) D* (*f)(); int n;
{
   D* retorno;
   retorno=(D*)DMalloc(sizeof(D));
   retorno->n=n;
   retorno->l=1;
   retorno->t=D_TIPO_FUNCION;
   retorno->p.f=f;
   retorno->aux.c=NULL;
   return(retorno);
}

D* DCreaLista()
{
   D* retorno;
   retorno=(D*)DMalloc(sizeof(D));
   retorno->n=0;
   retorno->l=1;
   retorno->t=D_TIPO_LISTA;
   retorno->p.l=(D**)DMalloc(1);
   retorno->aux.c=NULL;
   retorno->free=NULL;
   return(retorno);
}

static D *DCreaListaVacia(n) int n;
{
   D* retorno;
   retorno=(D*)DMalloc(sizeof(D));
   retorno->n=n;
   retorno->l=1;
   retorno->t=D_TIPO_LISTA;
   retorno->p.l=(D**)DMalloc(n*sizeof(D*)+1);
   retorno->aux.c=NULL;
   retorno->free=NULL;
   return(retorno);
}

D *DCreaLista1(a0) D *a0;
{
   D *retorno;
   retorno=DCreaListaVacia(1);
   retorno->p.l[0]=a0;
   return(retorno);
}

D *DCreaLista2(a0,a1) D *a0,*a1;
{
   D *retorno;
   retorno=DCreaListaVacia(2);
   retorno->p.l[0]=a0;
   retorno->p.l[1]=a1;
   return(retorno);
}

D *DCreaLista3(a0,a1,a2) D *a0,*a1,*a2;
{
   D *retorno;
   retorno=DCreaListaVacia(3);
   retorno->p.l[0]=a0;
   retorno->p.l[1]=a1;
   retorno->p.l[2]=a2;
   return(retorno);
}

D *DCreaLista4(a0,a1,a2,a3) D *a0,*a1,*a2,*a3;
{
   D *retorno;
   retorno=DCreaListaVacia(4);
   retorno->p.l[0]=a0;
   retorno->p.l[1]=a1;
   retorno->p.l[2]=a2;
   retorno->p.l[3]=a3;
   return(retorno);
}

D *DCreaLista5(a0,a1,a2,a3,a4) D *a0,*a1,*a2,*a3,*a4;
{
   D *retorno;
   retorno=DCreaListaVacia(5);
   retorno->p.l[0]=a0;
   retorno->p.l[1]=a1;
   retorno->p.l[2]=a2;
   retorno->p.l[3]=a3;
   retorno->p.l[4]=a4;
   return(retorno);
}

D *DCreaLista6(a0,a1,a2,a3,a4,a5) D *a0,*a1,*a2,*a3,*a4,*a5;
{
   D *retorno;
   retorno=DCreaListaVacia(6);
   retorno->p.l[0]=a0;
   retorno->p.l[1]=a1;
   retorno->p.l[2]=a2;
   retorno->p.l[3]=a3;
   retorno->p.l[4]=a4;
   retorno->p.l[5]=a5;
   return(retorno);
}

D *DCreaLista7(a0,a1,a2,a3,a4,a5,a6) D *a0,*a1,*a2,*a3,*a4,*a5,*a6;
{
   D *retorno;
   retorno=DCreaListaVacia(7);
   retorno->p.l[0]=a0;
   retorno->p.l[1]=a1;
   retorno->p.l[2]=a2;
   retorno->p.l[3]=a3;
   retorno->p.l[4]=a4;
   retorno->p.l[5]=a5;
   retorno->p.l[6]=a6;
   return(retorno);
}

D *DCreaLista8(a0,a1,a2,a3,a4,a5,a6,a7) D *a0,*a1,*a2,*a3,*a4,*a5,*a6,*a7;
{
   D *retorno;
   retorno=DCreaListaVacia(8);
   retorno->p.l[0]=a0;
   retorno->p.l[1]=a1;
   retorno->p.l[2]=a2;
   retorno->p.l[3]=a3;
   retorno->p.l[4]=a4;
   retorno->p.l[5]=a5;
   retorno->p.l[6]=a6;
   retorno->p.l[7]=a7;
   return(retorno);
}

D* DAmplia(a,n) D  *a; int n;
{
   int m=1;
   if(!DRun){ return(a); }
   if(a->n>n){
      DError("DAmplia : no decrement allowed");
      return(a);
   }
   while(m<n)m*=2;
   if(a->t>=D_TIPO_LISTA){
      int j;
      a->p.l=(D**)DRealloc((char*)a->p.l,m*sizeof(D*));
      for(j=a->n;j<n;j++){
         a->p.l[j]=DCreaNulo();
      }
      a->n=n;
      return(a);
   }
   if(a->t==D_TIPO_CHAR){
      a->p.c=(char*)DRealloc((char*)a->p.c,(m+1)*sizeof(char));
      a->n=n;
      a->p.c[n]=0;
      return(a);
   }
   if(a->t==D_TIPO_INT){
      a->p.i=(int*)DRealloc((char*)a->p.i,m*sizeof(int));
      a->n=n;
      return(a);
   }
   if(a->t==D_TIPO_REAL){
      a->p.r=(real*)DRealloc((char*)a->p.r,m*sizeof(real));
      a->n=n;
      return(a);
   }
   if(a->t==D_TIPO_DOUBLE){
      a->p.d=(double*)DRealloc((char*)a->p.r,m*sizeof(double));
      a->n=n;
      return(a);
   }
   DError("DAmplia : bad arg1 ");
   return(a);
}

D* DInserta(a,b) D  *a,*b;
{
   if(!DRun){ DLibera(b);return(a); }
   if(a->t<D_TIPO_LISTA){
      DError("DInserta: arg1 is not a list");
      DLibera(b);return(a);
   }
   else {
      DAmplia(a,a->n+1);
      a->p.l[a->n-1]=b;
   }
   return(a);
}

void DLibera(a) D* a;
{
   a->l--;
   if(a->l>0)return;
   if(a->t>=D_TIPO_LISTA){   
      int i;
      if(a->free!=NULL){
         a->free(a);
      }
      for(i=0;i<a->n;i++){
         DLibera(a->p.l[i]);
      }
      DFree(a->p.c);
      DFree((char*)a);
      return;
   }
   else if(a->t>=D_TIPO_CHAR&&a->t<=D_TIPO_DOUBLE){   
      DFree(a->p.c);
      DFree((char*)a);
      return;
   }
   else if(a->t==D_TIPO_FUNCION){   
      DFree((char*)a);
      return;
   }
}

int DTest(a) D *a;
{
   int i=0;
   if(a->n){
      switch(a->t){
      case D_TIPO_CHAR :
         i=a->p.c[0]!=0;
         break;
      case D_TIPO_INT :
         i=a->p.i[0]!=0;
         break;
      case D_TIPO_REAL :
         i=a->p.r[0]!=0;
         break;
      case D_TIPO_DOUBLE :
         i=a->p.d[0]!=0;
         break;
      }
   }
   DLibera(a);
   return(i);
}

D *DAsigna(a,b) D **a; D *b;
{
   DLibera(*a);
   *a=DLink(b);
   return(b);
}

D *DExec(a,b) D *a,*b;
{
   if(!DRun){
      DLibera(a);return(b);
   }
   if(a->t!=D_TIPO_FUNCION){
      if(a->t!=D_TIPO_NULO){
         DError("DExec : arg1 not funcion");
      }
      DLibera(a);return(b);
   }
   if(b->t!=D_TIPO_LISTA){
      DError("DExec : arg2 not a list");
      DLibera(a);return(b);
   }
   if(b->n!=a->n){
      DError("DExec : arg1 and arg2 are inconsistent");
      DLibera(a);return(b);
   }
   {
      D *res;
      D * (*f)();
      f=a->p.f;
      switch(b->n){
      case 0:
         res=(*f)();
         DLibera(a);DLibera(b);
         break;
      case 1:
         res=(*f)(DLink(b->p.l[0]));
         DLibera(a);DLibera(b);
         break;
      case 2:
         res=(*f)(DLink(b->p.l[0]),
                  DLink(b->p.l[1]));
         DLibera(a);DLibera(b);
         break;
      case 3:
         res=(*f)(DLink(b->p.l[0]),
                  DLink(b->p.l[1]),
                  DLink(b->p.l[2]));
         DLibera(a);DLibera(b);
         break;
      case 4:
         res=(*f)(DLink(b->p.l[0]),
                  DLink(b->p.l[1]),
                  DLink(b->p.l[2]),
                  DLink(b->p.l[3]));
         DLibera(a);DLibera(b);
         break;
      case 5:
         res=(*f)(DLink(b->p.l[0]),
                  DLink(b->p.l[1]),
                  DLink(b->p.l[2]),
                  DLink(b->p.l[3]),
                  DLink(b->p.l[4]));
         DLibera(a);DLibera(b);
         break;
      case 6:
         res=(*f)(DLink(b->p.l[0]),
                  DLink(b->p.l[1]),
                  DLink(b->p.l[2]),
                  DLink(b->p.l[3]),
                  DLink(b->p.l[4]),
                  DLink(b->p.l[5]));
         DLibera(a);DLibera(b);
         break;
      case 7:
         res=(*f)(DLink(b->p.l[0]),
                  DLink(b->p.l[1]),
                  DLink(b->p.l[2]),
                  DLink(b->p.l[3]),
                  DLink(b->p.l[4]),
                  DLink(b->p.l[5]),
                  DLink(b->p.l[6]));
         DLibera(a);DLibera(b);
         break;
      case 8:
         res=(*f)(DLink(b->p.l[0]),
                  DLink(b->p.l[1]),
                  DLink(b->p.l[2]),
                  DLink(b->p.l[3]),
                  DLink(b->p.l[4]),
                  DLink(b->p.l[5]),
                  DLink(b->p.l[6]),
                  DLink(b->p.l[7]));
         DLibera(a);DLibera(b);
         break;
      default:
         DError("DExec : bad number of function arguments");
         DLibera(a);return(b);
      }
      return(res);
   }  
}

typedef struct self_GlobalVar {
    struct self_GlobalVar *next;
    char *name;
    D *d;
} GlobalVar;

static GlobalVar *DGlobalStart;
static int DGlobalCount;

D **DGlobal(alfa) char *alfa;
{
   GlobalVar *p;
   static int ivez=1;
   if(ivez){
      DGlobalCount=1001;
      DGlobalStart=(GlobalVar*)0;
      ivez=0;
   }
   p=DGlobalStart;
   while(p!=0){
      if(strcmp(alfa,p->name)==0){
         if(strlen(p->name)==strlen(alfa)){
            return(&(p->d));
         }
      }
      p=p->next;
   }
   p=(GlobalVar*)DMalloc(sizeof(GlobalVar));
   p->next=DGlobalStart;
   p->name=DMalloc(strlen(alfa)+1);
   strcpy(p->name,alfa);
   if(alfa[0]=='<'){
      p->d=DInt(DGlobalCount++);
      p->d->aux.c=p->name;
   }
   else{
      p->d=DCreaNulo();
   }
   DGlobalStart=p;
   return(&(p->d));
}

void DGlobalClear()
{
   GlobalVar *p;
   while(DGlobalStart!=0){
      p=DGlobalStart;
      DGlobalStart=p->next;
      DLibera(p->d);
      DFree(p->name);
      DFree(p);
   }
}

D*DLink(D*a)
{
    a->l++;
    return(a);
}
/*C*/
