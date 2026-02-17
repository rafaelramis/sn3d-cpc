/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
static D*_verify4();
D*_error1();
D*_max1();
D*_min1();
static D*_transport9();
D*_R26_transport9();
D*_double1();
D*_encode2();


#define FREE_LOCALS {int i;for(i=0;i<4;i++)F(v[i]);F(a0);F(a1);F(a2);F(a3);F(a4);F(a5);F(a6);F(a7);F(a8);}
D*_R26_transport9(a0,a1,a2,a3,a4,a5,a6,a7,a8)D*a0,*a1,*a2,*a3,*a4,*a5,*a6,*a7,*a8;{
static D *nulo;D*v[4];static D*c[18];static D**g[11];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("areac");
c[1]=DInt(4);
c[2]=DText("cn");
c[3]=DText("control");
c[4]=DText("ct");
c[5]=DText("f");
c[6]=DText("int");
c[7]=DInt(3);
c[8]=DText("order");
c[9]=DText("tn");
c[10]=DText("volambda");
c[11]=DInt(1);
c[12]=DInt(2);
c[13]=DText("bad mode");
c[14]=DText("bad indices in 'order'");
c[15]=DText("bad indices in 'cn'");
c[16]=DText("bad indices in 'tn'");
c[17]=DText("bad indices in 'ct'");
static_count+=36;
g[0]=DGlobal("<double>");
g[1]=DGlobal("<int>");
g[2]=DGlobal("TESTINDICES");
g[3]=DGlobal("<a>");
g[4]=DGlobal("<psi1>");
g[5]=DGlobal("<psi2>");
g[6]=DGlobal("<psi3>");
g[7]=DGlobal("<psi4>");
g[8]=DGlobal("<psi5>");
g[9]=DGlobal("<sigma0>");
g[10]=DGlobal("<o>");
ivez=0;}
{int i;for(i=0;i<4;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Div(_verify4(DLink(a0),C(0),G(0),nulo),C(1))));
F(_verify4(DLink(a1),C(2),G(1),Mul(C(1),V(0))));
F(_verify4(DLink(a2),C(3),G(1),C(1)));
F(_verify4(DLink(a3),C(4),G(1),Mul(C(1),V(0))));
F(DAsigna(v+1,_verify4(DLink(a4),C(5),G(0),nulo)));
F(DAsigna(v+2,Div(_verify4(DLink(a5),C(6),G(0),nulo),C(7))));
F(_verify4(DLink(a6),C(8),G(1),nulo));
F(_verify4(DLink(a7),C(9),G(1),Mul(C(7),V(2))));
F(_verify4(DLink(a8),C(10),G(0),V(0)));
if(DRun&&DTest(Or(Gt(C(11),Extrae(DLink(a2),C(11))),Gt(Extrae(DLink(a2),C(11)),C(12)))))
{
F(_error1(C(13)));
}
if(DRun&&DTest(G(2)))
{
if(DRun&&DTest(Or(Gt(_max1(DLink(a6)),V(0)),Gt(C(11),_min1(DLink(a6))))))
{
F(_error1(C(14)));
}
if(DRun&&DTest(Or(Gt(_max1(DLink(a1)),V(1)),Gt(C(11),_min1(DLink(a1))))))
{
F(_error1(C(15)));
}
if(DRun&&DTest(Or(Gt(_max1(DLink(a7)),V(1)),Gt(C(11),_min1(DLink(a7))))))
{
F(_error1(C(16)));
}
if(DRun&&DTest(Or(Gt(_max1(DLink(a3)),V(2)),Gt(C(11),_min1(DLink(a3))))))
{
F(_error1(C(17)));
}
}
if(DRun&&DTest(C(11)))
{
F(DAsigna(v+3,_transport9(DLink(a0),DLink(a1),DLink(a2),DLink(a3),DLink(a4),DLink(a5),DLink(a6),DLink(a7),DLink(a8))));
}
if(DRun&&DTest(Extrae(DLink(a2),C(1))))
{
F(DAsigna(v+3,Cat(DCreaLista1(DCreaLista7(G(3),G(4),G(5),G(6),G(7),G(8),G(9))),V(3))));
F(SetType(V(3),G(10)));
}
if(DRun){D*r;
r=V(3);
FREE_LOCALS;return(r);}
if(!DRun)DError("R26_transport");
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
 this 'macro' implements radiation transfer in a sub-cell
 (output intensities as function of input intensities)
