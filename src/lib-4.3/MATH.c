/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_char1();
D*_int1();
D*_real1();
D*_double1();
D*_round1();
D*_floor1();
D*_ceil1();
D*_fabs1();
D*_exp1();
D*_log1();
D*_log101();
D*_sqrt1();
D*_erf1();
D*_erfc1();
D*_lgamma1();
D*_sin1();
D*_cos1();
D*_tan1();
D*_asin1();
D*_acos1();
D*_atan1();
D*_sinh1();
D*_cosh1();
D*_tanh1();
D*_asinh1();
D*_acosh1();
D*_atanh1();
D*_hypot2();
D*_atan22();
D*_j01();
D*_j11();
D*_jn2();
D*_y01();
D*_y11();
D*_yn2();
D*_random1();
D*_acc1();
D*_sum1();
D*_mul1();
D*_dif1();
D*_max1();
D*_min1();


/*C*/
D *_char1(a)  D *a; { return(__char1(a)); }
/*C*/


/*C*/
D *_int1(a)  D *a; { return(__int1(a)); }
/*C*/


/*C*/
D *_real1(a)  D *a; { return(__real1(a)); }
/*C*/


/*C*/
D *_double1(a)  D *a; { return(__double1(a)); }
/*C*/


/*C*/
D *_round1(a)  D *a; { return(__round1(a)); }
/*C*/


/*C*/

#include <math.h>

#define OPERACIONUNARIA(name,routine)                               \
D *name(a)                                                          \
D *a;                                                               \
{                                                                   \
   D *res;int i;                                                    \
   if(!DRun)return(a);                                              \
   if(a->t!=D_TIPO_DOUBLE){                                         \
      a=__real1(a);                                                 \
      if(!DRun){                                                    \
         DError("OperacionUnaria");                                 \
         return(a);                                                 \
      }                                                             \
      {                                                             \
         res=DCreaReal(a->n);                                       \
         for(i=0;i<a->n;i++)res->p.r[i]=routine((double)a->p.r[i]); \
      }                                                             \
   }                                                                \
   else{                                                            \
      res=DCreaDouble(a->n);                                        \
      for(i=0;i<a->n;i++)res->p.d[i]=routine((double)a->p.d[i]);    \
   }                                                                \
   DLibera(a);return(res);                                          \
}

#define OPERACIONBINARIA(name,routine)                              \
D *name(a,b)                                                        \
D *a,*b;                                                            \
{                                                                   \
   int n,i1,i2,fdouble;                                             \
   D *res; int i;                                                   \
   if(!DRun){DLibera(a);return(b);}                                 \
   if(a->t==D_TIPO_DOUBLE||b->t==D_TIPO_DOUBLE){                    \
      a=__double1(a);  b=__double1(b);    fdouble=1;                \
   }                                                                \
   else{                                                            \
      a=__real1(a);  b=__real1(b);        fdouble=0;                \
   }                                                                \
   if(!DRun){                                                       \
      DError("OperacionBinaria");                                   \
      DLibera(a);return(b);                                         \
   }                                                                \
   if(a->n==1){                                                     \
      if(b->n==1){n=1;i1=0;i2=0;}                                   \
      else       {n=b->n;i1=0;i2=1;}                                \
   }                                                                \
   else{                                                            \
      if(b->n==1){n=a->n;i1=1;i2=0;}                                \
      else if(a->n==b->n){n=a->n;i1=1;i2=1;}                        \
      else{                                                         \
         DError("OperacionBinaria : Bad cardinal");                 \
         DLibera(a);return(b);                                      \
      }                                                             \
   }                                                                \
   if(fdouble){                                                     \
      res=DCreaDouble(n);                                           \
      for(i=0;i<n;i++){                                             \
         res->p.d[i]=routine(a->p.d[i*i1],b->p.d[i*i2]);            \
      }                                                             \
   }                                                                \
   else {                                                           \
      res=DCreaReal(n);                                             \
      for(i=0;i<n;i++){                                             \
         res->p.r[i]=routine(a->p.r[i*i1],b->p.r[i*i2]);            \
      }                                                             \
   }                                                                \
   DLibera(a);DLibera(b);return(res);                               \
}

