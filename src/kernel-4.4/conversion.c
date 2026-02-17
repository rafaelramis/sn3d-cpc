/*PMQQG*/
#include "D.h"
/*C*/

#include <math.h>

/*
$$=_char() 
$$    b=_char(a)
$$
$$    convert numerical array to type character (byte)
*/

D *__char1(a) D *a;
{
   if(!DRun)return(a);
   {
      int i;
      D *res;
      switch (a->t) {
      case D_TIPO_CHAR :
         res=DLink(a);
         break;
      case D_TIPO_INT :
         res=DCreaChar(a->n);
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.i[i];
         break;
      case D_TIPO_REAL :
         res=DCreaChar(a->n);
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.r[i];
         break;
      case D_TIPO_DOUBLE :
         res=DCreaChar(a->n);
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.d[i];
         break;
      default :
         DError("_char : bad type");
         res=DCreaNulo();
      }
      DLibera(a);
      return(res);
   }
}

/*
$$=_int()
$$    b=_int(a)
$$
$$    convert numerical vector to type integer
*/

D *__int1(a) D *a;
{
   if(!DRun)return(a);
   {
      int i;
      D *res;
      switch (a->t) {
      case D_TIPO_CHAR :
         res=DCreaInt(a->n);
         for(i=0;i<a->n;i++)res->p.i[i]=a->p.c[i];
         break;
      case D_TIPO_INT :
         res=DLink(a);
         break;
      case D_TIPO_REAL :
         res=DCreaInt(a->n);
         for(i=0;i<a->n;i++)res->p.i[i]=a->p.r[i];
         break;
      case D_TIPO_DOUBLE :
         res=DCreaInt(a->n);
         for(i=0;i<a->n;i++)res->p.i[i]=a->p.d[i];
         break;
      default :
         DError("_int : bad type");
         res=DCreaNulo();
      }
      DLibera(a);
      return(res);
   }
}

/*
$$=_real()
$$    b=_real(a)
$$
$$    convert numerical vector to type real (typically 4 bytes)
*/

D *__real1(a) D *a;
{
   if(!DRun)return(a);
   {
      int i;
      D *res;
      switch (a->t) {
      case D_TIPO_CHAR :
         res=DCreaReal(a->n);
         for(i=0;i<a->n;i++)res->p.r[i]=a->p.c[i];
         break;
      case D_TIPO_INT :
         res=DCreaReal(a->n);
         for(i=0;i<a->n;i++)res->p.r[i]=a->p.i[i];
         break;
      case D_TIPO_REAL :
         res=DLink(a);
         break;
      case D_TIPO_DOUBLE :
         res=DCreaReal(a->n);
         for(i=0;i<a->n;i++)res->p.r[i]=a->p.d[i];
         break;
      default :
         DError("_real: bad type");
         res=DCreaNulo();
      }
      DLibera(a);
      return(res);
   }
}

/*
$$=_double()
$$    b=_double(a)
$$
$$    convert numerical vector to type double (typically 8 bytes)
*/

D *__double1(a) D *a;
{
   if(!DRun)return(a);
   {
      int i;
      D *res;
      switch (a->t) {
      case D_TIPO_CHAR :
         res=DCreaDouble(a->n);
         for(i=0;i<a->n;i++)res->p.d[i]=a->p.c[i];
         break;
      case D_TIPO_INT :
         res=DCreaDouble(a->n);
         for(i=0;i<a->n;i++)res->p.d[i]=a->p.i[i];
         break;
      case D_TIPO_REAL :
         res=DCreaDouble(a->n);
         for(i=0;i<a->n;i++)res->p.d[i]=a->p.r[i];
         break;
      case D_TIPO_DOUBLE :
         res=DLink(a);
         break;
      default :
         DError("_double: bad type");
         res=DCreaNulo();
      }
      DLibera(a);
      return(res);
   }
}

/*
$$=_round()
$$    b=_round(a)
$$
$$    convert numerical vector to type integer
$$    returns the nearest integer
*/

D *__round1(a) D *a;
{
   if(!DRun)return(a);
   {
      int i;
      D *res;
      switch (a->t) {
      case D_TIPO_CHAR :
         res=DCreaInt(a->n);
         for(i=0;i<a->n;i++)res->p.i[i]=a->p.c[i];
         break;
      case D_TIPO_INT :
         res=DLink(a);
         break;
      case D_TIPO_REAL :
         res=DCreaInt(a->n);
         for(i=0;i<a->n;i++)res->p.i[i]=floor(a->p.r[i]+0.5);
         break;
      case D_TIPO_DOUBLE :
         res=DCreaInt(a->n);
         for(i=0;i<a->n;i++)res->p.i[i]=floor(a->p.d[i]+0.5);
         break;
      default :
         DError("_round: bad type");
         res=DCreaNulo();
      }
      DLibera(a);
      return(res);
   }
}

