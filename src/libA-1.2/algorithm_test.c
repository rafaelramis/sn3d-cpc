/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_real1();
D*_double1();
D*_display1();
D*_lgraba2();
D*_carga1();
D*_lcarga1();
D*_test_lgraba0();
D*_algorithm_accumulate3();
D*_algorithm_accumulate2();
D*_test_algorithm_accumulate0();
D*_algorithm_interpola_lin1d4();
D*_test_algorithm_interpola_lin1d0();
D*_algorithm_interpola_lin2d5();
D*_test_algorithm_interpola_lin2d0();
D*_algorithm_srand1();
D*_algorithm_rand1();
D*_test_algorithm_random0();
D*_log1();
D*_sqrt1();
D*_algorithm_IEEE_nan1();
D*_test_algorithm_IEEE_nan0();
D*_algorithm_struct0();
D*_algorithm_struct3();
D*_atan1();
D*_test_algorithm_struct0();
D*_algorithm_root4();
D*_test_algorithm_root0();
static D*_f2();
D*_sin1();
D*_p1();
D*_encode2();
D*_copy1();
D*_algorithm_rk45();
D*_test_algorithm_rk40();
static D*_kepler3();
D*_algorithm_rk4double4();
D*_test_algorithm_rk4double0();
D*_algorithm_rk4loop8();
D*_test_algorithm_rk4loop0();
static D*_error2();
static D*_stop2();
D*_hypot2();
D*_random1();
D*_join1();
D*_algorithm_components2();
D*_algorithm_Jacobi1();
D*_sum1();
D*_test_algorithm_Jacobi0();
D*_algorithm_Sobol2();
D*_sgraba2();
D*_test_algorithm_Sobol0();
D*_algorithm_Legendre3();
D*_graba2();
D*_test_algorithm_Legendre0();
D*_algorithm_Ylm_grid2();
D*_algorithm_Ylm4();
D*_test_algorithm_Ylm0();
D*_algorithm_join_segments2();
D*_test_algorithm_join_segments0();
D*_algorithm_sort_multiple1();
D*_test_algorithm_sort_multiple0();
D*_algorithm_3D_sect_A2();
D*_test_algorithm_3D_sect_A0();
D*_algorithm_vector1();
D*_test_algorithm_vector0();
D*_test_algorithm_components0();
D*_algorithm_dot_product3();
D*_test_algorithm_dot_product0();
D*_algorithm_cross_product2();
D*_test_algorithm_cross_product0();
D*_cos1();
D*_algorithm_fft2();
D*_test_algorithm_fft0();
D*_algorithm_rotate_matrix1();
D*_algorithm_rotate_product2();
D*_algorithm_rotate_vector2();
D*_test_algorithm_rotate0();