#define OPERACIONBESSEL(name,routine)                               \
D *name(a,b)                                                        \
D *a,*b;                                                            \
{                                                                   \
   int n,i1,i2;                                                     \
   D *res; int i;                                                   \
   if(!DRun){DLibera(a);return(b);}                                 \
   a=__int1(a);                                                     \
   if(b->t!=D_TIPO_DOUBLE) __real1(b);                              \
   if(!DRun){                                                       \
      DError("OperacionBessel");                                    \
      DLibera(a);return(b);                                         \
   }                                                                \
   if(a->n==1){                                                     \
      if(b->n==1){n=1;i1=0;i2=0;}                                   \
      else       {n=b->n;i1=0;i2=1;}                                \
   }                                                                \
   else{                                                            \
      if(b->n==1){n=a->n;i1=1;i2=0;}                                \
      else if(a->n==b->n){n=a->n;i1=1;i2=1;}                        \
      else{                                                         \
         DError("OperacionBessel : Bad cardinal");                  \
         DLibera(a);return(b);                                      \
      }                                                             \
   }                                                                \
   if(b->t==D_TIPO_DOUBLE){                                         \
      res=DCreaDouble(n);                                           \
      for(i=0;i<n;i++){                                             \
         res->p.d[i]=routine(a->p.i[i*i1],b->p.d[i*i2]);            \
      }                                                             \
   }                                                                \
   else{                                                            \
      res=DCreaReal(n);                                             \
      for(i=0;i<n;i++){                                             \
         res->p.r[i]=routine(a->p.i[i*i1],b->p.r[i*i2]);            \
      }                                                             \
   }                                                                \
   DLibera(a);DLibera(b);return(res);                               \
}

/*C*/


/*C*/

OPERACIONUNARIA(_floor1,floor)

/*C*/


/*C*/

OPERACIONUNARIA(_ceil1,ceil)

/*C*/


/*C*/

OPERACIONUNARIA(_fabs1,fabs)

/*C*/


/*C*/

OPERACIONUNARIA(_exp1,exp)

/*C*/


/*C*/

OPERACIONUNARIA(_log1,log)

/*C*/


/*C*/

OPERACIONUNARIA(_log101,log10)

/*C*/


/*C*/

OPERACIONUNARIA(_sqrt1,sqrt)

/*C*/


/*C*/

OPERACIONUNARIA(_erf1,erf)

/*C*/


/*C*/

OPERACIONUNARIA(_erfc1,erfc)

/*C*/


/*C*/

#ifdef IRIX
double lgamma();
#endif

OPERACIONUNARIA(_lgamma1,lgamma)

/*C*/


/*C*/

OPERACIONUNARIA(_sin1,sin)

/*C*/


/*C*/

OPERACIONUNARIA(_cos1,cos)

/*C*/


/*C*/

OPERACIONUNARIA(_tan1,tan)

/*C*/


/*C*/

OPERACIONUNARIA(_asin1,asin)

/*C*/


/*C*/

OPERACIONUNARIA(_acos1,acos)

/*C*/


/*C*/

OPERACIONUNARIA(_atan1,atan)

/*C*/


/*C*/

OPERACIONUNARIA(_sinh1,sinh)

/*C*/


/*C*/

OPERACIONUNARIA(_cosh1,cosh)

/*C*/


/*C*/

OPERACIONUNARIA(_tanh1,tanh)

/*C*/


/*C*/

OPERACIONUNARIA(_asinh1,asinh)

/*C*/


/*C*/

OPERACIONUNARIA(_acosh1,acosh)

/*C*/


/*C*/

OPERACIONUNARIA(_atanh1,atanh)

/*C*/


/*C*/

OPERACIONBINARIA(_hypot2,hypot)

/*C*/


/*C*/

OPERACIONBINARIA(_atan22,atan2)

/*C*/


/*C*/

OPERACIONUNARIA(_j01,j0)

/*C*/


/*C*/

OPERACIONUNARIA(_j11,j1)

/*C*/


/*C*/

OPERACIONBESSEL(_jn2,jn)

/*C*/


/*C*/

OPERACIONUNARIA(_y01,y0)

/*C*/


/*C*/

OPERACIONUNARIA(_y11,y1)

/*C*/


/*C*/

OPERACIONBESSEL(_yn2,yn)

/*C*/


/*C*/

double drand48();

D *_random1(n)
D *n;
{
   D *res;
   int i;
   if(!DRun)return(n);
   n=__int1(n);
   if(!DRun){
      DError("random");
      return(n);
   }
   if(n->n!=1){
      DError("random : bad argument");
      return(n);
   }
   if(n->p.i[0]<0){
      DError("random : bad argument");
      return(n);
   }
   res=DCreaReal(n->p.i[0]);
   for(i=0;i<res->n;i++){
      res->p.r[i]=drand48();
   }
   DLibera(n);return(res);
}

/*C*/


/*C*/

#include <string.h>

