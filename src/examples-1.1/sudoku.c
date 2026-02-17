/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
static D*_show1();
D*_join1();
D*_pos1();
static D*_solve3();
D*_sudoku0();
D*_copy1();
D*_sum1();
D*_print1();
D*_p1();


#define FREE_LOCALS {int i;for(i=0;i<8;i++)F(v[i]);}
D*_sudoku0(){
static D *nulo;D*v[8];static D*c[26];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText(".6.9..5..");
c[1]=DText("........4");
c[2]=DText("1...6.23.");
c[3]=DText(".....59..");
c[4]=DText(".546.138.");
c[5]=DText("..73.....");
c[6]=DText(".71.3...2");
c[7]=DText("6........");
c[8]=DText("..3..6.1.");
c[9]=DText("");
c[10]=DInt(1);
c[11]=DText("123456789");
c[12]=DText(".");
c[13]=DInt(0);
c[14]=DInt(3);
c[15]=DInt(27);
c[16]=DInt(9);
c[17]=DInt(8);
c[18]=DInt(2);
c[19]=DInt(10);
c[20]=DInt(11);
c[21]=DInt(12);
c[22]=DInt(19);
c[23]=DInt(20);
c[24]=DInt(21);
c[25]=DInt(81);
static_count+=52;
ivez=0;}
{int i;for(i=0;i<8;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(C(0),C(1)),C(2)),C(3)),C(4)),C(5)),C(6)),C(7)),C(8))));
F(DAsigna(v+1,C(9)));
for(
F(DAsigna(v+2,C(10)));
DRun&&DTest(Ge(GetSize(V(0)),V(2)));
F(DAsigna(v+2,Add(V(2),C(10)))))
F(DAsigna(v+1,Cat(V(1),Or(Eq(Extrae(V(0),V(2)),C(11)),Eq(Extrae(V(0),V(2)),C(12))))));
F(_show1(V(1)));
F(DAsigna(v+3,DCreaLista()));
for(
F(DAsigna(v+2,C(13)));
DRun&&DTest(Gt(C(14),V(2)));
F(DAsigna(v+2,Add(V(2),C(10)))))
for(
F(DAsigna(v+4,C(13)));
DRun&&DTest(Gt(C(14),V(4)));
F(DAsigna(v+4,Add(V(4),C(10)))))
{
F(DInserta(V(3),Add(Add(Mul(V(2),C(15)),Mul(V(4),C(16))),To(C(10),C(16)))));
F(DInserta(V(3),Add(Add(Add(Mul(V(2),C(14)),V(4)),C(10)),Mul(To(C(13),C(17)),C(16)))));
F(DInserta(V(3),Add(Add(Mul(V(2),C(15)),Mul(V(4),C(14))),Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(C(10),C(18)),C(14)),C(19)),C(20)),C(21)),C(22)),C(23)),C(24)))));
}
F(DAsigna(v+5,DCreaLista()));
for(
F(DAsigna(v+2,C(10)));
DRun&&DTest(Ge(C(25),V(2)));
F(DAsigna(v+2,Add(V(2),C(10)))))
F(DInserta(V(5),DCreaLista()));
for(
F(DAsigna(v+2,C(10)));
DRun&&DTest(Ge(GetSize(V(3)),V(2)));
F(DAsigna(v+2,Add(V(2),C(10)))))
{
F(DAsigna(v+6,SacaElemento(V(3),V(2))));
for(
F(DAsigna(v+4,C(10)));
DRun&&DTest(Ge(C(16),V(4)));
F(DAsigna(v+4,Add(V(4),C(10)))))
F(DInserta(SacaElemento(V(5),Extrae(V(6),V(4))),V(6)));
}
for(
F(DAsigna(v+2,C(10)));
DRun&&DTest(Ge(C(25),V(2)));
F(DAsigna(v+2,Add(V(2),C(10)))))
{
F(DAsigna(v+6,_join1(SacaElemento(V(5),V(2)))));
F(PoneElemento(V(5),V(2),Extrae(V(6),_pos1(Ne(V(6),V(2))))));
}
F(DAsigna(v+7,_solve3(V(1),V(3),V(5))));
for(
F(DAsigna(v+2,C(10)));
DRun&&DTest(Ge(GetSize(V(7)),V(2)));
F(DAsigna(v+2,Add(V(2),C(10)))))
F(_show1(SacaElemento(V(7),V(2))));
if(!DRun)DError("sudoku");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<9;i++)F(v[i]);F(a0);F(a1);F(a2);}
static D*_solve3(a0,a1,a2)D*a0,*a1,*a2;{
static D *nulo;D*v[9];static D*c[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(9);
c[2]=DInt(0);
static_count+=6;
ivez=0;}
{int i;for(i=0;i<9;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,To(C(0),C(1))));
while(DRun&&DTest(C(0)))
{
F(DAsigna(v+1,_copy1(DLink(a0))));
for(
F(DAsigna(v+2,C(0)));
DRun&&DTest(Ge(GetSize(DLink(a1)),V(2)));
F(DAsigna(v+2,Add(V(2),C(0)))))
{
F(DAsigna(v+3,Mul(Sub(SacaElemento(DLink(a1),V(2)),C(0)),C(1))));
for(
F(DAsigna(v+4,C(0)));
DRun&&DTest(Ge(C(1),V(4)));
F(DAsigna(v+4,Add(V(4),C(0)))))
if(DRun&&DTest(Eq(GetSize(DAsigna(v+5,_pos1(Extrae(DLink(a0),Add(V(3),V(4)))))),C(0))))
F(Reinserta(DLink(a0),Add(Extrae(V(3),V(5)),V(0)),Eq(V(0),V(4))));
}
for(
F(DAsigna(v+2,C(0)));
DRun&&DTest(Ge(Div(GetSize(DLink(a0)),C(1)),V(2)));
F(DAsigna(v+2,Add(V(2),C(0)))))
if(DRun&&DTest(Eq(GetSize(DAsigna(v+5,_pos1(Extrae(DLink(a0),Add(Sub(Mul(V(2),C(1)),C(1)),V(0)))))),C(0))))
F(Reinserta(DLink(a0),Add(Sub(Mul(SacaElemento(DLink(a2),V(2)),C(1)),C(1)),V(5)),C(2)));
if(DRun&&DTest(Eq(_sum1(Ne(V(1),DLink(a0))),C(2))))
break;
}
for(
F(DAsigna(v+2,C(2)));
DRun&&DTest(Gt(GetSize(DLink(a0)),V(2)));
F(DAsigna(v+2,Add(V(2),C(1)))))
{
F(DAsigna(v+6,GetSize(DAsigna(v+5,_pos1(Extrae(DLink(a0),Add(V(2),V(0))))))));
if(DRun&&DTest(Eq(V(6),C(2))))
if(DRun){D*r;
r=DCreaLista();
FREE_LOCALS;return(r);}
if(DRun&&DTest(Gt(V(6),C(0))))
{
F(DAsigna(v+7,DCreaLista()));
F(_show1(DLink(a0)));
for(
F(DAsigna(v+4,C(0)));
DRun&&DTest(Ge(GetSize(V(5)),V(4)));
F(DAsigna(v+4,Add(V(4),C(0)))))
{
F(DAsigna(v+8,_copy1(DLink(a0))));
F(Reinserta(V(8),Add(V(2),V(0)),Eq(V(0),Extrae(V(5),V(4)))));
F(DAsigna(v+7,Cat(V(7),_solve3(V(8),DLink(a1),DLink(a2)))));
}
if(DRun){D*r;
r=V(7);
FREE_LOCALS;return(r);}
}
}
if(DRun){D*r;
r=DCreaLista1(DLink(a0));
FREE_LOCALS;return(r);}
if(!DRun)DError("solve");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);F(a0);}
static D*_show1(a0)D*a0;{
static D *nulo;D*v[2];static D*c[8];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(81);
c[2]=DInt(1);
c[3]=DInt(9);
c[4]=DText("\n");
c[5]=DText("123456789");
c[6]=DText(".");
c[7]=DText("");
static_count+=16;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
for(
F(DAsigna(v+0,C(0)));
DRun&&DTest(Gt(C(1),V(0)));
F(DAsigna(v+0,Add(V(0),C(2)))))
{
if(DRun&&DTest(Eq(Mod(V(0),C(3)),C(0))))
F(_print1(C(4)));
F(DAsigna(v+1,_pos1(Extrae(DLink(a0),Add(Mul(V(0),C(3)),To(C(2),C(3)))))));
if(DRun&&DTest(Eq(GetSize(V(1)),C(2))))
F(_print1(Extrae(C(5),V(1))));
else
F(_print1(C(6)));
}
F(_p1(C(7)));
if(!DRun)DError("show");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


