/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
static D*_module3();
D*_cos1();
D*_sin1();
D*_algorithm_Ylm4();
D*_sqrt1();
static D*_factorial1();
static D*_pi0();
D*_algorithm_Legendre3();
D*_atan1();
D*_double1();
D*_error1();
D*_round1();
D*_pos1();
D*_sum1();
D*_algorithm_Ylm_grid2();


#define FREE_LOCALS {int i;for(i=0;i<5;i++)F(v[i]);F(a0);F(a1);F(a2);F(a3);}
D*_algorithm_Ylm4(a0,a1,a2,a3)D*a0,*a1,*a2,*a3;{
static D *nulo;D*v[5];static D**g[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
static_count+=0;
g[0]=DGlobal("<r>");
g[1]=DGlobal("<i>");
g[2]=DGlobal("<o>");
ivez=0;}
{int i;for(i=0;i<5;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_module3(DLink(a0),DLink(a1),DLink(a2))));
F(DAsigna(v+1,Mul(DLink(a1),DLink(a3))));
F(DAsigna(v+2,Mul(V(0),_cos1(V(1)))));
F(DAsigna(v+3,Mul(V(0),_sin1(V(1)))));
F(DAsigna(v+4,DCreaLista3(DCreaLista2(G(0),G(1)),V(2),V(3))));
F(SetType(V(4),G(2)));
if(DRun){D*r;
r=V(4);
FREE_LOCALS;return(r);}
if(!DRun)DError("algorithm_Ylm");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);F(a0);F(a1);F(a2);}
static D*_module3(a0,a1,a2)D*a0,*a1,*a2;{
static D *nulo;D*v[2];static D*c[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(2);
c[1]=DInt(1);
c[2]=DInt(4);
static_count+=6;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_sqrt1(Div(Div(Div(Mul(Add(Mul(C(0),DLink(a0)),C(1)),_factorial1(Sub(DLink(a0),DLink(a1)))),_factorial1(Add(DLink(a0),DLink(a1)))),C(2)),_pi0()))));
F(DAsigna(v+1,Mul(V(0),_algorithm_Legendre3(DLink(a0),DLink(a1),_cos1(DLink(a2))))));
if(DRun){D*r;
r=V(1);
FREE_LOCALS;return(r);}
if(!DRun)DError("module");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {}
static D*_pi0(){
static D *nulo;static D*c[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(4);
static_count+=4;
ivez=0;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun){D*r;
r=Mul(_atan1(_double1(C(0))),C(1));
FREE_LOCALS;return(r);}
if(!DRun)DError("pi");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);F(a0);}
static D*_factorial1(a0)D*a0;{
static D *nulo;D*v[2];static D*c[1];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
static_count+=2;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_double1(C(0))));
for(
F(DAsigna(v+1,C(0)));
DRun&&DTest(Ge(DLink(a0),V(1)));
F(DAsigna(v+1,Add(V(1),C(0)))))
F(DAsigna(v+0,Mul(V(0),V(1))));
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("factorial");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<11;i++)F(v[i]);F(a0);F(a1);}
D*_algorithm_Ylm_grid2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[11];static D*c[5];static D**g[4];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(2);
c[1]=DInt(1);
c[2]=DText("ntheta should be even");
c[3]=DInt(3);
c[4]=DInt(4);
static_count+=10;
g[0]=DGlobal("<phi>");
g[1]=DGlobal("<theta>");
g[2]=DGlobal("<w>");
g[3]=DGlobal("<o>");
ivez=0;}
{int i;for(i=0;i<11;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun&&DTest(Eq(Mod(DLink(a1),C(0)),C(1))))
F(_error1(C(2)));
F(DAsigna(v+0,_pi0()));
F(DAsigna(v+1,Add(DLink(a0),C(1))));
F(DAsigna(v+2,Add(DLink(a1),C(1))));
F(DAsigna(v+3,To(C(1),Mul(V(1),V(2)))));
F(DAsigna(v+4,Add(Mod(Sub(V(3),C(1)),V(1)),C(1))));
F(DAsigna(v+5,Add(_round1(Div(Sub(V(3),V(4)),V(1))),C(1))));
F(DAsigna(v+6,Mul(Mul(Div(Sub(V(4),C(1)),Sub(V(1),C(1))),C(0)),V(0))));
F(DAsigna(v+7,Mul(Div(Sub(V(5),C(1)),Sub(V(2),C(1))),V(0))));
F(DAsigna(v+8,Div(Mul(Sub(C(0),Mod(V(5),C(0))),C(0)),C(3))));
F(DAsigna(v+9,_pos1(Or(Eq(V(4),C(1)),Eq(V(4),V(1))))));
F(Reinserta(V(8),V(9),Div(Extrae(V(8),V(9)),C(0))));
F(DAsigna(v+8,Mul(V(8),_sin1(V(7)))));
F(DAsigna(v+8,Div(Mul(Mul(C(4),V(0)),V(8)),_sum1(V(8)))));
F(DAsigna(v+10,DCreaLista4(DCreaLista3(G(0),G(1),G(2)),V(6),V(7),V(8))));
F(SetType(V(10),G(3)));
if(DRun){D*r;
r=V(10);
FREE_LOCALS;return(r);}
if(!DRun)DError("algorithm_Ylm_grid");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