/*
$$=_minus()
$$    b=_minus(a)
$$
$$    change sign of a numerical array
*/

D *__minus1(a) D *a;
{
   if(!DRun)return(a);
   {
      D *res;int i;
      switch (a->t) {
      case D_TIPO_CHAR :
         res=DCreaChar(a->n);
         for(i=0;i<a->n;i++)res->p.c[i]= -a->p.c[i];
         break;
      case D_TIPO_INT :
         res=DCreaInt(a->n);
         for(i=0;i<a->n;i++)res->p.i[i]= -a->p.i[i];
         break;
      case D_TIPO_REAL :
         res=DCreaReal(a->n);
         for(i=0;i<a->n;i++)res->p.r[i]= -a->p.r[i];
         break;
      case D_TIPO_DOUBLE :
         res=DCreaDouble(a->n);
         for(i=0;i<a->n;i++)res->p.d[i]= -a->p.d[i];
         break;
      default :
         DError("_minus : bad type");
         return(a);
         break;
      }
      DLibera(a);return(res);
   }
}

/*
$$=_eq_zero()
$$    b=_eq_zero(a)
$$
$$    Returns a byte array (character array) with ones at the positions
$$    where the values of numerical array 'a' are zero
*/

D *__eq_zero1(a) D *a;
{
   if(!DRun)return(a);
   {
      D *res;int i;
      res=DCreaChar(a->n);
      switch (a->t) {
      case D_TIPO_CHAR :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.c[i]==0;
         break;
      case D_TIPO_INT :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.i[i]==0;
         break;
      case D_TIPO_REAL :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.r[i]==0.;
         break;
      case D_TIPO_DOUBLE :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.d[i]==0.;
         break;
      default :
         DError("_eq_zero : bad type");
         break;
      }
      DLibera(a);return(res);
   }
}
 
/*
$$=_ne_zero()
$$    b=_ne_zero(a)
$$
$$    Returns a byte array (character array) with ones at the positions
$$    where the values of numerical array 'a' are non zero
*/

D *__ne_zero1(a) D *a;
{
   if(!DRun)return(a);
   {
      D *res;int i;
      res=DCreaChar(a->n);
      switch (a->t) {
      case D_TIPO_CHAR :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.c[i]!=0;
         break;
      case D_TIPO_INT :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.i[i]!=0;
         break;
      case D_TIPO_REAL :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.r[i]!=0.;
         break;
      case D_TIPO_DOUBLE :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.d[i]!=0.;
         break;
      default :
         DError("_ne_zero : bad type");
         break;
      }
      DLibera(a);return(res);
   }
}

/*
$$=_ge_zero()
$$    b=_ge_zero(a)
$$
$$    Returns a byte array (character array) with ones at the positions
$$    where the values of numerical array 'a' are greater of equal to zero
*/

D *__ge_zero1(a) D *a;
{
   if(!DRun)return(a);
   {
      D *res;int i;
      res=DCreaChar(a->n);
      switch (a->t) {
      case D_TIPO_CHAR :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.c[i]>=0;
         break;
      case D_TIPO_INT :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.i[i]>=0;
         break;
      case D_TIPO_REAL :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.r[i]>=0.;
         break;
      case D_TIPO_DOUBLE :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.d[i]>=0.;
         break;
      default :
         DError("_ge_zero : bad type");
         break;
      }
      DLibera(a);return(res);
   }
}

/*
$$=_gt_zero()
$$    b=_gt_zero(a)
$$
$$    Returns a byte array (character array) with ones at the positions
$$    where the values of numerical array 'a' are greater than zero
*/

D *__gt_zero1(a) D *a;
{
   if(!DRun)return(a);
   {
      D *res;int i;
      res=DCreaChar(a->n);
      switch (a->t) {
      case D_TIPO_CHAR :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.c[i]>0;
         break;
      case D_TIPO_INT :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.i[i]>0;
         break;
      case D_TIPO_REAL :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.r[i]>0.;
         break;
      case D_TIPO_DOUBLE :
         for(i=0;i<a->n;i++)res->p.c[i]=a->p.d[i]>0.;
         break;
      default :
         DError("_gt_zero : bad type");
         break;
      }
      DLibera(a);return(res);
   }
}
/*C*/
