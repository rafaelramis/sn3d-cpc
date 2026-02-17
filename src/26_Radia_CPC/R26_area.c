/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
static D*_verify4();
static D*_area2();
D*_R26_area2();
D*_error1();
D*_double1();
D*_encode2();
D*_R26_areac3();


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);F(a0);F(a1);}
D*_R26_area2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[1];static D*c[3];static D**g[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("tn");
c[1]=DText("r");
c[2]=DInt(1);
static_count+=6;
g[0]=DGlobal("<int>");
g[1]=DGlobal("<double>");
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(_verify4(DLink(a0),C(0),G(0),nulo));
F(_verify4(DLink(a1),C(1),G(1),nulo));
if(DRun&&DTest(C(2)))
{
F(DAsigna(v+0,_area2(DLink(a0),DLink(a1))));
}
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("R26_area");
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
 entry point
------------------------------------------------*/

static D *_area2(D*_tn, D*_r){

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

    int i, nt, (*tn)[3];
    double (*r)[3], (*area)[3];
    D *_area;

/*------------------------------------------------
 initialization of local variables from arguments.
 in some cases, the pointer are adjusted so that
 index=1 points to the beginning of the array
------------------------------------------------*/

    nt    = (_tn->n) / 3;
    tn    = (int(*)[3])    (_tn->p.i   - 3);
    r     = (double(*)[3]) (_r->p.d    - 3);
    _area = DCreaDouble(3 * nt);
    area  = (double(*)[3]) (_area->p.d - 3);

/*------------------------------------------------
 main loop, process interfaces 
------------------------------------------------*/

    for(i = 1 ; i <= nt ; i++){
        int i1, i2, i3;
        double x1, x2, x3, y1, y2, y3, z1, z2, z3;
        i1         = tn[i][0];
        i2         = tn[i][1];
        i3         = tn[i][2];
        x1         = r[i1][0];
        y1         = r[i1][1];
        z1         = r[i1][2];
        x2         = r[i2][0] - x1;
        y2         = r[i2][1] - y1;
        z2         = r[i2][2] - z1;
        x3         = r[i3][0] - x1;
        y3         = r[i3][1] - y1;
        z3         = r[i3][2] - z1;
        area[i][0] = (y2 * z3 - y3 * z2) / 2;
        area[i][1] = (z2 * x3 - z3 * x2) / 2;
        area[i][2] = (x2 * y3 - x3 * y2) / 2;
    }

/*------------------------------------------------
 clean memory and return
------------------------------------------------*/

    DLibera(_tn); DLibera(_r); return(_area);
}

/*------------------------------------------------
 this comment indicates the end of C-code
------------------------------------------------*/

/*C*/


/*C*/

/*------------------------------------------------
 entry point
------------------------------------------------*/

D *_R26_areac3(D *areai, D *ct, D *tc) {

/*------------------------------------------------
 beginning of ChatGPT generated code
 (check type and size of argument)
------------------------------------------------*/

    // Create a new D object using DCreaNulo
    D *resultado = DCreaNulo();

    // Check if DRun is zero
    if (DRun == 0) {
        // Free memory associated with the arguments
        DLibera(areai);
        DLibera(ct);
        DLibera(tc);

        // Return the newly created result
        return resultado;
    }

    // Verify that the type of "areai" is D_TIPO_DOUBLE
    if (areai->t != D_TIPO_DOUBLE) {
        // Call DError with an explanatory message
        DError("The type of 'areai' is not D_TIPO_DOUBLE.");

        // Free memory associated with the arguments
        DLibera(areai);
        DLibera(ct);
        DLibera(tc);

        // Return the newly created result
        return resultado;
    }

    // Verify that the types of "ct" and "tc" are D_TIPO_INT
    if (ct->t != D_TIPO_INT) {
        // Call DError with an explanatory message
        DError("The type of 'ct' is not D_TIPO_INT.");

        // Free memory associated with the arguments
        DLibera(areai);
        DLibera(ct);
        DLibera(tc);

        // Return the newly created result
        return resultado;
    }

    if (tc->t != D_TIPO_INT) {
        // Call DError with an explanatory message
        DError("The type of 'tc' is not D_TIPO_INT.");

        // Free memory associated with the arguments
        DLibera(areai);
        DLibera(ct);
        DLibera(tc);

        // Return the newly created result
        return resultado;
    }

    // Check if 'tc->n' is twice the value of 'areai->n'
    if (tc->n != 2 * areai->n) {
        // Call DError with an explanatory message
        DError("The member 'n' of 'tc' is not double that of 'areai'.");

        // Free memory associated with the arguments
        DLibera(areai);
        DLibera(ct);
        DLibera(tc);

        // Return the newly created result
        return resultado;
    }

    // Redefine the result by calling DCreaDouble with 'n' of 'ct'
    resultado = DCreaDouble(ct->n);

/*------------------------------------------------
 end of ChatGPT generated code
------------------------------------------------*/

    {

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

        int n, i;
        double *areac, *areai_;

/*------------------------------------------------
 initialization of local variables from arguments
------------------------------------------------*/

        areac   = resultado->p.d;
        areai_  = areai->p.d;
        n       = ct->n;

/*------------------------------------------------
 main loop, process cells
------------------------------------------------*/

        for(i = 0 ; i < n ; i++){
           int cell,trgl;
           cell         = i / 4 + 1;
           trgl         = ct->p.i[i];
           if(tc->p.i[2 * trgl - 1] == cell) areac[i] = -areai_[trgl - 1];
           else                              areac[i] =  areai_[trgl - 1];
        }
    }
 
/*------------------------------------------------
 clean memory and return
------------------------------------------------*/

    DLibera(areai); DLibera(ct); DLibera(tc);
    return resultado;
}
/*C*/


