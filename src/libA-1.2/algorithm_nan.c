/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_algorithm_IEEE_nan1();


/*C*/
#include <stdio.h>
D *_algorithm_IEEE_nan1(D *vector)
{
   D *res;
   int i;
   if(!DRun)return(vector);
   if(vector->t==D_TIPO_REAL){
      unsigned char b4,b3,b2,b1;
      res = DCreaChar(vector->n);
      for(i=0;i<vector->n;i++){
         b4=((unsigned char *)(vector->p.r+i))[3];
         b3=((unsigned char *)(vector->p.r+i))[2];
         if(((b4&0b01111111)==0b01111111)&&((b3&0b10000000)==0b10000000)){
            res->p.c[i]=1;
         }
         else{
            res->p.c[i]=0;
         }
      }
      DLibera(vector);return(res);
   }
   else if(vector->t==D_TIPO_DOUBLE){
      unsigned char b8,b7,b6,b5,b4,b3,b2,b1;
      res = DCreaChar(vector->n);
      for(i=0;i<vector->n;i++){
         b8=((unsigned char *)(vector->p.d+i))[7];
         b7=((unsigned char *)(vector->p.d+i))[6];
         if(((b8&0b01111111)==0b01111111)&&((b7&0b11110000)==0b11110000)){
            res->p.c[i]=1;
         }
         else{
            res->p.c[i]=0;
         }
      }
      DLibera(vector);return(res);
   }
   else{
      DError("algorithm_IEEE_nan : bad argument");
      return(vector);
   }
}
/*C*/


