/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_double1();
D*_error1();
static D*_ssi5();
D*_R26_SSI5();


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);F(a0);F(a1);F(a2);F(a3);F(a4);}
D*_R26_SSI5(a0,a1,a2,a3,a4)D*a0,*a1,*a2,*a3,*a4;{
static D *nulo;D*v[3];static D*c[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DText("bad argument type");
c[2]=DText("bad argument size");
static_count+=6;
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(&a3,_double1(DLink(a3))));
F(DAsigna(&a4,_double1(DLink(a4))));
F(DAsigna(v+0,GetType(_double1(C(0)))));
F(DAsigna(v+1,GetSize(DLink(a0))));
if(DRun&&DTest(Or(Or(Ne(GetType(DLink(a0)),V(0)),Ne(GetType(DLink(a1)),V(0))),Ne(GetType(DLink(a2)),V(0)))))
{
F(_error1(C(1)));
}
if(DRun&&DTest(Or(Or(Or(Ne(GetSize(DLink(a1)),V(1)),Ne(GetSize(DLink(a2)),V(1))),Ne(GetSize(DLink(a3)),C(0))),Ne(GetSize(DLink(a4)),C(0)))))
{
F(_error1(C(2)));
}
if(DRun&&DTest(C(0)))
{
F(DAsigna(v+2,_ssi5(DLink(a0),DLink(a1),DLink(a2),DLink(a3),DLink(a4))));
}
if(DRun){D*r;
r=V(2);
FREE_LOCALS;return(r);}
if(!DRun)DError("R26_SSI");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/

/*------------------------------------------------
 standard C libraries 
------------------------------------------------*/

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/*------------------------------------------------
 entry point
------------------------------------------------*/

static D *_ssi5(D *_a, D *_b, D *_c, D *_n, D *_err) {

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

    D *res;
    int m, i, j, jmax = 0;
    double *a, *b, *c, *t, n, ninv, n1, err;

/*------------------------------------------------
 initialization of local variables from arguments
------------------------------------------------*/

    m    = _a->n;
    res  = DCreaDouble(m);
    a    = _a->p.d;
    b    = _b->p.d;
    c    = _c->p.d;
    n    = _n->p.d[0];
    n1   = n - 1;
    ninv = 1 / n;
    err  = _err->p.d[0];
    t    = res->p.d;

/*------------------------------------------------
 main loop 
------------------------------------------------*/

    for(i = 0 ; i < m ; i++){
        double A, B, B1, B2, C, T, T1, T2;
        C = c[i];

/*------------------------------------------------
 trivial case
------------------------------------------------*/

        if(C<=0){
           t[i]  = 0;
        }

/*------------------------------------------------
 non trivial case
------------------------------------------------*/

        else{
            A  = a[i];
            B  = b[i];
            if(B < 0) B = 0;
            B1 = n1 * B;
            B2 = n * B;
            T1 = A / C;
            T2 = pow(B / C, ninv);
            if(T1 > T2) T = 1 / T1; else T = 1 / T2; 

/*------------------------------------------------
 Newton-Raphson iteration loop  
------------------------------------------------*/

            for(j = 0 ; j < 20 ; j = j + 1){
                double aux, TNEW;
                aux  = pow(T, n1);
                TNEW = (B1 * aux * T + C) / (A + B2 * aux);
                if(T - TNEW <= err) break;
                T    = TNEW;
            }         

/*------------------------------------------------
 no convergence: display message 
------------------------------------------------*/

            if(j==20){
                printf("Failed iteration in routine ssi\n");
                printf("   A   = %22.14e\n", A);
                printf("   B   = %22.14e\n", B);
                printf("   C   = %22.14e\n", C);
                printf("   n   = %22.14e\n", n);
                printf("   err = %22.14e\n", err);
                printf("   j   = %d\n",      j);
                printf("   i   = %d\n",      i);
                exit(0);
            }

/*------------------------------------------------
 store root
------------------------------------------------*/

            if(j > jmax)jmax = j;
            t[i] = T; 
      }
   }

/*------------------------------------------------
 free memory and return
------------------------------------------------*/

   DLibera(_a); DLibera(_b); DLibera(_c); DLibera(_n); DLibera(_err);
   return(res);
}
/*C*/


