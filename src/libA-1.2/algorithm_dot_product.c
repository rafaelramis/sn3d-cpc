/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_algorithm_dot_product3();


/*C*/

D *_algorithm_dot_product3(D *_v1, D*_v2, D*_dim)
{
   D *res;
   int dim,n,i1,i2,i,j;
   if(!DRun){
      DLibera(_v1);DLibera(_v2);return(_dim);
   }
   _dim   = __int1(_dim);
   if(_v1->t==D_TIPO_DOUBLE||_v2->t==D_TIPO_DOUBLE){
      _v1    = __double1(_v1);
      _v2    = __double1(_v2);
   }
   else{
      _v1    = __real1(_v1);
      _v2    = __real1(_v2);
   }
   if(!DRun||_dim->n!=1){
      DError("algorithm_dot_product : bad argument");
      DLibera(_v1);DLibera(_v2);return(_dim);
   }
   dim    = _dim->p.i[0];
   n      = ((_v1->n>_v2->n)?_v1->n:_v2->n);
   if(n==_v1->n) i1=dim; else i1=0;
   if(n==_v2->n) i2=dim; else i2=0;
   n=n/dim;
   if(_v1->t==D_TIPO_DOUBLE){
      double p,*v1,*v2;
      res    = DCreaDouble(n);
      v1     = _v1->p.d;
      v2     = _v2->p.d;
      for(i=0;i<n;i++){
         p=0;
         for(j=0;j<dim;j++){
            p += v1[i*i1+j]*v2[i*i2+j];
         }
         res->p.d[i]=p;
      }
   }
   else{
      real p,*v1,*v2;
      res    = DCreaReal(n);
      v1     = _v1->p.r;
      v2     = _v2->p.r;
      for(i=0;i<n;i++){
         p=0;
         for(j=0;j<dim;j++){
            p += v1[i*i1+j]*v2[i*i2+j];
         }
         res->p.r[i]=p;
      }
   }
   DLibera(_v1);DLibera(_v2);DLibera(_dim);return(res);
}

/*C*/


