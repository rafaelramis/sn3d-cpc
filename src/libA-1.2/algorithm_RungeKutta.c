/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_double1();
D*_copy1();
D*_exec2();
D*_error1();
D*_algorithm_rk4double4();
D*_max1();
D*_fabs1();
D*_min1();
static D*_rk4stop6();
D*_algorithm_rk4loop8();
D*_algorithm_rk45();


#define FREE_LOCALS {int i;for(i=0;i<17;i++)F(v[i]);F(a0);F(a1);F(a2);F(a3);F(a4);F(a5);F(a6);F(a7);}
D*_algorithm_rk4loop8(a0,a1,a2,a3,a4,a5,a6,a7)D*a0,*a1,*a2,*a3,*a4,*a5,*a6,*a7;{
static D *nulo;D*v[17];static D*c[9];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DText("derivatives cannot be computed for initial value");
c[1]=DInt(0);
c[2]=DInt(1);
c[3]=DInt(2);
c[4]=DReal( 0.8);
c[5]=DReal( 0.2);
c[6]=DReal( 0.5);
c[7]=DInt(100);
c[8]=DText("rk4loop: too many step reductions");
static_count+=18;
ivez=0;}
{int i;for(i=0;i<17;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(&a0,_double1(DLink(a0))));
F(DAsigna(&a1,_double1(DLink(a1))));
F(DAsigna(v+0,_copy1(DLink(a0))));
F(DAsigna(v+1,_exec2(DLink(a3),DCreaLista3(V(0),DLink(a0),DLink(a6)))));
if(DRun&&DTest(Neg(GetType(V(1)))))
{
F(_error1(C(0)));
}
F(DAsigna(v+2,_exec2(DLink(a5),DCreaLista2(DLink(a0),DLink(a6)))));
F(DAsigna(v+3,DLink(a0)));
F(DAsigna(v+4,DLink(a1)));
F(DAsigna(v+5,DCreaLista1(DLink(a0))));
for(
F(DAsigna(v+6,C(1)));
DRun&&DTest(Gt(DLink(a2),V(6)));
F(DAsigna(v+6,Add(V(6),C(2)))))
{
F(DAsigna(v+7,_exec2(DLink(a4),DCreaLista2(V(3),DLink(a6)))));
F(DAsigna(v+8,_copy1(V(4))));
for(
F(DAsigna(v+9,C(2)));
DRun&&DTest(C(2));
F(DAsigna(v+9,Add(V(9),C(2)))))
{
F(DAsigna(v+10,_algorithm_rk4double4(V(3),DLink(a3),V(4),DLink(a6))));
if(DRun&&DTest(GetType(V(10))))
{
F(DAsigna(v+11,SacaElemento(V(10),C(2))));
F(DAsigna(v+12,SacaElemento(V(10),C(3))));
F(DAsigna(v+13,_max1(_fabs1(Div(V(12),V(7))))));
if(DRun&&DTest(Gt(C(2),V(13))))
{
F(DAsigna(v+14,C(4)));
F(DAsigna(v+8,Div(V(4),_max1(Cat(Div(Pow(V(13),C(5)),V(14)),C(6))))));
break;
}
}
F(DAsigna(v+4,Div(V(4),C(3))));
if(DRun&&DTest(Eq(V(9),C(7))))
{
F(_error1(C(8)));
}
}
F(DAsigna(v+15,_exec2(DLink(a5),DCreaLista2(V(11),DLink(a6)))));
F(DAsigna(v+16,_min1(Mul(V(2),V(15)))));
if(DRun&&DTest(And(Eq(V(16),C(1)),Gt(V(6),C(1)))))
{
F(DInserta(V(5),V(11)));
break;
}
else
if(DRun&&DTest(Gt(C(1),V(16))))
{
if(DRun&&DTest(Eq(DLink(a7),C(1))))
{
F(DInserta(V(5),V(11)));
break;
}
else
{
F(DAsigna(v+11,_rk4stop6(V(3),DLink(a3),V(4),DLink(a6),DLink(a5),V(2))));
F(DInserta(V(5),V(11)));
break;
}
}
else
{
F(DAsigna(v+4,V(8)));
F(DAsigna(v+3,V(11)));
F(DAsigna(v+2,V(15)));
F(DInserta(V(5),V(11)));
}
}
if(DRun){D*r;
r=V(5);
FREE_LOCALS;return(r);}
if(!DRun)DError("algorithm_rk4loop");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<7;i++)F(v[i]);F(a0);F(a1);F(a2);F(a3);F(a4);F(a5);}
static D*_rk4stop6(a0,a1,a2,a3,a4,a5)D*a0,*a1,*a2,*a3,*a4,*a5;{
static D *nulo;D*v[7];static D*c[4];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(1);
c[2]=DInt(1000);
c[3]=DInt(2);
static_count+=8;
ivez=0;}
{int i;for(i=0;i<7;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,C(0)));
F(DAsigna(v+1,DLink(a2)));
F(DAsigna(v+2,DLink(a0)));
for(
F(DAsigna(v+3,C(1)));
DRun&&DTest(Gt(C(2),V(3)));
F(DAsigna(v+3,Add(V(3),C(1)))))
{
F(DAsigna(&a2,Div(Add(V(0),V(1)),C(3))));
if(DRun&&DTest(Or(Eq(DLink(a2),V(0)),Eq(DLink(a2),V(1)))))
{
if(DRun){D*r;
r=V(2);
FREE_LOCALS;return(r);}
}
F(DAsigna(v+4,_algorithm_rk4double4(DLink(a0),DLink(a1),DLink(a2),DLink(a3))));
if(DRun&&DTest(Neg(GetType(V(4)))))
{
F(DAsigna(v+1,DLink(a2)));
}
else
{
F(DAsigna(v+2,SacaElemento(V(4),C(1))));
F(DAsigna(v+5,_exec2(DLink(a4),DCreaLista2(V(2),DLink(a3)))));
F(DAsigna(v+6,_min1(Mul(V(5),DLink(a5)))));
if(DRun&&DTest(Eq(V(6),C(0))))
{
if(DRun){D*r;
r=V(2);
FREE_LOCALS;return(r);}
}
else
if(DRun&&DTest(Gt(V(6),C(0))))
{
F(DAsigna(v+0,DLink(a2)));
}
else
{
F(DAsigna(v+1,DLink(a2)));
}
}
}
if(DRun){D*r;
r=V(2);
FREE_LOCALS;return(r);}
if(!DRun)DError("rk4stop");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<7;i++)F(v[i]);F(a0);F(a1);F(a2);F(a3);}
D*_algorithm_rk4double4(a0,a1,a2,a3)D*a0,*a1,*a2,*a3;{
static D *nulo;D*v[7];static D*c[3];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(2);
c[1]=DInt(16);
c[2]=DInt(15);
static_count+=6;
ivez=0;}
{int i;for(i=0;i<7;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(&a0,_double1(DLink(a0))));
F(DAsigna(&a2,_double1(DLink(a2))));
F(DAsigna(v+0,_copy1(DLink(a0))));
F(DAsigna(v+1,_copy1(DLink(a0))));
F(DAsigna(v+2,_copy1(DLink(a0))));
F(DAsigna(v+3,Div(DLink(a2),C(0))));
F(DAsigna(v+4,_algorithm_rk45(DLink(a0),V(0),DLink(a1),DLink(a2),DLink(a3))));
if(DRun&&DTest(Neg(GetType(V(4)))))
if(DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+4,_algorithm_rk45(DLink(a0),V(1),DLink(a1),V(3),DLink(a3))));
if(DRun&&DTest(Neg(GetType(V(4)))))
if(DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+4,_algorithm_rk45(V(1),V(2),DLink(a1),V(3),DLink(a3))));
if(DRun&&DTest(Neg(GetType(V(4)))))
if(DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+5,Div(Sub(Mul(C(1),V(2)),V(0)),C(2))));
F(DAsigna(v+6,Sub(V(5),V(2))));
if(DRun){D*r;
r=DCreaLista2(V(5),V(6));
FREE_LOCALS;return(r);}
if(!DRun)DError("algorithm_rk4double");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/
static void libera7(D *a1,D *a2,D *a3,D *a4,D *a5,D *a6,D *a7)
{
   DLibera(a1); DLibera(a2); DLibera(a3); DLibera(a4);
   DLibera(a5); DLibera(a6); DLibera(a7);
}
D *_algorithm_rk45(D *_y1,D *_y2,D *_f,D* _h,D *_arg)
{
   D *_ym,*_dy,*ret;
   D * (*f)();
   int n,i;
   double h1,h2,h3,h6,*dy,*ym,*y1,*y2;
   n      = _y1->n;
/* CHECKING */
   if(!DRun){
      DLibera(_y1); DLibera(_y2); DLibera(_f); DLibera(_h);
      return(_arg);
   }
   if(_y1->t!=D_TIPO_DOUBLE||_y2->t!=D_TIPO_DOUBLE||
      _h->t!=D_TIPO_DOUBLE||_f->t!=D_TIPO_FUNCION){
      DError("algorithm_rk4 : bad argument type");
      DLibera(_y1); DLibera(_y2); DLibera(_f); DLibera(_h);
      return(_arg);
   }
   if(_y2->n!=n||_h->n!=1||_f->n!=3){
      DError("algorithm_rk4 : bad argument size");
      DLibera(_y1); DLibera(_y2); DLibera(_f); DLibera(_h);
      return(_arg);
   }
/* CREATE TEMPORAL VARIABLES AND ASSIGN POINTERS */
   _ym         = DCreaDouble(n);  
   _dy         = DCreaDouble(n); 
   ym          = _ym->p.d;
   dy          = _dy->p.d;
   y1          = _y1->p.d;
   y2          = _y2->p.d;
   f           = _f->p.f;
   h1          = _h->p.d[0];
   h2          = h1/2;
   h3          = h1/3;
   h6          = h1/6;
/* FIRST SUB STEP */
   ret         = (*f)(DLink(_dy),DLink(_y1),DLink(_arg));
   if(ret->t){
      DLibera(ret);
   }
   else{
      libera7(_y1,_y2,_f,_h,_arg,_ym,_dy);
      return(ret);
   }
   for(i=0;i<n;i++){
      ym[i]    = y1[i]+dy[i]*h2;
      y2[i]    = y1[i]+dy[i]*h6;
   }
/* SECOND SUB STEP */
   ret    = (*f)(DLink(_dy),DLink(_ym),DLink(_arg));
   if(ret->t){
      DLibera(ret);
   }
   else{
      libera7(_y1,_y2,_f,_h,_arg,_ym,_dy);
      return(ret);
   }
   for(i=0;i<n;i++){
      ym[i]    = y1[i]+dy[i]*h2;
      y2[i]    = y2[i]+dy[i]*h3;
   }
/* THIRD SUB STEP */
   ret    = (*f)(DLink(_dy),DLink(_ym),DLink(_arg));
   if(ret->t){
      DLibera(ret);
   }
   else{
      libera7(_y1,_y2,_f,_h,_arg,_ym,_dy);
      return(ret);
   }
   for(i=0;i<n;i++){
      ym[i]    = y1[i]+dy[i]*h1;
      y2[i]    = y2[i]+dy[i]*h3;
   }
/* FOURTH SUB STEP */
   ret    = (*f)(DLink(_dy),DLink(_ym),DLink(_arg));
   if(ret->t){
      DLibera(ret);
   }
   else{
      libera7(_y1,_y2,_f,_h,_arg,_ym,_dy);
      return(ret);
   }
   for(i=0;i<n;i++){
      y2[i]    = y2[i]+dy[i]*h6;
   }
/* FREE VARIABLES AND RETURN */
   DLibera(_y1); DLibera(_f); DLibera(_h); 
   DLibera(_arg); DLibera(_ym); DLibera(_dy); 
   return(_y2);
}
/*C*/