#define FREE_LOCALS {int i;for(i=0;i<5;i++)F(v[i]);}
D*_test_lgraba0(){
static D *nulo;D*v[5];static D*c[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("K_test_lgraba");
c[1]=DText("A");
c[2]=DInt(1);
static_count+=6;
ivez=0;}
{int i;for(i=0;i<5;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,C(0)));
F(DAsigna(v+1,DCreaLista5(nulo,C(1),C(2),_real1(C(2)),_double1(C(2)))));
F(DAsigna(v+2,DCreaLista2(V(1),V(1))));
F(_display1(V(2)));
F(_lgraba2(V(0),V(2)));
F(DAsigna(v+3,_carga1(V(0))));
F(_display1(V(3)));
F(DAsigna(v+4,_lcarga1(V(0))));
F(_display1(V(4)));
if(!DRun)DError("test_lgraba");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);}
D*_test_algorithm_accumulate0(){
static D *nulo;D*v[3];static D*c[6];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(2);
c[2]=DInt(4);
c[3]=DInt(5);
c[4]=DInt(3);
c[5]=DInt(6);
static_count+=12;
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(Cat(C(0),C(1)),C(0))));
F(DAsigna(v+1,Cat(Cat(C(0),C(2)),C(3))));
F(DAsigna(v+2,_algorithm_accumulate3(V(0),V(1),C(4))));
F(_display1(DCreaLista3(V(0),V(1),V(2))));
F(DAsigna(v+0,Cat(Cat(Cat(Cat(Cat(C(0),C(1)),C(4)),C(1)),C(4)),C(2))));
F(DAsigna(v+1,Cat(C(0),C(4))));
F(DAsigna(v+2,_algorithm_accumulate2(V(0),V(1))));
F(_display1(DCreaLista3(V(0),V(1),V(2))));
F(DAsigna(v+2,_algorithm_accumulate3(V(0),V(1),C(5))));
F(_display1(DCreaLista3(V(0),V(1),V(2))));
if(!DRun)DError("test_algorithm_accumulate");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);}
D*_test_algorithm_interpola_lin1d0(){
static D *nulo;D*v[3];static D*c[6];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(1);
c[2]=DInt(3);
c[3]=DInt(2);
c[4]=DInt(4);
c[5]=DReal( 0.5);
static_count+=12;
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(Cat(C(0),C(1)),C(2))));
F(DAsigna(v+1,Cat(Cat(C(3),C(0)),C(4))));
F(DAsigna(v+2,Cat(C(5),C(3))));
F(_display1(_algorithm_interpola_lin1d4(V(0),V(1),V(2),V(2))));
F(_display1(_algorithm_interpola_lin1d4(V(0),_double1(V(1)),V(2),V(2))));
if(!DRun)DError("test_algorithm_interpola_lin1d");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<6;i++)F(v[i]);}
D*_test_algorithm_interpola_lin2d0(){
static D *nulo;D*v[6];static D*c[7];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DReal( 0.5);
c[1]=DInt(1);
c[2]=DInt(2);
c[3]=DReal( 1.5);
c[4]=DReal( 2.5);
c[5]=DInt(0);
c[6]=DInt(3);
static_count+=14;
ivez=0;}
{int i;for(i=0;i<6;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(Cat(C(0),C(1)),C(2))));
F(DAsigna(v+1,Cat(Cat(C(1),C(3)),C(4))));
F(DAsigna(v+2,Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(C(5),C(5)),C(5)),C(5)),C(1)),C(2)),C(5)),C(5)),C(5))));
F(DAsigna(v+3,Cat(Cat(Cat(C(5),C(1)),C(3)),C(3))));
F(DAsigna(v+4,Cat(Cat(Cat(C(2),C(2)),C(2)),C(6))));
F(DAsigna(v+5,_algorithm_interpola_lin2d5(V(0),V(1),V(2),V(3),V(4))));
F(_display1(DCreaLista6(V(0),V(1),V(2),V(3),V(4),V(5))));
if(!DRun)DError("test_algorithm_interpola_lin2d");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {}
D*_test_algorithm_random0(){
static D *nulo;static D*c[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(4);
c[1]=DInt(5);
static_count+=4;
ivez=0;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(_algorithm_srand1(C(0)));
F(_display1(_algorithm_rand1(C(1))));
F(_display1(_algorithm_rand1(C(1))));
F(_algorithm_srand1(C(0)));
F(_display1(_algorithm_rand1(C(1))));
if(!DRun)DError("test_algorithm_random");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);}
D*_test_algorithm_IEEE_nan0(){
static D *nulo;D*v[3];static D*c[4];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(3);
c[2]=DInt(1);
c[3]=DInt(4);
static_count+=8;
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_double1(Cat(Cat(C(0),C(0)),C(1)))));
F(DAsigna(v+1,Cat(Cat(Div(Cat(Cat(Minus(C(2)),C(2)),C(2)),V(0)),_log1(To(Minus(C(2)),C(3)))),_sqrt1(Minus(C(2))))));
F(DAsigna(v+2,_algorithm_IEEE_nan1(V(1))));
F(_display1(DCreaLista2(V(1),V(2))));
if(!DRun)DError("test_algorithm_IEEE_nan");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);}
D*_test_algorithm_struct0(){
static D *nulo;D*v[1];static D*c[4];static D**g[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("text");
c[1]=DInt(1);
c[2]=DInt(4);
c[3]=DInt(2);
static_count+=8;
g[0]=DGlobal("<one>");
g[1]=DGlobal("<two>");
g[2]=DGlobal("<three>");
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_algorithm_struct0()));
F(_algorithm_struct3(V(0),G(0),C(0)));
F(_algorithm_struct3(V(0),G(1),To(C(1),C(2))));
F(_display1(V(0)));
F(_algorithm_struct3(V(0),G(2),Mul(_atan1(C(1)),C(2))));
F(_algorithm_struct3(V(0),G(0),DCreaLista2(C(1),C(3))));
F(_display1(V(0)));
if(!DRun)DError("test_algorithm_struct");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<4;i++)F(v[i]);}
D*_test_algorithm_root0(){
static D *nulo;D*v[4];static D*c[5];static D**g[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DReal( 0.9);
c[2]=DInt(3);
c[3]=DInt(1);
c[4]=DCreaFuncion(_f2,2);
static_count+=9;
g[0]=DGlobal("COUNTER");
g[1]=DGlobal("<e>");
g[2]=DGlobal("<m>");
ivez=0;}
{int i;for(i=0;i<4;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(g[0],C(0)));
F(DAsigna(v+0,DCreaLista3(DCreaLista2(G(1),G(2)),DAsigna(v+1,_double1(C(1))),DAsigna(v+2,_double1(C(2))))));
F(DAsigna(v+3,_algorithm_root4(SacaItem(V(0),G(2)),Add(SacaItem(V(0),G(2)),C(3)),C(4),V(0))));
if(!DRun)DError("test_algorithm_root");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);F(a0);F(a1);}
static D*_f2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[1];static D*c[3];static D**g[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DText("%4g");
c[2]=DText("%30.15e");
static_count+=6;
g[0]=DGlobal("<e>");
g[1]=DGlobal("<m>");
g[2]=DGlobal("COUNTER");
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Sub(Sub(DLink(a0),Mul(SacaItem(DLink(a1),G(0)),_sin1(DLink(a0)))),SacaItem(DLink(a1),G(1)))));
F(DAsigna(g[2],Add(G(2),C(0))));
F(_p1(Cat(_encode2(C(1),G(2)),_encode2(C(2),Cat(DLink(a0),V(0))))));
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("f");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<6;i++)F(v[i]);}
D*_test_algorithm_rk40(){
static D *nulo;D*v[6];static D*c[7];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(0);
c[2]=DText("%18.12f ");
c[3]=DInt(8);
c[4]=DInt(64);
c[5]=DCreaFuncion(_kepler3,3);
c[6]=DText("evaluations = %g");
static_count+=13;
ivez=0;}
{int i;for(i=0;i<6;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_double1(Cat(Cat(Cat(C(0),C(1)),C(1)),C(0)))));
F(DAsigna(v+1,_copy1(C(1))));
F(_p1(_encode2(C(2),V(0))));
F(DAsigna(v+2,Mul(C(3),_atan1(_double1(C(0))))));
F(DAsigna(v+3,C(4)));
for(
F(DAsigna(v+4,C(0)));
DRun&&DTest(Ge(V(3),V(4)));
F(DAsigna(v+4,Add(V(4),C(0)))))
{
F(DAsigna(v+5,_copy1(V(0))));
F(_algorithm_rk45(V(5),V(0),C(5),Div(V(2),V(3)),V(1)));
}
F(_p1(_encode2(C(2),V(0))));
F(_p1(_encode2(C(6),V(1))));
if(!DRun)DError("test_algorithm_rk4");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<5;i++)F(v[i]);}
D*_test_algorithm_rk4double0(){
static D *nulo;D*v[5];static D*c[7];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(0);
c[2]=DText("%18.12f ");
c[3]=DInt(8);
c[4]=DInt(32);
c[5]=DCreaFuncion(_kepler3,3);
c[6]=DText("evaluations = %g");
static_count+=13;
ivez=0;}
{int i;for(i=0;i<5;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_double1(Cat(Cat(Cat(C(0),C(1)),C(1)),C(0)))));
F(DAsigna(v+1,_copy1(C(1))));
F(_p1(_encode2(C(2),V(0))));
F(DAsigna(v+2,Mul(C(3),_atan1(_double1(C(0))))));
F(DAsigna(v+3,C(4)));
for(
F(DAsigna(v+4,C(0)));
DRun&&DTest(Ge(V(3),V(4)));
F(DAsigna(v+4,Add(V(4),C(0)))))
{
F(DAsigna(v+0,SacaElemento(_algorithm_rk4double4(V(0),C(5),Div(V(2),V(3)),V(1)),C(0))));
}
F(_p1(_encode2(C(2),V(0))));
F(_p1(_encode2(C(6),V(1))));
if(!DRun)DError("test_algorithm_rk4double");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<9;i++)F(v[i]);}
D*_test_algorithm_rk4loop0(){
static D *nulo;D*v[9];static D*c[8];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(0);
c[2]=DInt(100);
c[3]=DCreaFuncion(_kepler3,3);
c[4]=DCreaFuncion(_error2,2);
c[5]=DCreaFuncion(_stop2,2);
c[6]=DText("%18.12f ");
c[7]=DText("evaluations = %g");
static_count+=13;
ivez=0;}
{int i;for(i=0;i<9;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_double1(Cat(Cat(Cat(C(0),C(1)),C(1)),C(0)))));
F(DAsigna(v+1,C(0)));
F(DAsigna(v+2,C(2)));
F(DAsigna(v+3,C(3)));
F(DAsigna(v+4,C(4)));
F(DAsigna(v+5,C(5)));
F(DAsigna(v+6,_copy1(C(1))));
F(DAsigna(v+7,C(1)));
F(_p1(_encode2(C(6),V(0))));
F(DAsigna(v+8,_algorithm_rk4loop8(V(0),V(1),V(2),V(3),V(4),V(5),V(6),V(7))));
F(DAsigna(v+0,SacaElemento(V(8),GetSize(V(8)))));
F(DAsigna(v+7,C(0)));
F(DAsigna(v+8,_algorithm_rk4loop8(V(0),V(1),V(2),V(3),V(4),V(5),V(6),V(7))));
F(_p1(_encode2(C(6),SacaElemento(V(8),GetSize(V(8))))));
F(_p1(_encode2(C(7),V(6))));
if(!DRun)DError("test_algorithm_rk4loop");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);F(a0);F(a1);F(a2);}
static D*_kepler3(a0,a1,a2)D*a0,*a1,*a2;{
static D *nulo;D*v[2];static D*c[4];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(2);
c[2]=DInt(3);
c[3]=DInt(4);
static_count+=8;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Extrae(DLink(a1),Cat(C(0),C(1)))));
F(DAsigna(v+1,_hypot2(Extrae(DLink(a1),C(0)),Extrae(DLink(a1),C(1)))));
F(Reinserta(DLink(a0),Cat(C(0),C(1)),Extrae(DLink(a1),Cat(C(2),C(3)))));
F(Reinserta(DLink(a0),Cat(C(2),C(3)),Div(Minus(V(0)),V(1))));
F(Reinserta(DLink(a2),C(0),Add(DLink(a2),C(0))));
if(DRun){D*r;
r=DLink(a0);
FREE_LOCALS;return(r);}
if(!DRun)DError("kepler");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {F(a0);F(a1);}
static D*_error2(a0,a1)D*a0,*a1;{
static D *nulo;static D*c[1];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DReal( 0.000002);
static_count+=2;
ivez=0;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun){D*r;
r=C(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("error");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);F(a0);F(a1);}
static D*_stop2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[2];static D*c[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(2);
static_count+=4;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Extrae(DLink(a0),C(0))));
F(DAsigna(v+1,Extrae(DLink(a0),C(1))));
if(DRun){D*r;
r=V(1);
FREE_LOCALS;return(r);}
if(!DRun)DError("stop");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<12;i++)F(v[i]);}
D*_test_algorithm_Jacobi0(){
static D *nulo;D*v[12];static D*c[13];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(10);
c[1]=DInt(6);
c[2]=DText("\nMATRIX:");
c[3]=DInt(1);
c[4]=DInt(2);
c[5]=DInt(3);
c[6]=DText("\nNROT:");
c[7]=DText("\nEIGENVALUE:");
c[8]=DText("EIGENVECTOR:");
c[9]=DText("");
c[10]=DText("MATRIX*EIGENVECTOR:");
c[11]=DText("MATRIX*EIGENVALUE:");
c[12]=DInt(100);
static_count+=26;
ivez=0;}
{int i;for(i=0;i<12;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(_random1(C(0)));
F(DAsigna(v+0,C(1)));
F(DAsigna(v+1,_random1(Mul(V(0),V(0)))));
F(DAsigna(v+1,Add(_join1(_algorithm_components2(V(0),V(1))),V(1))));
F(_p1(C(2)));
F(_display1(_algorithm_components2(V(0),V(1))));
F(DAsigna(v+2,_algorithm_Jacobi1(V(1))));
F(DAsigna(v+3,SacaElemento(V(2),C(3))));
F(DAsigna(v+4,SacaElemento(V(2),C(4))));
F(DAsigna(v+5,SacaElemento(V(2),C(5))));
F(_p1(C(6)));
F(_display1(V(5)));
F(DAsigna(v+6,_algorithm_components2(V(0),V(1))));
for(
F(DAsigna(v+7,C(3)));
DRun&&DTest(Ge(V(0),V(7)));
F(DAsigna(v+7,Add(V(7),C(3)))))
{
F(DAsigna(v+8,Extrae(V(3),V(7))));
F(DAsigna(v+9,Extrae(V(4),Add(To(C(3),V(0)),Mul(Sub(V(7),C(3)),V(0))))));
F(_p1(C(7)));
F(_display1(V(8)));
F(_p1(C(8)));
F(_display1(V(9)));
F(DAsigna(v+10,C(9)));
for(
F(DAsigna(v+11,C(3)));
DRun&&DTest(Ge(V(0),V(11)));
F(DAsigna(v+11,Add(V(11),C(3)))))
F(DAsigna(v+10,Cat(V(10),_sum1(Mul(V(9),SacaElemento(V(6),V(11)))))));
F(_p1(C(10)));
F(_display1(V(10)));
F(_p1(C(11)));
F(_display1(Mul(V(9),V(8))));
if(DRun&&DTest(Gt(V(7),C(12))))
break;
}
if(!DRun)DError("test_algorithm_Jacobi");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<5;i++)F(v[i]);}
D*_test_algorithm_Sobol0(){
static D *nulo;D*v[5];static D*c[7];static D**g[6];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(3);
c[1]=DInt(2);
c[2]=DInt(1000);
c[3]=DInt(400);
c[4]=DInt(1);
c[5]=DInt(0);
c[6]=DText("K.rgl");
static_count+=14;
g[0]=DGlobal("<list>");
g[1]=DGlobal("<l_width>");
g[2]=DGlobal("<l_style>");
g[3]=DGlobal("<round>");
g[4]=DGlobal("<line>");
g[5]=DGlobal("<frame>");
ivez=0;}
{int i;for(i=0;i<5;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,DCreaLista1(G(0))));
F(DInserta(V(0),DCreaLista2(G(1),C(0))));
F(DInserta(V(0),DCreaLista2(G(2),G(3))));
F(DAsigna(v+1,_random1(Mul(C(1),C(2)))));
F(DAsigna(v+1,_algorithm_Sobol2(C(1),C(2))));
F(DAsigna(v+1,_algorithm_components2(C(1),V(1))));
F(DAsigna(v+2,Mul(C(3),SacaElemento(V(1),C(4)))));
F(DAsigna(v+3,Mul(C(3),SacaElemento(V(1),C(1)))));
F(DAsigna(v+4,_algorithm_components2(GetSize(V(2)),Cat(V(2),V(3)))));
F(DInserta(V(0),Cat(DCreaLista1(G(4)),V(4))));
F(DInserta(V(0),DCreaLista2(G(4),Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(C(5),C(5)),C(3)),C(5)),C(3)),C(3)),C(5)),C(3)),C(5)),C(5)))));
F(DAsigna(v+0,DCreaLista3(G(5),Cat(Cat(Cat(C(5),C(3)),C(5)),C(3)),V(0))));
F(_sgraba2(C(6),V(0)));
if(!DRun)DError("test_algorithm_Sobol");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<6;i++)F(v[i]);}
D*_test_algorithm_Legendre0(){
static D *nulo;D*v[6];static D*c[9];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(100);
c[1]=DInt(2);
c[2]=DInt(0);
c[3]=DText("");
c[4]=DInt(1);
c[5]=DText("%g ");
c[6]=DText("\n");
c[7]=DText("p_%g");
c[8]=DText("_%g");
static_count+=18;
ivez=0;}
{int i;for(i=0;i<6;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Div(To(Minus(C(0)),C(0)),C(0))));
F(DAsigna(v+1,_algorithm_Legendre3(DAsigna(v+2,C(1)),DAsigna(v+3,C(2)),V(0))));
F(DAsigna(v+1,_algorithm_components2(GetSize(V(0)),Cat(V(0),V(1)))));
F(DAsigna(v+4,C(3)));
for(
F(DAsigna(v+5,C(4)));
DRun&&DTest(Ge(GetSize(V(1)),V(5)));
F(DAsigna(v+5,Add(V(5),C(4)))))
F(DAsigna(v+4,Cat(Cat(V(4),_encode2(C(5),SacaElemento(V(1),V(5)))),C(6))));
F(_graba2(Cat(_encode2(C(7),V(2)),_encode2(C(8),V(3))),V(4)));
if(!DRun)DError("test_algorithm_Legendre");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<10;i++)F(v[i]);}
D*_test_algorithm_Ylm0(){
static D *nulo;D*v[10];static D*c[5];static D**g[5];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(360);
c[1]=DInt(180);
c[2]=DInt(6);
c[3]=DInt(0);
c[4]=DInt(5);
static_count+=10;
g[0]=DGlobal("<theta>");
g[1]=DGlobal("<phi>");
g[2]=DGlobal("<w>");
g[3]=DGlobal("<r>");
g[4]=DGlobal("<i>");
ivez=0;}
{int i;for(i=0;i<10;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_algorithm_Ylm_grid2(DAsigna(v+1,C(0)),DAsigna(v+2,C(1)))));
F(DAsigna(v+3,SacaItem(V(0),G(0))));
F(DAsigna(v+4,SacaItem(V(0),G(1))));
F(DAsigna(v+5,SacaItem(V(0),G(2))));
F(DAsigna(v+6,_algorithm_Ylm4(C(2),C(3),V(3),V(4))));
F(DAsigna(v+7,_algorithm_Ylm4(C(4),C(3),V(3),V(4))));
F(DAsigna(v+8,Add(Mul(SacaItem(V(6),G(3)),SacaItem(V(7),G(3))),Mul(SacaItem(V(6),G(4)),SacaItem(V(7),G(4))))));
F(DAsigna(v+9,Sub(Mul(SacaItem(V(6),G(4)),SacaItem(V(7),G(3))),Mul(SacaItem(V(6),G(3)),SacaItem(V(7),G(4))))));
F(_p1(Cat(_sum1(Mul(V(8),V(5))),_sum1(Mul(V(9),V(5))))));
if(!DRun)DError("test_algorithm_Ylm");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);}
D*_test_algorithm_join_segments0(){
static D *nulo;D*v[3];static D*c[8];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(4);
c[2]=DInt(8);
c[3]=DInt(3);
c[4]=DInt(7);
c[5]=DInt(2);
c[6]=DInt(5);
c[7]=DInt(6);
static_count+=16;
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(Cat(Cat(Cat(Cat(Cat(C(0),C(1)),C(2)),C(3)),C(3)),C(2)),C(4))));
F(DAsigna(v+1,Cat(Cat(Cat(Cat(Cat(Cat(C(5),C(6)),C(7)),C(1)),C(5)),C(4)),C(7))));
F(DAsigna(v+2,_algorithm_join_segments2(V(0),V(1))));
F(_display1(V(2)));
if(!DRun)DError("test_algorithm_join_segments");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<6;i++)F(v[i]);}
D*_test_algorithm_sort_multiple0(){
static D *nulo;D*v[6];static D*c[6];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(4);
c[1]=DInt(5);
c[2]=DInt(6);
c[3]=DInt(2);
c[4]=DInt(1);
c[5]=DInt(3);
static_count+=12;
ivez=0;}
{int i;for(i=0;i<6;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(Cat(Cat(Cat(Cat(C(0),C(0)),C(1)),C(2)),C(3)),C(0))));
F(DAsigna(v+1,Cat(Cat(Cat(Cat(Cat(C(4),C(5)),C(0)),C(0)),C(4)),C(5))));
F(DAsigna(v+2,Cat(Cat(Cat(Cat(Cat(C(2),C(1)),C(0)),C(5)),C(3)),C(4))));
F(DAsigna(v+3,_algorithm_sort_multiple1(DCreaLista3(V(0),V(1),V(2)))));
for(
F(DAsigna(v+4,C(4)));
DRun&&DTest(Ge(GetSize(V(3)),V(4)));
F(DAsigna(v+4,Add(V(4),C(4)))))
{
F(DAsigna(v+5,Extrae(V(3),V(4))));
F(_p1(Cat(Cat(Extrae(V(0),V(5)),Extrae(V(1),V(5))),Extrae(V(2),V(5)))));
}
if(!DRun)DError("test_algorithm_sort_multiple");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<7;i++)F(v[i]);}
D*_test_algorithm_3D_sect_A0(){
static D *nulo;D*v[7];static D*c[8];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(2);
c[2]=DInt(4);
c[3]=DInt(3);
c[4]=DInt(5);
c[5]=DInt(1);
c[6]=DInt(6);
c[7]=DInt(7);
static_count+=16;
ivez=0;}
{int i;for(i=0;i<7;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(Cat(Cat(Cat(Cat(Cat(C(0),C(1)),C(2)),C(3)),C(4)),C(3)),C(4))));
F(DAsigna(v+1,Cat(Cat(Cat(Cat(Cat(Cat(C(0),C(0)),C(0)),C(1)),C(1)),C(5)),C(5))));
F(DAsigna(v+2,Cat(Cat(Cat(Cat(Cat(Cat(C(0),C(0)),C(0)),C(0)),C(0)),C(1)),C(1))));
F(DAsigna(v+3,Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(C(5),C(1)),C(2)),C(6)),C(1)),C(3)),C(4)),C(7)),C(1)),C(4)),C(2)),C(6)),C(1)),C(4)),C(6)),C(7))));
F(DAsigna(v+4,Cat(Cat(Cat(Cat(Cat(Cat(C(5),C(5)),C(5)),C(5)),C(5)),C(0)),C(0))));
F(DAsigna(v+5,_algorithm_3D_sect_A2(V(3),V(4))));
for(
F(DAsigna(v+6,C(0)));
DRun&&DTest(Gt(GetSize(V(5)),V(6)));
F(DAsigna(v+6,Add(V(6),C(7)))))
{
F(_p1(Extrae(V(5),Add(V(6),To(C(5),C(7))))));
}
if(!DRun)DError("test_algorithm_3D_sect_A");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);}
D*_test_algorithm_vector0(){
static D *nulo;D*v[3];static D*c[6];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(2);
c[2]=DInt(4);
c[3]=DInt(3);
c[4]=DInt(5);
c[5]=DInt(1);
static_count+=12;
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(_display1(DAsigna(v+0,Cat(Cat(Cat(Cat(Cat(Cat(C(0),C(1)),C(2)),C(3)),C(4)),C(3)),C(4)))));
F(_display1(DAsigna(v+1,Cat(Cat(Cat(Cat(Cat(Cat(C(0),C(0)),C(0)),C(1)),C(1)),C(5)),C(5)))));
F(_display1(DAsigna(v+2,Cat(Cat(Cat(Cat(Cat(Cat(C(0),C(0)),C(0)),C(0)),C(0)),C(1)),C(1)))));
F(_display1(_algorithm_vector1(DCreaLista3(V(0),V(1),V(2)))));
if(!DRun)DError("test_algorithm_vector");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);}
D*_test_algorithm_components0(){
static D *nulo;D*v[1];static D*c[6];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(2);
c[2]=DInt(4);
c[3]=DInt(3);
c[4]=DInt(5);
c[5]=DInt(1);
static_count+=12;
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(Cat(C(0),C(0)),C(0)),C(1)),C(0)),C(0)),C(2)),C(0)),C(0)),C(3)),C(1)),C(0)),C(4)),C(1)),C(0)),C(3)),C(5)),C(1)),C(4)),C(5)),C(1))));
F(_display1(V(0)));
F(_display1(_algorithm_components2(C(3),V(0))));
if(!DRun)DError("test_algorithm_components");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);}
D*_test_algorithm_dot_product0(){
static D *nulo;D*v[2];static D*c[7];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(2);
c[2]=DInt(3);
c[3]=DInt(4);
c[4]=DInt(5);
c[5]=DInt(6);
c[6]=DInt(0);
static_count+=14;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(_display1(DAsigna(v+0,Cat(Cat(Cat(Cat(Cat(C(0),C(1)),C(2)),C(3)),C(4)),C(5)))));
F(_display1(DAsigna(v+1,_double1(Cat(Cat(C(0),C(6)),C(1))))));
F(_display1(_algorithm_dot_product3(V(0),V(1),C(2))));
if(!DRun)DError("test_algorithm_dot_product");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);}
D*_test_algorithm_cross_product0(){
static D *nulo;D*v[2];static D*c[6];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(2);
c[2]=DInt(3);
c[3]=DInt(4);
c[4]=DInt(5);
c[5]=DInt(6);
static_count+=12;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(_display1(DAsigna(v+0,Cat(Cat(Cat(Cat(Cat(C(0),C(1)),C(2)),C(3)),C(4)),C(5)))));
F(_display1(DAsigna(v+1,_double1(Cat(Cat(C(0),C(1)),C(2))))));
F(_display1(_algorithm_cross_product2(V(0),V(1))));
if(!DRun)DError("test_algorithm_cross_product");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<5;i++)F(v[i]);}
D*_test_algorithm_fft0(){
static D *nulo;D*v[5];static D*c[5];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(2);
c[1]=DInt(4);
c[2]=DInt(0);
c[3]=DInt(1);
c[4]=DInt(8);
static_count+=10;
ivez=0;}
{int i;for(i=0;i<5;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Pow(C(0),C(1))));
F(DAsigna(v+1,_cos1(Mul(Mul(Div(To(C(2),Sub(V(0),C(3))),V(0)),C(4)),_atan1(C(3))))));
F(DAsigna(v+2,Mul(V(1),C(2))));
F(DAsigna(v+3,_algorithm_vector1(DCreaLista2(V(1),V(2)))));
F(_display1(V(3)));
F(DAsigna(v+4,_algorithm_fft2(V(3),C(3))));
F(_display1(V(4)));
if(!DRun)DError("test_algorithm_fft");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<9;i++)F(v[i]);}
D*_test_algorithm_rotate0(){
static D *nulo;D*v[9];static D*c[11];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(30);
c[1]=DInt(1);
c[2]=DInt(45);
c[3]=DInt(15);
c[4]=DInt(2);
c[5]=DInt(0);
c[6]=DInt(10);
c[7]=DInt(11);
c[8]=DInt(12);
c[9]=DInt(20);
c[10]=DInt(6);
static_count+=22;
ivez=0;}
{int i;for(i=0;i<9;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Div(Mul(C(0),_atan1(C(1))),C(2))));
F(DAsigna(v+1,Div(Mul(C(3),_atan1(C(1))),C(2))));
F(DAsigna(v+2,Cat(Cat(Cat(_cos1(Div(V(0),C(4))),C(5)),C(5)),_sin1(Div(V(0),C(4))))));
F(DAsigna(v+3,_algorithm_rotate_matrix1(V(2))));
F(DAsigna(v+4,Cat(Cat(Cat(_cos1(Div(V(1),C(4))),_sin1(Div(V(1),C(4)))),C(5)),C(5))));
F(DAsigna(v+5,_algorithm_rotate_matrix1(V(4))));
F(DAsigna(v+6,_algorithm_rotate_product2(V(5),V(3))));
F(Reinserta(V(6),Cat(Cat(C(6),C(7)),C(8)),Cat(Cat(C(6),C(9)),C(0))));
F(_display1(V(6)));
F(DAsigna(v+7,_real1(To(C(1),C(10)))));
F(_display1(V(7)));
F(DAsigna(v+8,_algorithm_rotate_vector2(V(6),V(7))));
F(_display1(V(8)));
if(!DRun)DError("test_algorithm_rotate");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


