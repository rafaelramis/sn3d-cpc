/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
static D*_verify4();
D*_max1();
D*_min1();
D*_error1();
static D*_derdepo8();
D*_R26_derdepo8();
D*_double1();
D*_encode2();


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);F(a0);F(a1);F(a2);F(a3);F(a4);F(a5);F(a6);F(a7);}
D*_R26_derdepo8(a0,a1,a2,a3,a4,a5,a6,a7)D*a0,*a1,*a2,*a3,*a4,*a5,*a6,*a7;{
static D *nulo;D*v[3];static D*c[15];static D**g[9];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("area");
c[1]=DInt(3);
c[2]=DText("areai");
c[3]=DText("control");
c[4]=DInt(1);
c[5]=DText("cn");
c[6]=DInt(4);
c[7]=DText("ct");
c[8]=DText("np");
c[9]=DText("volambda");
c[10]=DText("tc");
c[11]=DInt(2);
c[12]=DText("bad indices in 'cn'");
c[13]=DText("bad indices in 'ct'");
c[14]=DText("bad indices in 'tc'");
static_count+=30;
g[0]=DGlobal("<double>");
g[1]=DGlobal("<int>");
g[2]=DGlobal("TESTINDICES");
g[3]=DGlobal("<m>");
g[4]=DGlobal("<L>");
g[5]=DGlobal("<beta>");
g[6]=DGlobal("<gamma>");
g[7]=DGlobal("<md>");
g[8]=DGlobal("<o>");
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Div(_verify4(DLink(a0),C(0),G(0),nulo),C(1))));
F(_verify4(DLink(a1),C(2),G(0),V(0)));
F(_verify4(DLink(a2),C(3),G(1),C(4)));
F(DAsigna(v+1,Div(_verify4(DLink(a3),C(5),G(1),nulo),C(6))));
F(_verify4(DLink(a4),C(7),G(1),Mul(V(1),C(6))));
F(_verify4(DLink(a5),C(8),G(1),C(4)));
F(_verify4(DLink(a6),C(9),G(0),V(1)));
F(_verify4(DLink(a7),C(10),G(1),Mul(V(0),C(11))));
if(DRun&&DTest(G(2)))
{
if(DRun&&DTest(Or(Gt(_max1(DLink(a3)),DLink(a5)),Gt(C(4),_min1(DLink(a3))))))
{
F(_error1(C(12)));
}
if(DRun&&DTest(Or(Gt(_max1(DLink(a4)),V(0)),Gt(C(4),_min1(DLink(a4))))))
{
F(_error1(C(13)));
}
if(DRun&&DTest(Gt(_max1(DLink(a7)),V(1))))
{
F(_error1(C(14)));
}
}
if(DRun&&DTest(C(4)))
{
F(DAsigna(v+2,_derdepo8(DLink(a0),DLink(a1),DLink(a2),DLink(a3),DLink(a4),DLink(a5),DLink(a6),DLink(a7))));
F(DAsigna(v+2,Cat(DCreaLista1(DCreaLista5(G(3),G(4),G(5),G(6),G(7))),V(2))));
F(SetType(V(2),G(8)));
if(DRun){D*r;
r=V(2);
FREE_LOCALS;return(r);}
}
if(!DRun)DError("R26_derdepo");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {F(a0);F(a1);F(a2);F(a3);}
static D*_verify4(a0,a1,a2,a3)D*a0,*a1,*a2,*a3;{
static D *nulo;static D*c[7];static D**g[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DText("bad argument: '");
c[2]=DText("' not integer");
c[3]=DText("' not double");
c[4]=DText("' size ");
c[5]=DText("%g");
c[6]=DText(" not equal to ");
static_count+=14;
g[0]=DGlobal("<int>");
g[1]=DGlobal("<double>");
ivez=0;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun&&DTest(Eq(DLink(a2),G(0))))
{
if(DRun&&DTest(Ne(GetType(DLink(a0)),GetType(C(0)))))
F(_error1(Cat(Cat(C(1),DLink(a1)),C(2))));
}
else
if(DRun&&DTest(Eq(DLink(a2),G(1))))
{
if(DRun&&DTest(Ne(GetType(DLink(a0)),GetType(_double1(C(0))))))
F(_error1(Cat(Cat(C(1),DLink(a1)),C(3))));
}
if(DRun&&DTest(GetType(DLink(a3))))
{
if(DRun&&DTest(Ne(GetSize(DLink(a0)),DLink(a3))))
F(_error1(Cat(Cat(Cat(Cat(Cat(C(1),DLink(a1)),C(4)),_encode2(C(5),GetSize(DLink(a0)))),C(6)),_encode2(C(5),DLink(a3)))));
}
else
{
if(DRun){D*r;
r=GetSize(DLink(a0));
FREE_LOCALS;return(r);}
}
if(!DRun)DError("verify");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/

/*------------------------------------------------
 standard C libraries and a flag to allow debug messages
------------------------------------------------*/

#define DEBUG 1
#include <stdio.h>
#include <math.h>

/*------------------------------------------------
 entry point
------------------------------------------------*/

static D *_derdepo8(D *_area, D *_areai, D *_control, D *_cn, D *_ct, D *_np,
D *_volambda, D *_tc){

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

    D *res;                                   /* return variable */
    int print;                                /* print control */
    int i, j, k ;                             /* loop indices */
    double dummy;                             /* auxiliar */
    int cell;                                 /* cell index */
    int nc, np, (*cn)[4], (*ct)[4], (*tc)[2]; /* connectivities */
    double *volambda, *areai, (*area)[3];     /* pointers to variables */
    double *L, *beta, *gamma;                 /* pointers to variables */
    double *m, *md;                           /* matrix and its diagonal */

/*------------------------------------------------
 initialization of local variables from arguments.
 in some cases, the pointer are adjusted so that
 index=1 points to the beginning of the array
------------------------------------------------*/

    print    = _control->p.i[0];
    nc       = _volambda->n;
    np       = _np->p.i[0];
    cn       = (int(*)[4])    (_cn->p.i - 4);
    ct       = (int(*)[4])    (_ct->p.i - 4);
    tc       = (int(*)[2])    (_tc->p.i - 2);
    area     = (double(*)[3]) (_area->p.d - 3);
    areai    = _areai->p.d - 1;
    volambda = _volambda->p.d - 1;
    res      = DCreaLista();
               DInserta(res,DCreaDouble(nc*16));
               DInserta(res,DCreaDouble(nc));
               DInserta(res,DCreaDouble(nc));
               DInserta(res,DCreaDouble(nc));
               DInserta(res,DCreaDouble(np));
    m        = res->p.l[0]->p.d;
    L        = res->p.l[1]->p.d - 1;
    beta     = res->p.l[2]->p.d - 1;
    gamma    = res->p.l[3]->p.d - 1;
    md       = res->p.l[4]->p.d - 1;
    for(i = 1 ; i <= np ; i++) md[i] = 0;

#if DEBUG
    if(print)printf("enter derdepo()\n");
#endif

/*------------------------------------------------
 first loop on cells: compute coefficients
------------------------------------------------*/

    for(cell=1;cell<=nc;cell++){
        double AT=0;

#if DEBUG
        if(print){
            printf("   phase 1 - process cell = %d\n", cell);
            printf("      nodes: %d %d %d %d\n",
                   cn[cell][0], cn[cell][1], cn[cell][2], cn[cell][3]);
        }
#endif

        for(i = 0 ; i < 4 ; i++){
           int face;
           face  = ct[cell][i];
           if(tc[face][0] == cell) dummy =  areai[face];
           else                    dummy = -areai[face];
           if(dummy > 0) AT += dummy;

#if DEBUG
           if(print) printf("      A[%d] = %g\n", face, dummy);
#endif

        }
        L[cell]  = volambda[cell] / AT;
        if(L[cell] < 0.01){
           double l, z;
           l           = L[cell];
           z           = -l / 720 * (360 - l * (120 - l * (30 - l * (6 - l))));
           beta[cell]  = dummy = l * (1 + z);
           gamma[cell] = z + dummy;
        }
        else{
           double l, beta1;
           l             = L[cell];
           beta1         = exp(-l);
           beta[cell]    = dummy = 1 - beta1;
           gamma[cell]   = dummy / l - beta1;
        }

#if DEBUG
        if(print){
            printf("      AT     = %g\n", AT);
            printf("      L      = %g\n", L[cell]);
            printf("      beta   = %g\n", beta[cell]);
            printf("      gamma  = %g\n", gamma[cell]);
        }
#endif

    }

/*------------------------------------------------
 second loop on cells: the contribution to matrix 
------------------------------------------------*/

    for(cell = 1 ; cell <= nc ; cell++){
        double A[4], AT=0, AH[4], S=0, SA=0;

#if DEBUG
        if(print) printf("   phase 2 - process cell = %d\n",cell);
#endif

/*------------------------------------------------
 loop over cell faces
------------------------------------------------*/

        for(i = 0 ; i < 4 ; i++){      
            int face, next;
            face  = ct[cell][i];       /* cell face */

/*------------------------------------------------
 compute face signed area A[i]
------------------------------------------------*/

            if(tc[face][0] == cell) {
                dummy = A[i] = areai[face];
                next  = tc[face][1]; 
            }
            else{
                dummy = A[i] = -areai[face];
                next  = tc[face][0]; 
            }
            if(dummy>0) AT += dummy;   /* accumulate total area */


/*------------------------------------------------
 compute face effective area AH[i]
------------------------------------------------*/

            if(next>0){                /* a neighbor cell exists */
                AH[i] = A[i] * sqrt(beta[next]);
            }
            else if(next == 0){        /* boundary face (vacuum) */
                AH[i] = 0;
            }
            else{                      /* boundary face (mirror) */
                double AI0, AI1, AI2, factor, Ar=0;
                int facej;
                AI0     = area[face][0];
                AI1     = area[face][1];
                AI2     = area[face][2];
                factor  = 2 * areai[face] / (AI0 * AI0 + AI1 * AI1 + AI2 * AI2);
                AI0    *= factor;
                AI1    *= factor;
                AI2    *= factor;

#if DEBUG
                if(print)printf("      reflected cell on face %d\n",face);
#endif 

                for(j = 0 ; j < 4 ; j++){       /* loop on faces */
                    double Ap;
                    facej   = ct[cell][j];
                    Ap      = areai[facej];
                    Ap     -= AI0*area[facej][0];
                    Ap     -= AI1*area[facej][1];
                    Ap     -= AI2*area[facej][2];
                    if(tc[facej][0] != cell)Ap = -Ap;

#if DEBUG
                    if(print)printf("         reflected face %d = %g\n",
                                    facej, Ap);
#endif

                    if(Ap>0) Ar += Ap;
                }
                {
                    double l,z,beta;
                    l       = volambda[cell]/Ar;
                    if(l<0.01){
                        z    = -l / 720 * (360 - l * (120 - l * (30 - l 
                               * (6 - l))));
                        beta = l * (1 + z);
                    }
                    else{
                        beta = 1 - exp(-l);
                    }
                    AH[i] = sqrt(beta) * A[i];

#if DEBUG
                    if(print){
                        printf("         area of reflected cell = %g\n", Ar);
                        printf("         optical depth          = %g\n", l);
                        printf("         value of beta          = %g\n", beta);
                    }
#endif

                }
            }

#if DEBUG
            if(print){
                printf("      face %3d (from %3d to %3d) A=%12g AH=%12g\n",
                face, cell, next, A[i], AH[i]);
            }
#endif

/*------------------------------------------------
 accumulated values 
------------------------------------------------*/

            S    += AH[i];
            SA   += fabs(AH[i]);
        }

#if DEBUG
        if(print){
            printf("      S     = %g\n", S);
            printf("      SA    = %g\n", SA);
        }
#endif

/*------------------------------------------------
 Compose matrix for this cell
------------------------------------------------*/

        {
            double b, f1, alpha1, f2L, alpha2L;
            double b0, b1, b2, c0, c1, c2, B, C;
            double *matrix;
            matrix  = m + (cell - 1) * 16;
            b       = beta[cell];
            f1      = b;
            alpha1  = b;
            f2L     = gamma[cell];
            alpha2L = gamma[cell];
            b1      = b * alpha1 / 3; 
            b2      = f1 / 3;
            b0      = b2 * SA - AT * (b + b1) / 2;
            c1      = f2L / (AT * 9);
            c2      = b * alpha2L / (AT * 9);
            c0      = c1 * S;
            for(i = 0 ; i < 4 ; i++){
                B    = b0 + b1 * fabs(A[i]) - b2 * fabs(AH[i]);
                C    = c0 - c1 * AH[i] - c2 * A[i];
                for(j = 0 ; j < 4 ; j++){
                    matrix[j + 4*i]           = C * A[j];
                    if(i == j) matrix[5 * i] += B;
                }
                md[cn[cell][i]] += B + C * A[i];
            }

#if DEBUG
            if(print){
                for(i = 0 ; i < 4 ; i++){
                    printf("      [ ");
                    for(j = 0 ; j < 4 ; j++) printf("%12g ", matrix[i * 4 + j]);
                    printf(" ]\n");
                }
            }
#endif

      }
   }

/*------------------------------------------------
 clean memory and return
------------------------------------------------*/

#if DEBUG 
   if(print) printf("exit derdepo()\n");
#endif

   DLibera(_area); DLibera(_areai); DLibera(_control);  DLibera(_cn);   
   DLibera(_ct);   DLibera(_np);    DLibera(_volambda); DLibera(_tc);
   return(res);
}
/*C*/


