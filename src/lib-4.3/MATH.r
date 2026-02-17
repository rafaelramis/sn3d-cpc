$$=char() c=library
$$    c=char(v)
$$
$$    Convert a vector to character.

char(a);

/*C*/
D *_char1(a)  D *a; { return(__char1(a)); }
/*C*/

$$=int() c=library
$$    i=int(v)
$$
$$    Convert a vector to integer.

int(a);

/*C*/
D *_int1(a)  D *a; { return(__int1(a)); }
/*C*/

$$=real() c=library
$$    r=real(v)
$$
$$    Convert a vector to real.

real(a);

/*C*/
D *_real1(a)  D *a; { return(__real1(a)); }
/*C*/

$$=double() c=library
$$    r=double(v)
$$
$$    Convert a vector to double.

double(a);

/*C*/
D *_double1(a)  D *a; { return(__double1(a)); }
/*C*/

$$=round() c=library
$$    i=round(v)
$$
$$    Rounds a vector to the nearest integer.

round(a);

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

$$=floor() c=library
$$    a=floor(b)
$$
$$    Vector routine. a[i] = smallest integer greather or equal to b[i]  

floor(a);

/*C*/

OPERACIONUNARIA(_floor1,floor)

/*C*/

$$=ceil() c=library
$$    a=ceil(b)
$$
$$    Vector routine. a[i] = bigest integer less or equal to b[i]  

ceil(a);

/*C*/

OPERACIONUNARIA(_ceil1,ceil)

/*C*/

$$=fabs() c=library
$$    a=fabs(b)
$$
$$    Vector routine. a[i] = absolute value of b[i]

fabs(a);

/*C*/

OPERACIONUNARIA(_fabs1,fabs)

/*C*/

$$=exp() c=library
$$    a=exp(b)
$$
$$    Vector routine. a[i] = exponential of b[i]

exp(a);

/*C*/

OPERACIONUNARIA(_exp1,exp)

/*C*/

$$=log() c=library
$$    a=log(b)
$$
$$    Vector routine. a[i] = natural logarithm of b[i]

log(a);

/*C*/

OPERACIONUNARIA(_log1,log)

/*C*/

$$=log10() c=library
$$    a=log10(b)
$$
$$    Vector routine. a[i] = decimal logarithm of b[i]

log10(a);

/*C*/

OPERACIONUNARIA(_log101,log10)

/*C*/

$$=sqrt() c=library
$$    a=sqrt(b)
$$
$$    Vector routine. a[i] = square root of b[i]  

sqrt(a);

/*C*/

OPERACIONUNARIA(_sqrt1,sqrt)

/*C*/

$$=erf() c=library
$$    a=erf(b)
$$
$$    Vector routine. a[i] = error function of b[i]

erf(a);

/*C*/

OPERACIONUNARIA(_erf1,erf)

/*C*/

$$=erfc() c=library
$$    a=erfc(b)
$$
$$    Vector routine. a[i] = 1 - error function of b[i]

erfc(a); 

/*C*/

OPERACIONUNARIA(_erfc1,erfc)

/*C*/

$$=lgamma() c=library
$$    a=lgamma(b)
$$
$$    Vector routine. a[i] = log gamma function of b[i]

lgamma(a);

/*C*/

#ifdef IRIX
double lgamma();
#endif

OPERACIONUNARIA(_lgamma1,lgamma)

/*C*/

$$=sin() c=library
$$    a=sin(b)
$$
$$    Vector routine. a[i] = sin of b[i]  

sin(a);

/*C*/

OPERACIONUNARIA(_sin1,sin)

/*C*/

$$=cos() c=library
$$    a=cos(b)
$$
$$    Vector routine. a[i] = cos of b[i]  

cos(a);

/*C*/

OPERACIONUNARIA(_cos1,cos)

/*C*/

$$=tan() c=library
$$    a=tan(b)
$$
$$    Vector routine. a[i] = tan of b[i]  

tan(a);

/*C*/

OPERACIONUNARIA(_tan1,tan)

/*C*/

$$=asin() c=library
$$    a=asin(b)
$$
$$    Vector routine. a[i] = arc sin of b[i]  

asin(a);

/*C*/

OPERACIONUNARIA(_asin1,asin)

/*C*/

$$=acos() c=library
$$    a=acos(b)
$$
$$    Vector routine. a[i] = arc cos of b[i]  

acos(a);

/*C*/

OPERACIONUNARIA(_acos1,acos)

/*C*/

$$=atan() c=library
$$    a=atan(b)
$$
$$    Vector routine. a[i] = arc tan of b[i]  

