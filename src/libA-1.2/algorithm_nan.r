$==============================================================================
$$=algorithm_IEEE_nan()
$$   i=algorithm_IEEE_nan(v)
$$ 
$$   detect nan (not-a-number) values
$$      v is a real or double precision array of size n
$$      i is a byte (character) array of size n
$$          i[k] = 1 if v[i] is 'nan' or 'inf'
$$
$$   IEEE 754 standard 
$$      32 bits - exponent in positions from 23 to 30 (8 bits)
$$      64 bits - exponent in positions from 52 to 62 (11 bits)
$$   If all bits are one the number is nan, inf, or -inf
algorithm_IEEE_nan(vector);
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
$==============================================================================