------------------------------------------------*/

#define transfer(i1d,i2d,i3d,ff1,ff2,ff3,i1s,i2s,i3s)            \
   i1d = ff1 + sigma1 + psi1 * i1s + psi2 * (i2s +        i3s);  \
   i2d = ff2 + sigma2 + psi3 * i1s + psi4 *  i2s + psi5 * i3s ;  \
   i3d = ff3 + sigma2 + psi3 * i1s + psi5 *  i2s + psi4 * i3s ;

/*------------------------------------------------
 entry point                                                               
------------------------------------------------*/

D* _transport9(D *_areac, D *_cn, D *_control, D *_ct, D *_f, D *_int, 
               D *_order, D *_tn, D *_volambda){

/*------------------------------------------------
 definition of local variables 
------------------------------------------------*/

    D *res;                                /* return variable */
    int mode, limiter, print, debug;       /* integer flags */
    int i, j, k;                           /* loop indices */
    double dummy;                          /* auxiliar */
    int cell, *order, norder;              /* cell index, process sequence */
    int (*tn)[3], (*ct)[4], (*cn)[4];      /* connectivities */
    double (*areac)[4], *I, *volambda, *f; /* pointers to variables */

/*------------------------------------------------
 initialization of local variables from arguments.
 in some cases, the pointer are adjusted so that 
 index=1 points to the beginning of the array
------------------------------------------------*/

    mode     = _control->p.i[0];
    limiter  = _control->p.i[1];
    print    = _control->p.i[2];
    debug    = _control->p.i[3];
    norder   = _order->n;
    order    = _order->p.i;
    cn       = (int(*)[4])    (_cn->p.i - 4);
    ct       = (int(*)[4])    (_ct->p.i - 4);
    tn       = (int(*)[3])    (_tn->p.i - 3);
    areac    = (double(*)[4]) (_areac->p.d - 4);
    I        =                (_int->p.d - 1);
    volambda = (double*)      (_volambda->p.d - 1);
    f        = (double*)      (_f->p.d - 1);
    res      = DCreaNulo();

#if DEBUG 
    if(print){
        printf("enter transport()\n");
        printf("   mode    = %d\n",mode);
        printf("   limiter = %d\n",limiter);
    }
#endif 

/*------------------------------------------------
 structure returned on request
------------------------------------------------*/

#if DEBUG 
   if(debug){
            DLibera(res);
      res = DCreaLista();
            DInserta(res,DCreaDouble(norder));
            DInserta(res,DCreaDouble(norder));
            DInserta(res,DCreaDouble(norder));
            DInserta(res,DCreaDouble(norder));
            DInserta(res,DCreaDouble(norder));
            DInserta(res,DCreaDouble(norder));
            DInserta(res,DCreaDouble(norder));
   }
#endif

/*------------------------------------------------
 main loop, process cells in the specified order
------------------------------------------------*/

    for(i = 0 ; i < norder ; i++){

/*------------------------------------------------
 local variables for the current cell 
------------------------------------------------*/

        int type;               /* 1, 2, or 3, the number of input faces */
        double a1, a2, a3, a4;  /* projected areas of faces (relative vals.) */
        double A;               /* projected cell area */
        int i1, i2, i3, i4;     /* indices of the cell nodes (1 to np) */
        int i12, i13, i14,      /* indices of the intensities (1 to 3 * nt)*/
            i21, i23, i24,
            i31, i32, i34,
            i41, i42, i43;
        double F1, F2, F3, F4,  /* source function at nodes */
               Fa, Fb;          /* source function at points 'a' and 'b' */
        int cface[4];           /* indices of faces */
        double a, psi1, psi2,   /* coefficients */
               psi3, psi4, psi5,
               sigma0, sigma1,
               sigma2;

/*------------------------------------------------
 next cell to be processed
------------------------------------------------*/

        cell                     = order[i];

#if DEBUG
        if(print)printf("   cell %d\n",cell);
#endif

/*------------------------------------------------
projected areas of cell faces are stored in array carea[4]
global indices of interfaces are stored in array cface[4]
global indices of nodes are stored in array cnode[4]
the 'type' of the cell is the number of input faces (negative area)
the above arrays are sorted with input faces in the first 'type' positions
evaluate i1, i2, i3, i4, a1, a2, a3, a4, and A
------------------------------------------------*/

        { 
            int last=3, cnode[4];
            double carea[4];
            A     = 0;        
            type  = 0;
            for(j = 0; j < 4 ; j++){    /* loop on cell faces */

#if DEBUG
                if(print){
                    printf("      face=%d node=%d area=%g\n",
                    ct[cell][j], cn[cell][j], areac[cell][j]);
                }
#endif

                if((dummy = areac[cell][j]) < 0){    /* input face */
                    carea[type] = -dummy;
                    cnode[type] = cn[cell][j];
                    cface[type] = ct[cell][j];
                    type++;
                }
                else{                                /* output face */
                    carea[last] = dummy;
                    cnode[last] = cn[cell][j];
                    cface[last] = ct[cell][j];
                    A          += dummy;
                    last--;
                } 
            }
            i1    = cnode[0];      /* put nodes in scalar variables */
            i2    = cnode[1];
            i3    = cnode[2];
            i4    = cnode[3];
            a1    = carea[0] / A;  /* put relative areas in scalar variables */
            a2    = carea[1] / A;
            a3    = carea[2] / A;
            a4    = carea[3] / A;

#if DEBUG
            if(print){
                printf("      cell type  = %d\n", type);
                printf("      nodes = %d %d %d %d\n", i1, i2, i3, i4);
                printf("      faces = %d %d %d %d\n",
                              cface[0], cface[1], cface[2], cface[3]);
                printf("      areas = %g %g %g %g\n", a1, a2, a3, a4);
            }
#endif

            if(type == 0 || type >= 4){
                DError("_transport9: bad cell type");
                printf("[cell = %d  type = %d]\n", cell, type);
                DLibera(_areac); DLibera(_cn);  DLibera(_control); DLibera(_ct);
                DLibera(_f);     DLibera(_int); DLibera(_order);   DLibera(_tn);
                DLibera(_volambda); 
                return(res);
            }

/*------------------------------------------------
 determine indices i12, i13, i14, i21, ...
 for each face, set a, b, and c to the indices of its nodes.
 assign 0/1/2 to the lowest/medium/highest values of the set {a,b,c}
------------------------------------------------*/

            for(j = 0 ; j < 4 ; j++){
                int a, c, b;
                switch(j){
                    case 0: a = i2 ; b = i3 ; c = i4 ; break;
                    case 1: a = i1 ; b = i3 ; c = i4 ; break;
                    case 2: a = i1 ; b = i2 ; c = i4 ; break;
                    case 3: a = i1 ; b = i2 ; c = i3 ; break;
                }
                if(a < b){ if(a < c){ if(b < c){a = 0 ; b = 1 ; c = 2 ;}
                                      else     {a = 0 ; c = 1 ; b = 2 ;}}
                           else                {c = 0 ; a = 1 ; b = 2 ;}}
                else{      if(a > c){ if(b < c){b = 0 ; c = 1 ; a = 2 ;}
                                      else     {c = 0 ; b = 1 ; a = 2 ;}}
                           else                {b = 0 ; a = 1 ; c = 2 ;}}
                dummy  = cface[j] * 3 - 2;
                a     += dummy;
                b     += dummy;
                c     += dummy;
                switch(j){
                    case 0:  i12 = a ; i13 = b ; i14 = c ; break;
                    case 1:  i21 = a ; i23 = b ; i24 = c ; break;
                    case 2:  i31 = a ; i32 = b ; i34 = c ; break;
                    case 3:  i41 = a ; i42 = b ; i43 = c ; break;
                } 
            } 

#if DEBUG
            if(print){
                printf("      i12=%d i13=%d i14=%d\n", i12, i13, i14);
                printf("      i21=%d i23=%d i24=%d\n", i21, i23, i24);
                printf("      i31=%d i32=%d i34=%d\n", i31, i32, i34);
                printf("      i41=%d i42=%d i43=%d\n", i41, i42, i43);
            }
#endif

        }

/*------------------------------------------------
 compute sources at nodes and at cell central axis a-b
------------------------------------------------*/

        F1 = f[i1];
        F2 = f[i2];
        F3 = f[i3];
        F4 = f[i4];
        switch(type){
           case 1: Fa = a2 * F2 + a3 * F3 + a4 * F4; 
                   Fb = F1; break;
           case 2: Fa = a3 * F3 + a4 * F4;       
                   Fb = a1 * F1 + a2 * F2; break;
           case 3: Fa = F4;
                   Fb = a1 * F1 + a2 * F2 + a3 * F3; break;
        }

#if DEBUG
        if(print){
            printf("      F1=%g F2=%g F3=%g F4=%g\n",F1,F2,F3,F4);
            printf("      Fa=%g Fb=%g\n",Fa,Fb);
        }
#endif 

/*------------------------------------------------
 compute coefficients
------------------------------------------------*/

        {
            double Ipp1, Ipp2, Ipp3;
            a = 3 * volambda[cell] / A;

#if DEBUG
            if(print){
                printf("      a      = %20.16f\n", a);
            }
#endif

            if(a > 0.1){
                Ipp1 =  2 * (1 - (1 - exp(-a)) / a) / a - 1;
                Ipp2 = -3 * Ipp1 / a - 1;
                Ipp3 = -4 * Ipp2 / a - 1;

#if DEBUG
                if(print){
                    printf("      use exponentials to compute values\n");
                    printf("      Ipp1   = %20.16f\n", Ipp1);
                    printf("      Ipp2   = %20.16f\n", Ipp2);
                    printf("      Ipp3   = %20.16f\n", Ipp3);
                }
#endif

            }
            else{
                Ipp3 = -a / 5 * (1 - a / 6 * (1 - a / 7 * 
                       (1 - a / 8 * (1 - a / 9 * (1 - a / 10)))));
                Ipp2 = -a / 4 * (1 + Ipp3);
                Ipp1 = -a / 3 * (1 + Ipp2);

#if DEBUG
                if(print){
                    printf("      use power series to compute values\n");
                    printf("      Ipp1   = %20.16f\n", Ipp1);
                    printf("      Ipp2   = %20.16f\n", Ipp2);
                    printf("      Ipp3   = %20.16f\n", Ipp3);
                }
#endif

            }
            psi5   = Ipp3 - Ipp2;
            psi4   = 1 + Ipp3 + psi5;
            psi2   = -3 * psi5;
            psi3   = 3 * (Ipp2 - Ipp1 - psi5);
            psi1   = 1 + 9 * Ipp1 - 14 * Ipp2 + 6 * Ipp3;
            sigma0 = 2 * Ipp3 - 3 * Ipp2 - 1;
            sigma1 = (Fb - Fa) * sigma0;
            sigma2 = (Fa - Fb) * psi5;

#if DEBUG
            if(print){
                printf("      psi1   = %20.16g\n", psi1);
                printf("      psi2   = %20.16g\n", psi2);
                printf("      psi3   = %20.16g\n", psi3);
                printf("      psi4   = %20.16g\n", psi4);
                printf("      psi5   = %20.16g\n", psi5);
                printf("      sigma1 = %20.16g\n", sigma1);
                printf("      sigma2 = %20.16g\n", sigma2);
            }
            if(debug){
                res->p.l[0]->p.d[i] = a;
                res->p.l[1]->p.d[i] = psi1;
                res->p.l[2]->p.d[i] = psi2;
                res->p.l[3]->p.d[i] = psi3;
                res->p.l[4]->p.d[i] = psi4;
                res->p.l[5]->p.d[i] = psi5;
                res->p.l[6]->p.d[i] = sigma0;
            }
#endif

        }

/*------------------------------------------------
 process cells of type 1 (one input face)
------------------------------------------------*/

        if(type == 1){
            if(mode == 2){  /* standard mode */ 
                double I12, I13, I14, Ia;
                I12 = I[i12] - F2;
                I13 = I[i13] - F3;
                I14 = I[i14] - F4;
                Ia  = a2 * I12 + a3 * I13 + a4 * I14;
                transfer(I[i21], I[i23], I[i24], F1, F3, F4, Ia, I13, I14)
                transfer(I[i31], I[i32], I[i34], F1, F2, F4, Ia, I12, I14)
                transfer(I[i41], I[i42], I[i43], F1, F2, F3, Ia, I12, I13)
            }
            else{          /* low order + vacuum */
                double Ival;
                Ival   = (I[i12] + I[i13] + I[i14]) / 3;
                I[i21] = Ival;         
                I[i23] = Ival;         
                I[i24] = Ival;         
                I[i31] = Ival;        
                I[i32] = Ival;        
                I[i34] = Ival;        
                I[i41] = Ival;        
                I[i42] = Ival;        
                I[i43] = Ival;        
            }
        }

/*------------------------------------------------
 process cells of type 2 ( two input faces)
------------------------------------------------*/

        else if(type==2){
            if(mode == 2){  /* standard mode */ 
                double I12, I13, I14, I1a, I21, I23, I24, I2a;
                double I312, I314, I31b, I321, I324, I32b; 
                double I412, I413, I41b, I421, I423, I42b;
                double S1, S2, G;
                I12    = I[i12] - F2;
                I13    = I[i13] - F3;
                I14    = I[i14] - F4;
                I21    = I[i21] - F1;
                I23    = I[i23] - F3;
                I24    = I[i24] - F4;
                I1a    = I13 * a3 + I14 * a4;
                I2a    = I23 * a3 + I24 * a4;
                transfer(I31b, I312, I314, Fb, F2, F4, I1a, I12, I14) 
                transfer(I32b, I321, I324, Fb, F1, F4, I2a, I21, I24) 
                transfer(I41b, I412, I413, Fb, F2, F3, I1a, I12, I13) 
                transfer(I42b, I421, I423, Fb, F1, F3, I2a, I21, I23) 
                S1     = (I312 + I314 + I31b) * a1;
                S2     = (I321 + I324 + I32b) * a2;
                G      = a1 * I31b + a2 * I32b + S1 + S2;
                I[i31] = a2 * I321 + a1 * G - S1;
                I[i32] = a1 * I312 + a2 * G - S2;
                I[i34] = a2 * I324 + a1 * I314;
                S1     = (I412 + I413 + I41b) * a1;
                S2     = (I421 + I423 + I42b) * a2;
                G      = a1 * I41b + a2 * I42b + S1 + S2;
                I[i41] = a2 * I421 + a1 * G - S1;
                I[i42] = a1 * I412 + a2 * G - S2;
                I[i43] = a2 * I423 + a1 * I413;
            }
            else{          /* low order + vacuum */
                double Ival, Ival1, Ival2;
                Ival1  = (I[i12] + I[i13] + I[i14]) / 3;
                Ival2  = (I[i21] + I[i23] + I[i24]) / 3;
                Ival   = Ival1 * a1 + Ival2 * a2;
                I[i31] = Ival;
                I[i32] = Ival;
                I[i34] = Ival;
                I[i41] = Ival;
                I[i42] = Ival;
                I[i43] = Ival;
            }
        }

/*------------------------------------------------
 process cells of type 3 (three input faces) 
------------------------------------------------*/

        else if(type==3){
            if(mode == 2){  /* standard mode */ 
                double I1bi, I12i, I13i, I2bi, I21i, I23i, I3bi, I31i, I32i;
                double I1b, I12, I13, I2b, I21, I23, I3b, I31, I32;
                double S1, S2, S3, G;
                I1bi   = I[i14] - Fa;
                I12i   = I[i12] - F2;
                I13i   = I[i13] - F3;
                I2bi   = I[i24] - Fa;
                I21i   = I[i21] - F1;
                I23i   = I[i23] - F3;
                I3bi   = I[i34] - Fa;
                I31i   = I[i31] - F1;
                I32i   = I[i32] - F2;
                transfer(I1b, I12, I13, Fb, F2, F3, I1bi, I12i, I13i)
                transfer(I2b, I21, I23, Fb, F1, F3, I2bi, I21i, I23i)
                transfer(I3b, I31, I32, Fb, F1, F2, I3bi, I31i, I32i)
                S1     = a1 * (I1b + I12 + I13);
                S2     = a2 * (I2b + I21 + I23);
                S3     = a3 * (I3b + I31 + I32);
                G      = a1 * I1b + a2 * I2b + a3 * I3b + S1 + S2 + S3;
                I[i41] = a3 * I31 + a2 * I21 + a1 * G - S1;
                I[i42] = a1 * I12 + a3 * I32 + a2 * G - S2;
                I[i43] = a2 * I23 + a1 * I13 + a3 * G - S3;
            }
            else{          /* low order + vacuum */
                double Ival, Ival1, Ival2, Ival3;
                Ival1  = (I[i12] + I[i13] + I[i14]) / 3;
                Ival2  = (I[i21] + I[i23] + I[i24]) / 3;
                Ival3  = (I[i31] + I[i32] + I[i34]) / 3;
                Ival   = Ival1 * a1 + Ival2 * a2 + Ival3 * a3;
                I[i41] = Ival;
                I[i42] = Ival;
                I[i43] = Ival;
            }
        }

/*------------------------------------------------
 apply flux limitation in each output face 
------------------------------------------------*/

        if(limiter){
            for(j = type ; j < 4 ; j++){
                int n1, n2, n3;
                double sum, sump=0, factor;
                n1  = cface[j] * 3 - 2;
                n2  = n1 + 1;
                n3  = n2 + 1;

#if DEBUG
                if(print){
                    printf("      output face %d\n", cface[j]);
                    printf("      I=%g %g %g\n", I[n1], I[n2], I[n3]);
                }
#endif

                sum = I[n1] + I[n2] + I[n3];
                if(I[n1] < 0) I[n1] = 0; else sump += I[n1];
                if(I[n2] < 0) I[n2] = 0; else sump += I[n2];
                if(I[n3] < 0) I[n3] = 0; else sump += I[n3];
                if(sump > sum && sump > 0){
                    factor = sum / sump;
                    I[n1] *= factor;
                    I[n2] *= factor;
                    I[n3] *= factor;
                }

#if DEBUG 
                if(print)printf("      I=%g %g %g\n", I[n1], I[n2], I[n3]);
#endif

            }
        }
    }

/*------------------------------------------------
 clean memory and return
------------------------------------------------*/

    DLibera(_areac); DLibera(_cn);  DLibera(_control); DLibera(_ct);   
    DLibera(_f);     DLibera(_int); DLibera(_order);   DLibera(_tn); 
    DLibera(_volambda); 

#if DEBUG
    if(print)printf("exit transport()\n");
#endif

    return(res);
}
/*C*/