atan(a);

/*C*/

OPERACIONUNARIA(_atan1,atan)

/*C*/

$$=sinh() c=library
$$    a=sinh(b)
$$
$$    Vector routine. a[i] = hyperbolic sin of b[i]  

sinh(a);

/*C*/

OPERACIONUNARIA(_sinh1,sinh)

/*C*/

$$=cosh() c=library
$$    a=cosh(b)
$$
$$    Vector routine. a[i] = hyperbolic cos of b[i]  

cosh(a);

/*C*/

OPERACIONUNARIA(_cosh1,cosh)

/*C*/

$$=tanh() c=library
$$    a=tanh(b)
$$
$$    Vector routine. a[i] = hyperbolic tan of b[i]  

tanh(a);

/*C*/

OPERACIONUNARIA(_tanh1,tanh)

/*C*/

$$=asinh() c=library
$$    a=asinh(b)
$$
$$    Vector routine. a[i] = hyperbolic arc sin of b[i]  

asinh(a);

/*C*/

OPERACIONUNARIA(_asinh1,asinh)

/*C*/

$$=acosh() c=library
$$    a=acosh(b)
$$
$$    Vector routine. a[i] = hyperbolic arc cos of b[i]  

acosh(a);

/*C*/

OPERACIONUNARIA(_acosh1,acosh)

/*C*/

$$=atanh() c=library
$$    a=atanh(b)
$$
$$    Vector routine. a[i] = hyperbolic arc tan of b[i]  

atanh(a);

/*C*/

OPERACIONUNARIA(_atanh1,atanh)

/*C*/

$$=hypot() c=library
$$    r=hypot(x,y)
$$
$$    Vector routine. r[i] = sqrt( x[i]^2 + y[i]^2 )

hypot(a,b);

/*C*/

OPERACIONBINARIA(_hypot2,hypot)

/*C*/

$$=atan2() c=library
$$    r=atan2(y,x)
$$
$$    Vector routine. r[i] = atan2( y[i] , x[i] )

atan2(a,b);

/*C*/

OPERACIONBINARIA(_atan22,atan2)

/*C*/

$$=j0() c=library
$$    y=j0(x)
$$
$$    Vector routine. y[i] = j0( x[i] )

j0(a);

/*C*/

OPERACIONUNARIA(_j01,j0)

/*C*/

$$=j1() c=library
$$    y=j1(x)
$$
$$    Vector routine. y[i] = j1( x[i] )

j1(a);

/*C*/

OPERACIONUNARIA(_j11,j1)

/*C*/

$$=jn() c=library
$$    y=jn(n,x)
$$
$$    Vector routine. y[i] = jn( n[i], x[i] )

jn(a,b);

/*C*/

OPERACIONBESSEL(_jn2,jn)

/*C*/

$$=y0() c=library
$$    y=y0(x)
$$
$$    Vector routine. y[i] = y0( x[i] )

y0(a);

/*C*/

OPERACIONUNARIA(_y01,y0)

/*C*/

$$=y1() c=library
$$    y=y1(x)
$$
$$    Vector routine. y[i] = y1( x[i] )

y1(a);

/*C*/

OPERACIONUNARIA(_y11,y1)

/*C*/

$$=yn() c=library
$$    y=yn(n,x)
$$
$$    Vector routine. y[i] = yn( n[i], x[i] )

yn(a,b);

/*C*/

OPERACIONBESSEL(_yn2,yn)

/*C*/

$$=random() c=library
$$    r=random(n)
$$
$$    Returns n random numbers in the range from 0 to 1

random(a);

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

$$=acc() c=library
$$    b=acc(a) 
$$
$$    "a" is vector. "b" is a vector with same number of elements such that
$$    b[1]=a[1], b[2]=a[1]+a[2], b[3]=a[1]+a[2]+a{3], ...

acc(a);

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

$$=sum() c=library
$$    s=sum(a)
$$
$$    returns the sum of the elements in vector "a".

sum(a);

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

$$=mul() c=library
$$     p=mul(a)
$$
$$     returns the product of elements in vector "a" (#a>0)

mul(a);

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

$$=dif() c=library
$$     p=dif(a)
$$
$$     returns the differences of elements in vector "a" (#a>=2)
$$     (a[2]-a[1]):(a[3]-a[2]),...

dif(a);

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

$$=max() c=library
$$     m=max(a)
$$
$$     returns the greatest element in vector "a" (#a>0)

max(a);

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

$$=min() c=library
$$      m=min(a)
$$
$$      returns the smallest element in veator "a" (#a>0)

min(a);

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
