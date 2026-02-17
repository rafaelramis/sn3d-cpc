$==============================================================================
$$=R26_SSI()
$$   t = R26_SSI(a, b, c, n, err)
$$
$$   Solve the non linear equation
$$
$$      a * t + b * t^n = c
$$
$$   using the Newton-Raphson method until the precision err is reached
$$   The coefficents must satisfy the conditions a >= 0, b >= 0, 
$$   a + b > 0, n > 1
$$   If c <= 0, t = 0 is returned 
$==============================================================================

R26_SSI(a, b, c, n, err){

$-------------------------------------------------
$ check argument type and size
$-------------------------------------------------

    n    = double(n);
    err  = double(err);
    td   = ?double(1);
    np   = #a;
    if(?a != td | ?b != td | ?c != td){
        error("bad argument type");
    }
    if(#b != np | #c != np | #n != 1 | #err != 1){
        error("bad argument size");
    }

$-------------------------------------------------
$ solve equation
$-------------------------------------------------

    if(1){
       t = ssi(a, b, c, n, err);
    }
    return(t);
}

$==============================================================================
$  C-Routine callable from r94
$==============================================================================

local ssi(a, b, c, n, err);

$-------------------------------------------------
$ this comment indicates the beginning of C-code
$-------------------------------------------------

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
