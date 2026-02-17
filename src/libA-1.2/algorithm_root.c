/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_error1();
D*_exec2();
D*_algorithm_root4();


#define FREE_LOCALS {int i;for(i=0;i<9;i++)F(v[i]);F(a0);F(a1);F(a2);F(a3);}
D*_algorithm_root4(a0,a1,a2,a3)D*a0,*a1,*a2,*a3;{
static D *nulo;D*v[9];static D*c[8];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("x2<=x1");
c[1]=DInt(1);
c[2]=DInt(0);
c[3]=DInt(200);
c[4]=DInt(2);
c[5]=DReal( 0.25);
c[6]=DReal( 2.0);
c[7]=DInt(3);
static_count+=16;
ivez=0;}
{int i;for(i=0;i<9;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun&&DTest(Ge(DLink(a0),DLink(a1))))
{
F(_error1(C(0)));
}
while(DRun&&DTest(C(1)))
{
F(DAsigna(v+0,_exec2(DLink(a2),DCreaLista2(DLink(a0),DLink(a3)))));
if(DRun&&DTest(Eq(V(0),C(2))))
if(DRun){D*r;
r=DLink(a0);
FREE_LOCALS;return(r);}
if(DRun&&DTest(Gt(C(2),V(0))))
break;
F(DAsigna(&a0,Sub(Add(DLink(a0),DLink(a0)),DLink(a1))));
}
while(DRun&&DTest(C(1)))
{
F(DAsigna(v+1,_exec2(DLink(a2),DCreaLista2(DLink(a1),DLink(a3)))));
if(DRun&&DTest(Eq(V(1),C(2))))
if(DRun){D*r;
r=DLink(a1);
FREE_LOCALS;return(r);}
if(DRun&&DTest(Gt(V(1),C(2))))
break;
F(DAsigna(&a1,Sub(Add(DLink(a1),DLink(a1)),DLink(a0))));
}
F(DAsigna(v+2,C(1)));
for(
F(DAsigna(v+3,C(1)));
DRun&&DTest(Gt(C(3),V(3)));
F(DAsigna(v+3,Add(V(3),C(1)))))
{
if(DRun&&DTest(Eq(V(2),C(1))))
{
F(DAsigna(v+4,Div(V(0),Sub(V(0),V(1)))));
F(DAsigna(v+5,Add(DLink(a0),Mul(Sub(DLink(a1),DLink(a0)),V(4)))));
F(DAsigna(v+2,C(4)));
}
else
if(DRun&&DTest(Eq(V(2),C(4))))
{
F(DAsigna(v+6,Div(V(0),Sub(V(0),V(1)))));
if(DRun&&DTest(Gt(C(5),V(6))))
{
F(DAsigna(v+5,Add(DLink(a0),Mul(Mul(C(4),Sub(DLink(a1),DLink(a0))),V(6)))));
}
else
{
F(DAsigna(v+7,Div(V(1),Sub(V(1),V(0)))));
if(DRun&&DTest(Gt(C(5),V(7))))
{
F(DAsigna(v+5,Add(DLink(a1),Mul(Mul(C(4),Sub(DLink(a0),DLink(a1))),V(7)))));
}
else
{
F(DAsigna(v+5,Div(Add(DLink(a0),DLink(a1)),C(6))));
}
}
F(DAsigna(v+2,C(7)));
}
else
{
F(DAsigna(v+5,Div(Add(DLink(a0),DLink(a1)),C(6))));
if(DRun&&DTest(Or(Eq(V(5),DLink(a0)),Eq(DLink(a1),V(5)))))
break;
F(DAsigna(v+2,C(1)));
}
if(DRun&&DTest(And(Ne(V(5),DLink(a0)),Ne(DLink(a1),V(5)))))
{
F(DAsigna(v+8,_exec2(DLink(a2),DCreaLista2(V(5),DLink(a3)))));
if(DRun&&DTest(Eq(V(8),C(2))))
break;
if(DRun&&DTest(Gt(V(8),C(2))))
{
F(DAsigna(&a1,V(5)));
F(DAsigna(v+1,V(8)));
}
else
{
F(DAsigna(&a0,V(5)));
F(DAsigna(v+0,V(8)));
}
}
}
if(DRun){D*r;
r=V(5);
FREE_LOCALS;return(r);}
if(!DRun)DError("algorithm_root");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


