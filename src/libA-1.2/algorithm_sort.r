$$=algorithm_sort_multiple()
$$    b=algorithm_sort_multiple(a)
$$
$$    This routine is used in topologic computations to determine
$$    conectivities between cell, triangles, nodes, ...
$$       a is a list of vectors
$$       b is the position of elements of a#1 when sorted by 
$$       increasing value (similar as b=sort(a#1))
$$       if two elements of a#i are equal, then a#(i+1) is used

algorithm_sort_multiple(a);

/*C*/

#include <stdlib.h>

static D *vector_list;

static int compare(D *vector,int i1,int i2)
{
   int m=0;
   if(vector->t==D_TIPO_INT){
      int dif;
      dif=vector->p.i[i1]-vector->p.i[i2];
      if(dif>0) m=1; else if(dif<0) m= -1;
   }
   else if(vector->t==D_TIPO_REAL){
      real dif;
      dif=vector->p.r[i1]-vector->p.r[i2];
      if(dif>0) m=1; else if(dif<0) m= -1;
   }
   else if(vector->t==D_TIPO_DOUBLE){
      double dif;
      dif=vector->p.d[i1]-vector->p.d[i2];
      if(dif>0) m=1; else if(dif<0) m= -1;
   }
   else if(vector->t==D_TIPO_CHAR){
      int dif;
      dif=vector->p.c[i1]-vector->p.c[i2];
      if(dif>0) m=1; else if(dif<0) m= -1;
   }
   return(m);
}

static int comparefun(a,b) char *a,*b;
{
   int i1,i2,m,i;
   i1= *((int*)a);
   i2= *((int*)b);
   for(i=0;i<vector_list->n;i++){
      m = compare(vector_list->p.l[i],i1,i2);
      if(m!=0)return(m);
   }
   return(m);
}

D *_algorithm_sort_multiple1(D*a)
{
   int i,n;
   D *b;
   if(!DRun){
      return(a);
   }
   if(a->n==0||a->t<D_TIPO_LISTA){
      DError("algorithm_sort_multiple : bad argument (1)");
      return(a);
   }
   n=a->p.l[0]->n;
   for(i=1;i<a->n;i++){
      if(a->p.l[i]->n!=n||
         a->p.l[i]->t<D_TIPO_CHAR||
	 a->p.l[i]->t>D_TIPO_DOUBLE){
            DError("algorithm_sort_multiple : bad argument (2)");
            return(a);
      }
   }
   b=DCreaInt(a->p.l[0]->n);
   for(i=0;i<b->n;i++) b->p.i[i]=i;
   vector_list=a;
   qsort(b->p.i,b->n,sizeof(int),comparefun);
   for(i=0;i<b->n;i++) b->p.i[i]++;
   DLibera(a);return(b);
}

/*C*/
