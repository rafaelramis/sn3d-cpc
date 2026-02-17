/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_p1();
static D*_get_multi0();
static D*_used_space1();
static D*_load_database1();
static D*_check_r94dir2();
static D*_check_all1();
D*_system_analysis0();
D*_putenv1();
D*_getenv1();
D*_error1();
D*_exit1();
D*_separa2();
D*_piperead1();
D*_carga1();
D*_pos1();
D*_regex2();
D*_encode2();
static D*_get_paths1();
D*_sum1();
D*__lexeq2();
D*_cut_last1();
static D*_check1();
D*_stat1();
D*_int1();
D*_chdir1();
D*_directory1();


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);}
D*_system_analysis0(){
static D *nulo;D*v[2];static D*c[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("   r94 system analysis");
c[1]=DText("   -------------------");
c[2]=DText("");
static_count+=6;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(_p1(C(0)));
F(_p1(C(1)));
F(_p1(C(2)));
F(DAsigna(v+0,_get_multi0()));
F(_p1(C(2)));
F(_used_space1(V(0)));
F(_p1(C(2)));
F(DAsigna(v+1,_load_database1(V(0))));
F(_p1(C(2)));
F(_check_r94dir2(V(0),V(1)));
F(_p1(C(2)));
F(_check_all1(V(1)));
F(_p1(C(2)));
if(!DRun)DError("system_analysis");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);}
static D*_get_multi0(){
static D *nulo;D*v[1];static D*c[6];static D**g[1];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(2);
c[1]=DText("MULTI=");
c[2]=DText("MULTI");
c[3]=DInt(0);
c[4]=DText("ERROR : environment variable MULTI not defined");
c[5]=DText("   MULTI    = ");
static_count+=12;
g[0]=DGlobal("Arguments");
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun&&DTest(Eq(GetSize(G(0)),C(0))))
{
F(DAsigna(v+0,SacaElemento(G(0),C(0))));
F(_putenv1(Cat(C(1),V(0))));
}
else
{
F(DAsigna(v+0,_getenv1(C(2))));
}
if(DRun&&DTest(Eq(GetSize(V(0)),C(3))))
{
F(_error1(C(4)));
F(_exit1(C(3)));
}
F(_p1(Cat(C(5),V(0))));
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("get_multi");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<1;i++)F(v[i]);F(a0);}
static D*_used_space1(a0)D*a0;{
static D *nulo;D*v[1];static D*c[5];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("du -s ");
c[1]=DText("\t ");
c[2]=DInt(1);
c[3]=DText("   DISK     = ");
c[4]=DText(" KBYTES");
static_count+=10;
ivez=0;}
{int i;for(i=0;i<1;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,SacaElemento(_separa2(_piperead1(Cat(C(0),DLink(a0))),C(1)),C(2))));
F(_p1(Cat(Cat(C(3),V(0)),C(4))));
if(!DRun)DError("used_space");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<12;i++)F(v[i]);F(a0);}
static D*_load_database1(a0)D*a0;{
static D *nulo;D*v[12];static D*c[18];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("/.s96_base");
c[1]=DText("   DATABASE = ");
c[2]=DText("\n");
c[3]=DText("^alias:");
c[4]=DText("   INSTALLED MODULES = ");
c[5]=DText("%g");
c[6]=DText("   ALIASED MODULES   = ");
c[7]=DText("   TOTAL ENTRIES     = ");
c[8]=DInt(1);
c[9]=DText(":");
c[10]=DInt(2);
c[11]=DInt(3);
c[12]=DInt(0);
c[13]=DText("   ERROR: no installed path for aliased module");
c[14]=DText("      MODULE : ");
c[15]=DText("      PATH   : ");
c[16]=DText("   ERROR: the same path shared between several modules");
c[17]=DText("echo ");
static_count+=36;
ivez=0;}
{int i;for(i=0;i<12;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(DLink(a0),C(0))));
F(_p1(Cat(C(1),V(0))));
F(DAsigna(v+1,_carga1(V(0))));
F(DAsigna(v+2,_separa2(V(1),C(2))));
F(DAsigna(v+3,Extrae(V(2),_pos1(_regex2(C(3),V(2))))));
F(DAsigna(v+4,Extrae(V(2),_pos1(Neg(_regex2(C(3),V(2)))))));
F(_p1(Cat(C(4),_encode2(C(5),GetSize(V(4))))));
F(_p1(Cat(C(6),_encode2(C(5),GetSize(V(3))))));
F(_p1(Cat(C(7),_encode2(C(5),GetSize(V(2))))));
F(DAsigna(v+5,_get_paths1(V(4))));
F(DAsigna(v+6,_get_paths1(V(2))));
for(
F(DAsigna(v+7,C(8)));
DRun&&DTest(Ge(GetSize(V(2)),V(7)));
F(DAsigna(v+7,Add(V(7),C(8)))))
{
F(DAsigna(v+8,SacaElemento(_separa2(SacaElemento(V(2),V(7)),C(9)),C(10))));
F(DAsigna(v+9,SacaElemento(_separa2(SacaElemento(V(2),V(7)),C(9)),C(11))));
F(DAsigna(v+10,_sum1(__lexeq2(V(8),V(5)))));
if(DRun&&DTest(Eq(V(10),C(12))))
{
F(_p1(C(13)));
F(_p1(Cat(C(14),V(9))));
F(_p1(Cat(C(15),V(8))));
}
if(DRun&&DTest(Gt(V(10),C(8))))
{
F(_p1(C(16)));
F(_p1(Cat(C(14),V(9))));
F(_p1(Cat(C(15),V(8))));
}
}
F(DAsigna(v+11,DCreaLista()));
for(
F(DAsigna(v+7,C(8)));
DRun&&DTest(Ge(GetSize(V(5)),V(7)));
F(DAsigna(v+7,Add(V(7),C(8)))))
{
F(DInserta(V(11),_cut_last1(_piperead1(Cat(C(17),SacaElemento(V(5),V(7)))))));
}
if(DRun){D*r;
r=V(11);
FREE_LOCALS;return(r);}
if(!DRun)DError("load_database");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);F(a0);}
static D*_get_paths1(a0)D*a0;{
static D *nulo;D*v[2];static D*c[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DText(":");
c[2]=DInt(2);
static_count+=6;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,DCreaLista()));
for(
F(DAsigna(v+1,C(0)));
DRun&&DTest(Ge(GetSize(DLink(a0)),V(1)));
F(DAsigna(v+1,Add(V(1),C(0)))))
F(DInserta(V(0),SacaElemento(_separa2(SacaElemento(DLink(a0),V(1)),C(1)),C(2))));
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("get_paths");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<4;i++)F(v[i]);F(a0);}
static D*_check_all1(a0)D*a0;{
static D *nulo;D*v[4];static D*c[13];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(1);
c[2]=DText("%8g");
c[3]=DInt(2);
c[4]=DInt(3);
c[5]=DText("   ");
c[6]=DText("");
c[7]=DText("   %g");
c[8]=DText(" MODULES WITH SOURCE CODE");
c[9]=DText("   files");
c[10]=DText("   lines");
c[11]=DText("   directory");
c[12]=DText("TOTAL");
static_count+=26;
ivez=0;}
{int i;for(i=0;i<4;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,DCreaLista()));
F(DAsigna(v+1,Cat(Cat(C(0),C(0)),C(0))));
for(
F(DAsigna(v+2,C(1)));
DRun&&DTest(Ge(GetSize(DLink(a0)),V(2)));
F(DAsigna(v+2,Add(V(2),C(1)))))
{
F(DAsigna(v+3,_check1(SacaElemento(DLink(a0),V(2)))));
F(DAsigna(v+1,Add(V(1),V(3))));
if(DRun&&DTest(Extrae(V(3),C(1))))
{
F(DInserta(V(0),Cat(Cat(Cat(_encode2(C(2),Extrae(V(3),C(3))),_encode2(C(2),Extrae(V(3),C(4)))),C(5)),SacaElemento(DLink(a0),V(2)))));
}
}
F(_p1(C(6)));
F(_p1(Cat(_encode2(C(7),Extrae(V(1),C(1))),C(8))));
F(_p1(C(6)));
F(_p1(Cat(Cat(C(9),C(10)),C(11))));
F(_p1(V(0)));
F(_p1(C(6)));
F(_p1(Cat(Cat(Cat(_encode2(C(2),Extrae(V(1),C(3))),_encode2(C(2),Extrae(V(1),C(4)))),C(5)),C(12))));
if(!DRun)DError("check_all");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<8;i++)F(v[i]);F(a0);}
static D*_check1(a0)D*a0;{
static D *nulo;D*v[8];static D*c[13];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("   ERROR : ");
c[1]=DText(" does not exist");
c[2]=DInt(1);
c[3]=DInt(32384);
c[4]=DInt(2);
c[5]=DInt(0);
c[6]=DText(" is not a directory");
c[7]=DText(".");
c[8]=DText("[.]r$");
c[9]=DText("^lib.a$");
c[10]=DText("^lib.so$");
c[11]=DText(" not compiled");
c[12]=DText("\n");
static_count+=26;
ivez=0;}
{int i;for(i=0;i<8;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
if(DRun&&DTest(Neg(GetType(_stat1(DLink(a0))))))
{
F(_p1(Cat(Cat(C(0),DLink(a0)),C(1))));
}
else
{
F(DAsigna(v+0,Eq(Mod(_int1(Div(SacaElemento(_stat1(DLink(a0)),C(2)),C(3))),C(4)),C(5))));
if(DRun&&DTest(Neg(V(0))))
{
F(_p1(Cat(Cat(C(0),DLink(a0)),C(6))));
}
else
{
F(_chdir1(DLink(a0)));
F(DAsigna(v+1,_directory1(C(7))));
F(DAsigna(v+2,Extrae(V(1),_pos1(_regex2(C(8),V(1))))));
if(DRun&&DTest(GetSize(V(2))))
{
F(DAsigna(v+3,Add(_sum1(_regex2(C(9),V(1))),_sum1(_regex2(C(10),V(1))))));
if(DRun&&DTest(Eq(V(3),C(5))))
{
F(_p1(Cat(Cat(C(0),DLink(a0)),C(11))));
}
F(DAsigna(v+4,C(2)));
F(DAsigna(v+5,GetSize(V(2))));
F(DAsigna(v+6,C(5)));
for(
F(DAsigna(v+7,C(2)));
DRun&&DTest(Ge(GetSize(V(2)),V(7)));
F(DAsigna(v+7,Add(V(7),C(2)))))
{
F(DAsigna(v+6,Add(V(6),_sum1(Eq(_carga1(SacaElemento(V(2),V(7))),C(12))))));
}
if(DRun){D*r;
r=Cat(Cat(V(4),V(5)),V(6));
FREE_LOCALS;return(r);}
}
}
}
if(DRun){D*r;
r=Cat(Cat(C(5),C(5)),C(5));
FREE_LOCALS;return(r);}
if(!DRun)DError("check");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<3;i++)F(v[i]);F(a0);F(a1);}
static D*_check_r94dir2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[3];static D*c[7];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("/r94");
c[1]=DText("^[.]");
c[2]=DInt(1);
c[3]=DText("/r94/");
c[4]=DInt(0);
c[5]=DText("   ERROR: ");
c[6]=DText(" is not declared as module");
static_count+=14;
ivez=0;}
{int i;for(i=0;i<3;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_directory1(Cat(DLink(a0),C(0)))));
F(DAsigna(v+0,Extrae(V(0),_pos1(Neg(_regex2(C(1),V(0)))))));
for(
F(DAsigna(v+1,C(2)));
DRun&&DTest(Ge(GetSize(V(0)),V(1)));
F(DAsigna(v+1,Add(V(1),C(2)))))
{
F(DAsigna(v+2,Cat(Cat(DLink(a0),C(3)),SacaElemento(V(0),V(1)))));
if(DRun&&DTest(Eq(_sum1(__lexeq2(V(2),DLink(a1))),C(4))))
{
F(_p1(Cat(Cat(C(5),V(2)),C(6))));
}
}
if(!DRun)DError("check_r94dir");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


