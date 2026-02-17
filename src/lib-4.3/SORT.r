$$=sort()
$$
$$    i=sort(a)
$$    This routine interfaces with C-qsort(). If "a" is vector, the routine
$$    returns a vector of indexes to elements sorted by arithmetic value.
$$    If "a" is a list of character strings, it returns indexes to elements
$$    ordered by lexical value.

sort(a);

/*C*/

#include <string.h>
#include <stdlib.h>

static double *DoubleSort_P;

static int DoubleSort_F(a,b) char *a,*b;
{
   double dif;
   int i1,i2,m;
   i1= *((int*)a);
   i2= *((int*)b);
   dif=DoubleSort_P[i1]-DoubleSort_P[i2];
   if(dif>0)      m=1;
   else if(dif<0) m= -1;
   else           m=0;
   return(m);
}

static D **LexSort_P;

static int LexSort_F(a,b) char *a,*b;
{
   int i1,i2;
   i1= *((int*)a);
   i2= *((int*)b);
   return(strcmp(LexSort_P[i1]->p.c,LexSort_P[i2]->p.c));
}

D *LexSort(a) D *a;
{
   if(!DRun)return(a);
   if(a->t<D_TIPO_LISTA){
      DError("LexSort: Bad argument");
      return(a);
   }
   {
      int i;
      D *b;
      for(i=0;i<a->n;i++){
         if(a->p.l[i]->t!=D_TIPO_CHAR){
            DError("sort: Bad argument");
            return(a);
         }
      }
      b=DCreaInt(a->n);
      for(i=0;i<a->n;i++){
         b->p.i[i]=i;
      }
      LexSort_P=a->p.l;
      qsort(b->p.i,b->n,sizeof(int),LexSort_F);
      for(i=0;i<a->n;i++){
         b->p.i[i]+=1;
      }
      DLibera(a);
      return(b);
   }
}

D *_sort1(a) D *a;
{
   if(!DRun)return(a);
   if(a->t>=D_TIPO_LISTA)return(LexSort(a));
   a=__double1(a);
   if(!DRun){
      DError("sort: Bad argument");
      return(a);
   }
   {
      D *b;
      b=DCreaInt(a->n);
      {
         int i;
         for(i=0;i<a->n;i++){
            b->p.i[i]=i;
         }
      }
      DoubleSort_P=a->p.d;
      qsort(b->p.i,b->n,sizeof(int),DoubleSort_F);
      DLibera(a);
      {
         int i;
         for(i=0;i<b->n;i++){
            b->p.i[i]++;
         }
      }
      return(b);
   }
}

/*C*/
