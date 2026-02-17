/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
static D*_state0();
D*_ceil1();
static D*_output2();
static D*_step3();
D*_R26_example0();
D*_encode2();
D*_sum1();
D*_print1();
D*_filewrite3();
D*_R26_topo2();
D*_algorithm_accumulate2();
D*_algorithm_struct0();
D*_algorithm_struct3();
D*_double1();
static D*_radia1();
D*_pos1();
D*_R26_SSI5();
D*_atan1();
D*_random1();
D*_sqrt1();
static D*_direction_pair2();
D*_R26_area2();
D*_algorithm_dot_product3();
D*_R26_areac3();
D*_R26_sortdep3();
D*_R26_order2();
D*_error1();
D*_R26_transport9();
D*_R26_deposition8();
D*_R26_derdepo8();


#define FREE_LOCALS {int i;for(i=0;i<6;i++)F(v[i]);}
D*_R26_example0(){
static D *nulo;D*v[6];static D*c[4];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(4);
c[2]=DReal( 0.1);
c[3]=DInt(2);
static_count+=8;
ivez=0;}
{int i;for(i=0;i<6;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_state0()));
F(DAsigna(v+1,C(0)));
F(DAsigna(v+2,C(1)));
F(DAsigna(v+3,C(2)));
F(DAsigna(v+4,_ceil1(Div(V(2),V(3)))));
F(_output2(V(0),Minus(C(0))));
for(
F(DAsigna(v+5,C(0)));
DRun&&DTest(Ge(V(4),V(5)));
F(DAsigna(v+5,Add(V(5),C(0)))))
{
F(DAsigna(v+0,_step3(V(0),V(3),V(1))));
F(_output2(V(0),Minus(C(3))));
}
if(!DRun)DError("R26_example");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);F(a0);F(a1);}
static D*_output2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[1];static D*c[3];static D**g[4];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("%7.4f ");
c[1]=DText("\n");
c[2]=DText("R26_example.out");
static_count+=6;
g[0]=DGlobal("<time>");
g[1]=DGlobal("<t>");
g[2]=DGlobal("<c>");
g[3]=DGlobal("<ge>");
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(_encode2(C(0),Cat(Cat(Cat(SacaItem(DLink(a0),G(0)),SacaItem(DLink(a0),G(1))),_sum1(Mul(SacaItem(DLink(a0),G(1)),SacaItem(DLink(a0),G(2))))),_sum1(SacaItem(DLink(a0),G(3))))),C(1))));
F(_print1(V(0)));
F(_filewrite3(C(2),DLink(a1),V(0)));
if(!DRun)DError("output");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<11;i++)F(v[i]);}
static D*_state0(){
static D *nulo;D*v[11];static D*c[9];static D**g[12];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(1);
c[2]=DInt(2);
c[3]=DInt(3);
c[4]=DInt(5);
c[5]=DInt(4);
c[6]=DInt(6);
c[7]=DReal( 0.1);
c[8]=DInt(10);
static_count+=18;
g[0]=DGlobal("<v>");
g[1]=DGlobal("<time>");
g[2]=DGlobal("<r>");
g[3]=DGlobal("<cn>");
g[4]=DGlobal("<ct>");
g[5]=DGlobal("<tn>");
g[6]=DGlobal("<tc>");
g[7]=DGlobal("<t>");
g[8]=DGlobal("<c>");
g[9]=DGlobal("<ge>");
g[10]=DGlobal("<volambda>");
g[11]=DGlobal("<depo>");
ivez=0;}
{int i;for(i=0;i<11;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(Cat(Cat(Cat(Cat(Cat(Cat(C(0),C(0)),C(0)),Cat(Cat(C(0),C(1)),C(0))),Cat(Cat(C(1),C(0)),C(0))),Cat(Cat(C(1),C(1)),C(0))),Cat(Cat(C(0),C(0)),C(1))),Cat(Cat(C(1),C(1)),C(1)))));
F(DAsigna(v+1,Cat(Cat(Cat(Cat(Cat(C(1),C(2)),C(3)),C(4)),Cat(Cat(Cat(C(2),C(5)),C(3)),C(6))),Cat(Cat(Cat(C(2),C(3)),C(4)),C(6)))));
F(DAsigna(v+2,_R26_topo2(V(0),V(1))));
F(DAsigna(v+3,Cat(Cat(Cat(Cat(Cat(C(1),C(1)),C(1)),C(0)),C(1)),C(0))));
F(DAsigna(v+4,_algorithm_accumulate2(V(1),SacaItem(V(2),G(0)))));
F(DAsigna(v+5,Cat(Cat(C(7),C(1)),C(8))));
F(DAsigna(v+6,Div(SacaItem(V(2),G(0)),V(5))));
F(DAsigna(v+7,Mul(V(3),C(0))));
F(DAsigna(v+8,Mul(V(3),C(0))));
F(Reinserta(V(8),C(1),C(5)));
F(DAsigna(v+9,C(0)));
F(DAsigna(v+10,_algorithm_struct0()));
F(_algorithm_struct3(V(10),G(1),_double1(V(9))));
F(_algorithm_struct3(V(10),G(2),_double1(V(0))));
F(_algorithm_struct3(V(10),G(3),SacaItem(V(2),G(3))));
F(_algorithm_struct3(V(10),G(4),SacaItem(V(2),G(4))));
F(_algorithm_struct3(V(10),G(5),SacaItem(V(2),G(5))));
F(_algorithm_struct3(V(10),G(6),SacaItem(V(2),G(6))));
F(_algorithm_struct3(V(10),G(7),_double1(V(3))));
F(_algorithm_struct3(V(10),G(8),_double1(V(4))));
F(_algorithm_struct3(V(10),G(9),_double1(V(7))));
F(_algorithm_struct3(V(10),G(10),_double1(V(6))));
F(_algorithm_struct3(V(10),G(11),_double1(V(8))));
if(DRun){D*r;
r=V(10);
FREE_LOCALS;return(r);}
if(!DRun)DError("state");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<16;i++)F(v[i]);F(a0);F(a1);F(a2);}
static D*_step3(a0,a1,a2)D*a0,*a1,*a2;{
static D *nulo;D*v[16];static D*c[5];static D**g[7];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DReal( 0.5);
c[2]=DReal( 1e-6);
c[3]=DInt(4);
c[4]=DInt(0);
static_count+=10;
g[0]=DGlobal("<q>");
g[1]=DGlobal("<dqdf>");
g[2]=DGlobal("<depo>");
g[3]=DGlobal("<t>");
g[4]=DGlobal("<c>");
g[5]=DGlobal("<ge>");
g[6]=DGlobal("<time>");
ivez=0;}
{int i;for(i=0;i<16;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_radia1(DLink(a0))));
F(DAsigna(v+1,SacaItem(V(0),G(0))));
F(DAsigna(v+2,SacaItem(V(0),G(1))));
F(DAsigna(v+1,Add(V(1),SacaItem(DLink(a0),G(2)))));
if(DRun&&DTest(Eq(DLink(a2),C(0))))
{
F(DAsigna(v+3,SacaItem(DLink(a0),G(3))));
F(DAsigna(v+4,SacaItem(DLink(a0),G(4))));
F(DAsigna(v+5,SacaItem(DLink(a0),G(5))));
F(DAsigna(v+6,C(0)));
F(DAsigna(v+7,C(1)));
F(DAsigna(v+8,C(2)));
F(DAsigna(v+9,Pow(V(3),C(3))));
F(Reinserta(V(9),_pos1(Gt(C(4),V(3))),C(4)));
F(DAsigna(v+10,V(4)));
F(DAsigna(v+11,Mul(Mul(Minus(V(6)),V(2)),DLink(a1))));
F(DAsigna(v+12,Add(Add(Mul(V(4),V(3)),Mul(Sub(V(1),Mul(Mul(V(6),V(2)),V(9))),DLink(a1))),Mul(V(7),V(5)))));
F(DAsigna(v+13,_R26_SSI5(V(10),V(11),V(12),DAsigna(v+14,C(3)),V(8))));
F(DAsigna(v+15,Sub(Add(V(5),Mul(V(1),DLink(a1))),Mul(V(4),Sub(V(13),V(3))))));
}
if(DRun&&DTest(Eq(DLink(a2),C(4))))
{
F(DAsigna(v+3,SacaItem(DLink(a0),G(3))));
F(DAsigna(v+4,SacaItem(DLink(a0),G(4))));
F(DAsigna(v+13,Add(V(3),Div(Mul(V(1),DLink(a1)),V(4)))));
F(DAsigna(v+15,C(4)));
}
F(PoneItem(DLink(a0),G(3),V(13)));
F(PoneItem(DLink(a0),G(5),V(15)));
F(PoneItem(DLink(a0),G(6),Add(SacaItem(DLink(a0),G(6)),DLink(a1))));
if(DRun){D*r;
r=DLink(a0);
FREE_LOCALS;return(r);}
if(!DRun)DError("step");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<12;i++)F(v[i]);F(a0);}
static D*_radia1(a0)D*a0;{
static D *nulo;D*v[12];static D*c[5];static D**g[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(4);
c[1]=DInt(1);
c[2]=DInt(10);
c[3]=DInt(0);
c[4]=DInt(2);
static_count+=10;
g[0]=DGlobal("<q>");
g[1]=DGlobal("<dqdf>");
ivez=0;}
{int i;for(i=0;i<12;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Mul(C(0),_atan1(_double1(C(1))))));
F(DAsigna(v+1,C(2)));
F(DAsigna(v+2,C(3)));
F(DAsigna(v+3,C(3)));
F(DAsigna(v+4,Div(Mul(C(0),V(0)),Mul(C(4),V(1)))));
for(
F(DAsigna(v+5,C(1)));
DRun&&DTest(Ge(V(1),V(5)));
F(DAsigna(v+5,Add(V(5),C(1)))))
{
while(DRun&&DTest(C(1)))
{
F(DAsigna(v+6,_random1(C(1))));
F(DAsigna(v+7,Sub(Mul(C(4),_random1(C(1))),C(1))));
F(DAsigna(v+8,Sub(Mul(C(4),_random1(C(1))),C(1))));
F(DAsigna(v+9,_sqrt1(Add(Add(Pow(V(6),C(4)),Pow(V(7),C(4))),Pow(V(8),C(4))))));
if(DRun&&DTest(Gt(C(1),V(9))))
{
F(DAsigna(v+10,_double1(Div(Cat(Cat(V(6),V(7)),V(8)),V(9)))));
break;
}
}
F(DAsigna(v+11,_direction_pair2(DLink(a0),V(10))));
F(DAsigna(v+2,Add(V(2),Mul(SacaItem(V(11),G(0)),V(4)))));
F(DAsigna(v+3,Add(V(3),Mul(SacaItem(V(11),G(1)),V(4)))));
}
F(DAsigna(v+11,_algorithm_struct0()));
F(_algorithm_struct3(V(11),G(0),V(2)));
F(_algorithm_struct3(V(11),G(1),V(3)));
if(DRun){D*r;
r=V(11);
FREE_LOCALS;return(r);}
if(!DRun)DError("radia");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<15;i++)F(v[i]);F(a0);F(a1);}
static D*_direction_pair2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[15];static D*c[6];static D**g[12];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(3);
c[1]=DInt(0);
c[2]=DText("fail to obtain resolution order");
c[3]=DInt(1);
c[4]=DInt(4);
c[5]=DInt(2);
static_count+=12;
g[0]=DGlobal("<tn>");
g[1]=DGlobal("<r>");
g[2]=DGlobal("<ct>");
g[3]=DGlobal("<tc>");
g[4]=DGlobal("<volambda>");
g[5]=DGlobal("<flag>");
g[6]=DGlobal("<order>");
g[7]=DGlobal("<t>");
g[8]=DGlobal("<cn>");
g[9]=DGlobal("<md>");
g[10]=DGlobal("<q>");
g[11]=DGlobal("<dqdf>");
ivez=0;}
{int i;for(i=0;i<15;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_R26_area2(SacaItem(DLink(a0),G(0)),SacaItem(DLink(a0),G(1)))));
F(DAsigna(v+1,_algorithm_dot_product3(V(0),DLink(a1),C(0))));
F(DAsigna(v+2,_R26_areac3(V(1),SacaItem(DLink(a0),G(2)),SacaItem(DLink(a0),G(3)))));
F(DAsigna(v+3,GetSize(SacaItem(DLink(a0),G(4)))));
F(DAsigna(v+4,_R26_sortdep3(SacaItem(DLink(a0),G(3)),V(1),V(3))));
F(DAsigna(v+5,_R26_order2(V(4),nulo)));
if(DRun&&DTest(Ne(SacaItem(V(5),G(5)),C(1))))
{
F(_error1(C(2)));
}
F(DAsigna(v+6,SacaItem(V(5),G(6))));
F(DAsigna(v+7,Extrae(V(6),Sub(V(3),To(C(1),Sub(V(3),C(3)))))));
F(DAsigna(v+8,Pow(SacaItem(DLink(a0),G(7)),C(4))));
F(DAsigna(v+9,Mul(SacaItem(DLink(a0),G(7)),C(1))));
F(_R26_transport9(V(2),SacaItem(DLink(a0),G(8)),DAsigna(v+10,Cat(Cat(Cat(C(5),C(3)),C(1)),C(1))),SacaItem(DLink(a0),G(2)),V(8),DAsigna(v+11,_double1(Mul(SacaItem(DLink(a0),G(0)),C(1)))),V(6),SacaItem(DLink(a0),G(0)),SacaItem(DLink(a0),G(4))));
F(_R26_deposition8(V(2),SacaItem(DLink(a0),G(8)),DAsigna(v+10,Cat(C(1),C(1))),SacaItem(DLink(a0),G(2)),V(11),V(8),V(9),SacaItem(DLink(a0),G(4))));
F(_R26_transport9(Minus(V(2)),SacaItem(DLink(a0),G(8)),DAsigna(v+10,Cat(Cat(Cat(C(5),C(3)),C(1)),C(1))),SacaItem(DLink(a0),G(2)),V(8),DAsigna(v+11,_double1(Mul(SacaItem(DLink(a0),G(0)),C(1)))),V(7),SacaItem(DLink(a0),G(0)),SacaItem(DLink(a0),G(4))));
F(_R26_deposition8(Minus(V(2)),SacaItem(DLink(a0),G(8)),DAsigna(v+10,Cat(C(1),C(1))),SacaItem(DLink(a0),G(2)),V(11),V(8),V(9),SacaItem(DLink(a0),G(4))));
F(DAsigna(v+12,_R26_derdepo8(V(0),V(1),DAsigna(v+10,C(1)),SacaItem(DLink(a0),G(8)),SacaItem(DLink(a0),G(2)),DAsigna(v+13,GetSize(SacaItem(DLink(a0),G(7)))),SacaItem(DLink(a0),G(4)),SacaItem(DLink(a0),G(3)))));
F(DAsigna(v+14,SacaItem(V(12),G(9))));
F(DAsigna(v+5,_algorithm_struct0()));
F(_algorithm_struct3(V(5),G(10),V(9)));
F(_algorithm_struct3(V(5),G(11),V(14)));
if(DRun){D*r;
r=V(5);
FREE_LOCALS;return(r);}
if(!DRun)DError("direction_pair");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


