/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_algorithm_accumulate3();
D*_max1();
D*_algorithm_accumulate2();


#define FREE_LOCALS {F(a0);F(a1);}
D*_algorithm_accumulate2(a0,a1)D*a0,*a1;{
static D *nulo;
static int ivez=1;if(ivez){
nulo=DCreaNulo();
static_count+=0;
ivez=0;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun){D*r;
r=_algorithm_accumulate3(DLink(a0),DLink(a1),_max1(DLink(a0)));
FREE_LOCALS;return(r);}
if(!DRun)DError("algorithm_accumulate");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/
D *_algorithm_accumulate3(D *index,D *in,D *size)
{
   D *res;
   int n,m,nn,i,j,k;
   if(!DRun){
      DLibera(index);DLibera(in);return(size);
   }
   index       = __int1(index);
   if(in->t<D_TIPO_DOUBLE) in=__real1(in);
   else                    in=__double1(in);
   size        = __int1(size);
   if(!DRun||in->n==0||size->n!=1){
      DError("algorithm_accumulate : bad argument");
      DLibera(index);DLibera(in);return(size);
   }
   n    = in->n;
   m    = index->n/n;
   nn   = size->p.i[0];
   if(in->t==D_TIPO_REAL){
      res  = DCreaReal(nn); for(i=0;i<nn;i++) res->p.r[i]=0;
      k=0;
      for(i=0;i<n;i++){
         for(j=0;j<m;j++){
	    res->p.r[index->p.i[k]-1]+=in->p.r[i];
            k++;
         }
      }
   }
   else{
      res  = DCreaDouble(nn); for(i=0;i<nn;i++) res->p.d[i]=0;
      k=0;
      for(i=0;i<n;i++){
         for(j=0;j<m;j++){
	    res->p.d[index->p.i[k]-1]+=in->p.d[i];
            k++;
         }
      }
   }
   DLibera(index);DLibera(in);DLibera(size);return(res);
}
/*C*/