D *_acc1(a) D *a;
{
   D *res;int i;
   if(!DRun)return(a);
   if(a->t!=D_TIPO_DOUBLE)a=__real1(a);
   if(!DRun){
      DError("acc");
      return(a);
   }
   if(a->n==0){
      DError("acc : arg of zero lenght");
      return(a);
   }
   if(a->t==D_TIPO_DOUBLE){
      res=DCreaDouble(a->n);
      res->p.d[0]=a->p.d[0];
      for(i=1;i<a->n;i++){
         res->p.d[i]=res->p.d[i-1]+a->p.d[i];
      }
   }
   else{
      res=DCreaReal(a->n);
      res->p.r[0]=a->p.r[0];
      for(i=1;i<a->n;i++){
         res->p.r[i]=res->p.r[i-1]+a->p.r[i];
      }
   }
   DLibera(a); return(res);
}

/*C*/


/*C*/

D *_sum1(a) D *a;
{
   D *res;int i;
   if(!DRun)return(a);
   if(a->t!=D_TIPO_DOUBLE)a=__real1(a);
   if(!DRun){
      DError("sum");
      return(a);
   }
   if(a->n==0){
      DLibera(a);
      return(DReal(0.));
   }
   if(a->t==D_TIPO_DOUBLE){
      double t=0;
      for(i=0;i<a->n;i++)t+=a->p.d[i];
      res=DDouble(t);
   }
   else{
      real t=0;
      for(i=0;i<a->n;i++)t+=a->p.r[i];
      res=DReal(t);
   }
   DLibera(a); return(res);
}

/*C*/


/*C*/

D *_mul1(a) D *a;
{
   D *res;int i;
   if(!DRun)return(a);
   if(a->t!=D_TIPO_DOUBLE)a=__real1(a);
   if(!DRun){
      DError("mul");
      return(a);
   }
   if(a->n==0){
      DError("mul : arg of zero lenght");
      return(a);
   }
   if(a->t==D_TIPO_DOUBLE){
      double t=1;
      for(i=0;i<a->n;i++)t*=a->p.d[i];
      res=DDouble(t);
   }
   else{
      real t=1;
      for(i=0;i<a->n;i++)t*=a->p.r[i];
      res=DReal(t);
   }
   DLibera(a); return(res);
}

/*C*/


/*C*/

D *_dif1(a) D *a;
{
   D *res;int i;
   if(!DRun)return(a);
   if(a->t!=D_TIPO_DOUBLE)a=__real1(a);
   if(!DRun){
      DError("dif");
      return(a);
   }
   if(a->n<2){
      DError("dif : arg of zero lenght");
      return(a);
   }
   if(a->t==D_TIPO_DOUBLE){
      res=DCreaDouble(a->n-1);
      for(i=0;i<a->n-1;i++)res->p.d[i]=a->p.d[i+1]-a->p.d[i];
   }
   else{
      res=DCreaReal(a->n-1);
      for(i=0;i<a->n-1;i++)res->p.r[i]=a->p.r[i+1]-a->p.r[i];
   }
   DLibera(a); return(res);
}

/*C*/


/*C*/

D *_max1(a) D *a;
{
   D *res;int i;
   if(!DRun)return(a);
   if(a->t!=D_TIPO_DOUBLE)a=__real1(a);
   if(!DRun){
      DError("max");
      return(a);
   }
   if(a->n==0){
      DError("max : arg of zero lenght");
      return(a);
   }
   if(a->t==D_TIPO_DOUBLE){
      double t;
      t=a->p.d[0];
      for(i=1;i<a->n;i++)t=a->p.d[i]>t?a->p.d[i]:t;
      res=DDouble(t);
   }
   else{
      real t;
      t=a->p.r[0];
      for(i=1;i<a->n;i++)t=a->p.r[i]>t?a->p.r[i]:t;
      res=DReal(t);
   }
   DLibera(a); return(res);
}

/*C*/


/*C*/

D *_min1(a) D *a;
{
   D *res;int i;
   if(!DRun)return(a);
   if(a->t!=D_TIPO_DOUBLE)a=__real1(a);
   if(!DRun){
      DError("min");
      return(a);
   }
   if(a->n==0){
      DError("min : arg of zero lenght");
      return(a);
   }
   if(a->t==D_TIPO_DOUBLE){
      double t;
      t=a->p.d[0];
      for(i=1;i<a->n;i++)t=a->p.d[i]<t?a->p.d[i]:t; 
      res=DDouble(t);
   }
   else{
      real t;
      t=a->p.r[0];
      for(i=1;i<a->n;i++)t=a->p.r[i]<t?a->p.r[i]:t; 
      res=DReal(t);
   }
   DLibera(a); return(res);
}

/*C*/


