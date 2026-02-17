/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_algorithm_Legendre_all3();
D*_algorithm_Legendre3();
D*_error1();
D*_double1();
D*_sqrt1();
D*_fabs1();


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);F(a0);F(a1);F(a2);}
D*_algorithm_Legendre3(a0,a1,a2)D*a0,*a1,*a2;{
static D *nulo;D*v[1];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
static_count+=0;
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_algorithm_Legendre_all3(DLink(a0),DLink(a1),DLink(a2))));
if(DRun){D*r;
r=SacaElemento(V(0),GetSize(V(0)));
FREE_LOCALS;return(r);}
if(!DRun)DError("algorithm_Legendre");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<6;i++)F(v[i]);F(a0);F(a1);F(a2);}
D*_algorithm_Legendre_all3(a0,a1,a2)D*a0,*a1,*a2;{
static D *nulo;D*v[6];static D*c[5];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("m should be less or equal than l");
c[1]=DInt(0);
c[2]=DText("m should be greather or equal 0");
c[3]=DInt(1);
c[4]=DInt(2);
static_count+=10;
ivez=0;}
{int i;for(i=0;i<6;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun&&DTest(Gt(DLink(a1),DLink(a0))))
F(_error1(C(0)));
if(DRun&&DTest(Gt(C(1),DLink(a1))))
F(_error1(C(2)));
F(DAsigna(&a2,_double1(DLink(a2))));
F(DAsigna(v+0,_double1(C(3))));
for(
F(DAsigna(v+1,C(3)));
DRun&&DTest(Ge(DLink(a1),V(1)));
F(DAsigna(v+1,Add(V(1),C(3)))))
F(DAsigna(v+0,Mul(V(0),Sub(C(3),Mul(C(4),V(1))))));
F(DAsigna(v+0,Mul(V(0),Pow(_sqrt1(_fabs1(Sub(C(3),Mul(DLink(a2),DLink(a2))))),DLink(a1)))));
F(DAsigna(v+2,DCreaLista1(V(0))));
for(
F(DAsigna(v+3,DLink(a1)));
DRun&&DTest(Gt(DLink(a0),V(3)));
F(DAsigna(v+3,Add(V(3),C(3)))))
{
F(DAsigna(v+4,SacaElemento(V(2),GetSize(V(2)))));
if(DRun&&DTest(Eq(V(3),DLink(a1))))
{
F(DInserta(V(2),Mul(Mul(Add(Mul(C(4),V(3)),C(3)),DLink(a2)),V(4))));
}
else
{
F(DAsigna(v+5,SacaElemento(V(2),Sub(GetSize(V(2)),C(3)))));
F(DInserta(V(2),Div(Sub(Mul(Mul(Add(Mul(C(4),V(3)),C(3)),DLink(a2)),V(4)),Mul(Add(V(3),DLink(a1)),V(5))),Add(Sub(V(3),DLink(a1)),C(3)))));
}
}
if(DRun){D*r;
r=V(2);
FREE_LOCALS;return(r);}
if(!DRun)DError("algorithm_Legendre_all");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


