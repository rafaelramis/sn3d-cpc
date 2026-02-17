/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_sqrt1();
D*_p1();
D*_encode2();
D*_test_root0();
D*_atan1();
D*_double1();
D*_cos1();
static D*_integral2();
D*_sum1();
D*_sin1();
D*_test_integral0();
D*_cut_last1();
D*_cut_first1();
D*_acc1();
static D*_primes1();
D*_test_primes0();
D*_pos1();
static D*_pixmap4();
static D*_draw3();
D*_test_plot0();
D*_char1();
D*_ceil1();
static D*_init1();
static D*_plot1();
static D*_step2();
D*_sleep1();
D*_test_hydro0();
D*_copy1();
static D*_pass_global0();
D*_test_interface0();


#define FREE_LOCALS {int i;for(i=0;i<8;i++)F(v[i]);}
D*_test_root0(){
static D *nulo;D*v[8];static D*c[8];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(2);
c[1]=DInt(3);
c[2]=DInt(4);
c[3]=DInt(0);
c[4]=DText("r1=%g");
c[5]=DText("r2=%g");
c[6]=DText("real=%g");
c[7]=DText("imag=%g");
static_count+=16;
ivez=0;}
{int i;for(i=0;i<8;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,C(0)));
F(DAsigna(v+1,C(1)));
F(DAsigna(v+2,C(2)));
F(DAsigna(v+3,Sub(Mul(V(1),V(1)),Mul(Mul(C(2),V(0)),V(2)))));
if(DRun&&DTest(Gt(V(3),C(3))))
{
F(DAsigna(v+4,Div(Add(Minus(V(1)),_sqrt1(V(3))),Mul(C(0),V(0)))));
F(DAsigna(v+5,Div(Sub(Minus(V(1)),_sqrt1(V(3))),Mul(C(0),V(0)))));
F(_p1(_encode2(C(4),V(4))));
F(_p1(_encode2(C(5),V(5))));
}
else
{
F(DAsigna(v+6,Div(Minus(V(1)),Mul(C(0),V(0)))));
F(DAsigna(v+7,Div(_sqrt1(Minus(V(3))),Mul(C(0),V(0)))));
F(_p1(_encode2(C(6),V(6))));
F(_p1(_encode2(C(7),V(7))));
}
if(!DRun)DError("test_root");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<5;i++)F(v[i]);}
D*_test_integral0(){
static D *nulo;D*v[5];static D*c[6];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(2);
c[2]=DInt(16);
c[3]=DInt(0);
c[4]=DText("n=%8g ");
c[5]=DText("rms=%16e");
static_count+=12;
ivez=0;}
{int i;for(i=0;i<5;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
for(
F(DAsigna(v+0,C(0)));
DRun&&DTest(Ge(Pow(C(1),C(2)),V(0)));
F(DAsigna(v+0,Mul(V(0),C(1)))))
{
F(DAsigna(v+1,Mul(Mul(Div(To(C(3),V(0)),V(0)),_atan1(_double1(C(0)))),C(1))));
F(DAsigna(v+2,_cos1(V(1))));
F(DAsigna(v+3,_integral2(V(1),V(2))));
F(DAsigna(v+4,_sqrt1(Div(_sum1(Pow(Sub(V(3),_sin1(V(1))),C(1))),V(0)))));
F(_p1(Cat(_encode2(C(4),V(0)),_encode2(C(5),V(4)))));
}
if(!DRun)DError("test_integral");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<6;i++)F(v[i]);F(a0);F(a1);}
static D*_integral2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[6];static D*c[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(2);
c[1]=DInt(0);
static_count+=4;
ivez=0;}
{int i;for(i=0;i<6;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_cut_last1(DLink(a0))));
F(DAsigna(v+1,_cut_first1(DLink(a0))));
F(DAsigna(v+2,Sub(V(1),V(0))));
F(DAsigna(v+3,Div(Add(_cut_last1(DLink(a1)),_cut_first1(DLink(a1))),C(0))));
F(DAsigna(v+4,Mul(V(3),V(2))));
F(DAsigna(v+5,Cat(C(1),_acc1(V(4)))));
if(DRun){D*r;
r=V(5);
FREE_LOCALS;return(r);}
if(!DRun)DError("integral");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {}
D*_test_primes0(){
static D *nulo;static D*c[1];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1000);
static_count+=2;
ivez=0;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(_p1(_primes1(C(0))));
if(!DRun)DError("test_primes");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);F(a0);}
static D*_primes1(a0)D*a0;{
static D *nulo;D*v[2];static D*c[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DReal( 2.);
c[1]=DInt(1);
c[2]=DInt(2);
static_count+=6;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,To(C(0),DLink(a0))));
for(
F(DAsigna(v+1,C(1)));
DRun&&DTest(Gt(DLink(a0),Pow(Extrae(V(0),V(1)),C(2))));
F(DAsigna(v+1,Add(V(1),C(1)))))
F(DAsigna(v+0,Extrae(V(0),_pos1(Or(Mod(V(0),Extrae(V(0),V(1))),Eq(V(0),Extrae(V(0),V(1))))))));
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("primes");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);}
D*_test_plot0(){
static D *nulo;D*v[3];static D*c[13];static D**g[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(72);
c[1]=DInt(20);
c[2]=DText(" ");
c[3]=DText("-");
c[4]=DInt(2);
c[5]=DReal( 3.1415926);
c[6]=DInt(0);
c[7]=DInt(200);
c[8]=DReal( 0.0);
c[9]=DReal( 0.5);
c[10]=DText("S");
c[11]=DReal( 0.4);
c[12]=DText("C");
static_count+=26;
g[0]=DGlobal("<fore>");
g[1]=DGlobal("<a>");
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_pixmap4(C(0),C(1),C(2),C(3))));
F(DAsigna(v+1,Mul(C(4),C(5))));
F(DAsigna(v+2,Mul(Div(To(C(6),C(7)),C(7)),V(1))));
F(_draw3(V(0),Div(V(2),V(1)),Add(Mul(C(8),V(2)),C(9))));
F(PoneItem(V(0),G(0),C(10)));
F(_draw3(V(0),Div(V(2),V(1)),Add(Mul(C(11),_sin1(V(2))),C(9))));
F(PoneItem(V(0),G(0),C(12)));
F(_draw3(V(0),Div(V(2),V(1)),Add(Mul(C(11),_cos1(V(2))),C(9))));
F(_p1(SacaItem(V(0),G(1))));
if(!DRun)DError("test_plot");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);F(a0);F(a1);F(a2);F(a3);}
static D*_pixmap4(a0,a1,a2,a3)D*a0,*a1,*a2,*a3;{
static D *nulo;D*v[1];static D*c[4];static D**g[5];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(0);
c[2]=DReal( 1.);
c[3]=DText("\n");
static_count+=8;
g[0]=DGlobal("<a>");
g[1]=DGlobal("<nx>");
g[2]=DGlobal("<ny>");
g[3]=DGlobal("<fore>");
g[4]=DGlobal("<back>");
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_char1(Add(Mul(To(C(0),Add(Mul(DLink(a0),DLink(a1)),DLink(a1))),C(1)),DLink(a2)))));
F(Reinserta(V(0),Mul(To(C(2),DLink(a1)),Add(DLink(a0),C(0))),C(3)));
if(DRun){D*r;
r=DCreaLista6(DCreaLista5(G(0),G(1),G(2),G(3),G(4)),V(0),DLink(a0),DLink(a1),DLink(a3),DLink(a2));
FREE_LOCALS;return(r);}
if(!DRun)DError("pixmap");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<5;i++)F(v[i]);F(a0);F(a1);F(a2);}
static D*_draw3(a0,a1,a2)D*a0,*a1,*a2;{
static D *nulo;D*v[5];static D*c[1];static D**g[4];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
static_count+=2;
g[0]=DGlobal("<nx>");
g[1]=DGlobal("<ny>");
g[2]=DGlobal("<a>");
g[3]=DGlobal("<fore>");
ivez=0;}
{int i;for(i=0;i<5;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,SacaItem(DLink(a0),G(0))));
F(DAsigna(v+1,SacaItem(DLink(a0),G(1))));
F(DAsigna(v+2,_ceil1(Mul(DLink(a1),V(0)))));
F(DAsigna(v+3,_ceil1(Mul(DLink(a2),V(1)))));
F(DAsigna(v+4,_pos1(And(And(And(Ge(V(2),C(0)),Ge(V(0),V(2))),Ge(V(3),C(0))),Ge(V(1),V(3))))));
F(DAsigna(v+2,Extrae(V(2),V(4))));
F(DAsigna(v+3,Extrae(V(3),V(4))));
F(Reinserta(SacaItem(DLink(a0),G(2)),Add(Mul(Sub(V(1),V(3)),Add(V(0),C(0))),V(2)),SacaItem(DLink(a0),G(3))));
if(!DRun)DError("draw");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);}
D*_test_hydro0(){
static D *nulo;D*v[3];static D*c[5];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(20);
c[1]=DReal( 0.2);
c[2]=DInt(0);
c[3]=DInt(50);
c[4]=DReal( 0.05);
static_count+=10;
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_init1(C(0))));
F(DAsigna(v+1,C(1)));
for(
F(DAsigna(v+2,C(2)));
DRun&&DTest(Gt(C(3),V(2)));
F(DAsigna(v+2,Add(V(2),V(1)))))
{
F(_plot1(V(0)));
F(DAsigna(v+0,_step2(V(0),V(1))));
F(_sleep1(C(4)));
}
if(!DRun)DError("test_hydro");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);F(a0);}
static D*_init1(a0)D*a0;{
static D *nulo;D*v[1];static D*c[1];static D**g[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
static_count+=2;
g[0]=DGlobal("<time>");
g[1]=DGlobal("<x>");
g[2]=DGlobal("<v>");
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,DCreaLista1(DCreaLista3(G(0),G(1),G(2)))));
F(PoneItem(V(0),G(0),C(0)));
F(PoneItem(V(0),G(1),To(C(0),DLink(a0))));
F(PoneItem(V(0),G(2),Mul(To(C(0),DLink(a0)),C(0))));
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("init");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<4;i++)F(v[i]);F(a0);}
static D*_plot1(a0)D*a0;{
static D *nulo;D*v[4];static D*c[8];static D**g[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DReal( 0.5);
c[2]=DInt(60);
c[3]=DInt(22);
c[4]=DText(".");
c[5]=DText("X");
c[6]=DInt(100);
c[7]=DReal( 0.8);
static_count+=16;
g[0]=DGlobal("<x>");
g[1]=DGlobal("<a>");
ivez=0;}
{int i;for(i=0;i<4;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,SacaItem(DLink(a0),G(0))));
F(DAsigna(v+1,Div(C(0),Sub(_cut_first1(V(0)),_cut_last1(V(0))))));
F(DAsigna(v+2,Mul(C(1),Add(_cut_first1(V(0)),_cut_last1(V(0))))));
F(DAsigna(v+3,_pixmap4(C(2),C(3),C(4),C(5))));
F(_draw3(V(3),Div(V(2),C(6)),Mul(V(1),C(7))));
F(_p1(SacaItem(V(3),G(1))));
if(!DRun)DError("plot");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);F(a0);F(a1);}
static D*_step2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[3];static D*c[4];static D**g[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(5);
c[1]=DInt(3);
c[2]=DInt(0);
c[3]=DInt(1);
static_count+=8;
g[0]=DGlobal("<x>");
g[1]=DGlobal("<v>");
g[2]=DGlobal("<time>");
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_copy1(DLink(a0))));
F(PoneItem(V(0),G(0),Add(SacaItem(DLink(a0),G(0)),Mul(SacaItem(DLink(a0),G(1)),DLink(a1)))));
F(DAsigna(v+1,Sub(_cut_first1(SacaItem(V(0),G(0))),_cut_last1(SacaItem(V(0),G(0))))));
F(DAsigna(v+2,Pow(V(1),Div(Minus(C(0)),C(1)))));
F(PoneItem(V(0),G(1),Add(SacaItem(DLink(a0),G(1)),Mul(Sub(Cat(C(2),V(2)),Cat(V(2),C(2))),DLink(a1)))));
F(Reinserta(SacaItem(V(0),G(1)),C(3),C(2)));
F(PoneItem(V(0),G(2),Add(SacaItem(DLink(a0),G(2)),DLink(a1))));
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("step");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {}
D*_test_interface0(){
static D *nulo;static D*c[2];static D**g[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(10);
static_count+=4;
g[0]=DGlobal("MY_GLOBAL");
g[1]=DGlobal("<x>");
ivez=0;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(g[0],DCreaLista1(DCreaLista1(G(1)))));
F(PoneItem(G(0),G(1),_sqrt1(To(C(0),C(1)))));
F(_pass_global0());
if(!DRun)DError("test_interface");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/
#include <stdio.h>
static D *_pass_global0()
{
   D *x;
/* glo and tag are pointers to pointers to global values */
   static D **glo,**tag;
   static int ivez=1;
/* The first time the routine is called, define the pointers */
/* (type "static" means that they are remembered the next */
/* time the routine is called) */
   if(ivez){
      glo=DGlobal("MY_GLOBAL");
      tag=DGlobal("<x>");
      ivez=0;
   }
/* if something is wrong (an error occured outside this */
/* routine) return inmediatelly */
   if(!DRun){
      return(DCreaNulo());
   }
/* obtain MY_GLOBAL.x and convert to real */
   x=__get_member2(DLink(glo[0]),DLink(tag[0]));
   x=__real1(x);
/* this can be fail if, for example, the value is not set */
   if(DRun){
/*    this part of the code is the user's part: n is the  */
/*    number of elements and xx[i] is the i-th value      */
      int n,i; real *xx;
      n  = x->n;
      xx = x->p.r;
      for(i=0;i<n;i++) printf("%d %g\n",i,xx[i]);
   }
   DLibera(x);
   return(DCreaNulo());
}
/*C*/


