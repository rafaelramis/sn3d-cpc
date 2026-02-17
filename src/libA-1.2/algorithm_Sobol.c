/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
static D*_direction_numbers0();
D*_char1();
static D*_Sobol_sequence4();
D*_algorithm_Sobol2();


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);F(a0);F(a1);}
D*_algorithm_Sobol2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[1];static D*c[5];static D**g[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DReal( 1.);
c[1]=DInt(6);
c[2]=DInt(1);
c[3]=DInt(8);
c[4]=DInt(0);
static_count+=10;
g[0]=DGlobal("Sobol_numbers");
g[1]=DGlobal("Sobol_seed");
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun&&DTest(Neg(GetType(G(0)))))
{
F(DAsigna(g[0],_direction_numbers0()));
}
if(DRun&&DTest(Neg(GetType(G(1)))))
{
F(DAsigna(g[1],_char1(Mul(To(C(0),Mul(Add(C(1),C(2)),C(3))),C(4)))));
}
F(DAsigna(v+0,_Sobol_sequence4(DLink(a0),DLink(a1),G(0),G(1))));
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("algorithm_Sobol");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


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


