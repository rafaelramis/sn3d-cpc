$==============================================================================
$$=algorithm_Sobol(d,n)
$$   r=algorithm_Sobol(d,n)
$$
$$   Generation of quasi-random sequences (also called sub-random)
$$   Implementation of the Sobol sequence algorithm from W.H.Press,
$$   S.A.Teukolsky, W.T.Vetterling, and B.F. Flannery, "Numerical
$$   Recipes in C", Cambridge University Press (1992), Sec 7.7, Pag. 309.
$$      d  - number of dimensions (integer from 1 to 6)
$$      n  - number of values (positive integer)
$$      r  - real array of size n*d (first d numbers correpond to d dimensions)
$$           with values between 0 and 1
$$   NOTE: Global variable Sobol_seed (character array of size 56) contains
$$   current seed
algorithm_Sobol(d,n)
{
   if(!?Sobol_numbers){
      Sobol_numbers=direction_numbers();
   }
   if(!?Sobol_seed){
      Sobol_seed=char((1...(6+1)*8)*0);
   }
   res=Sobol_sequence(d,n,Sobol_numbers,Sobol_seed);
   return(res);
}
local direction_numbers();
local Sobol_sequence(d,n,Sobol_numbers,Sobol_seed);
/*C*/
#include <stdio.h>
#include <stdlib.h>
#define MAXBIT 30   
#define MAXDIM 6 
static D *_direction_numbers0()   
{   
   D *_iv;
   int j,k,l;   
   unsigned long i,ipp;   
   unsigned long mdeg[MAXDIM] = {1,2,3,3,4,4}, ip[MAXDIM] = {0,1,1,2,1,4};   
   unsigned long iv[MAXDIM*MAXBIT]={   
   1,1,1,1,1,1,3,1,3,3,1,1,5,7,7,3,3,5,15,11,5,15,13,9};   
   if(!DRun) return(DCreaNulo());
   for(k=0;k<MAXDIM;k++) {   
      for(j=0;j<mdeg[k];j++) iv[j*MAXDIM+k] <<= (MAXBIT-j-1);   
      for(j=mdeg[k];j<MAXBIT;j++) {   
         ipp   = ip[k];   
         i     = iv[(j-mdeg[k])*MAXDIM+k];   
         i    ^= (i >> mdeg[k]);   
         for(l=mdeg[k]-1;l>=1;l--) {   
            if (ipp & 1) i ^= iv[(j-l)*MAXDIM+k];   
            ipp >>= 1;   
         }   
         iv[j*MAXDIM+k]=i;   
      }
   }   
   _iv=DCreaChar((MAXDIM*MAXBIT)*sizeof(unsigned long));
   for(j=0;j<MAXDIM*MAXBIT;j++) ((unsigned long *)(_iv->p.c))[j]=iv[j];
   return(_iv);
}
static void sequence(int n,float x[],unsigned long iv[],unsigned long ix[])   
{   
   int j,k;   
   unsigned long im;   
   float fac;   
   fac=1.0/(1L << MAXBIT);   
   im=ix[0]++;   
/* locate rigthmost zero bit: from 1 to MAXBIT */
   for (j=1;j<=MAXBIT;j++) {   
      if (!(im & 1)) break;   
      im >>= 1;   
   }   
/* reset values ? ix[0 ... MAXDIM] = 0 ? */
   if(j>MAXBIT){
      printf("error in sequence: j>MAXBIT\n");
      exit(1);
   }
   im=(j-1)*MAXDIM;   
/* apply mask to each component */
   for(k=0;k<n;k++){   
      ix[k+1] ^= iv[im+k];   
      x[k]=ix[k+1]*fac;   
   }   
}
static D *_Sobol_sequence4(D*n,D*m,D*a,D*b)
{
   int nn,mm,i;
   D *res;
   if(!DRun){
      DLibera(n);DLibera(a);return(b);
   }
   if(n->t!=D_TIPO_INT||m->t!=D_TIPO_INT||a->t!=D_TIPO_CHAR||
   b->t!=D_TIPO_CHAR){
      DError("Sobol_sequence: bad argument (type)");
      DLibera(n);DLibera(m),DLibera(a);return(b);
   }
   if(n->n!=1||m->n!=1||a->n!=MAXBIT*MAXDIM*8||b->n!=(MAXDIM+1)*8){
      DError("Sobol_sequence: bad argument (size)");
      DLibera(n);DLibera(m),DLibera(a);return(b);
   }
   nn       = n->p.i[0];
   mm       = m->p.i[0];
   if(nn<1||nn>MAXDIM||mm<0){
      DError("Sobol_sequence: bad argument (value)");
      DLibera(n);DLibera(m),DLibera(a);return(b);
   }
   res      = DCreaReal(nn*mm);
   for(i=0;i<mm;i++){
      sequence(nn,res->p.r+nn*i,(unsigned long *)(a->p.c),
              (unsigned long *)(b->p.c));
   }
   DLibera(a);DLibera(m),DLibera(b);DLibera(n);return(res);
}
/*C*/
$==============================================================================
