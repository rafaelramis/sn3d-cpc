/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_algorithm_srand1();
D*_algorithm_rand1();


/*C*/
#include <stdlib.h>
D *_algorithm_srand1(D *seed)
{
   if(!DRun)return(seed);
   seed        = __int1(seed);
   if(!DRun||seed->n!=1){
      DError("algorithm_srand : bad argument");
      return(seed);
   }
   srand((unsigned int) seed->p.i[0]);
   return(seed);
}
/*C*/


/*C*/
D *_algorithm_rand1(D *n)
{
   D *res;
   int i;
   if(!DRun)return(n);
   n=__int1(n);
   if(!DRun){
      DError("algorithm_rand : bad argument type");
      return(n);
   }
   if(n->n!=1){
      DError("algorithm_rand : bad argument size");
      return(n);
   }
   if(n->p.i[0]<0){
      DError("algorithm_rand : negative argument");
      return(n);
   }
   res=DCreaReal(n->p.i[0]);
   for(i=0;i<res->n;i++){
      res->p.r[i]=rand()/(RAND_MAX+1.0);
   }
   DLibera(n);return(res);
}
/*C*/


