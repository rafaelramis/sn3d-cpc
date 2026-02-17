/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_pos1();
D*_copy1();
D*_rcopy1();
D*_join1();
D*_split3();
D*_cut_first1();
D*_cut_last1();
D*_separa2();
D*_divide2();
D*_ListToLine2();
D*_XYFormat2();


/*C*/

#include <string.h>

D *_pos1(a) D *a;
{
   if(!DRun)return(a);
   a=__int1(a);
   if(!DRun){
      DError("pos");
      return(a);
   }
   {
      D *res; int i,c=0; int *ind;
      ind=(int*)DMalloc(a->n*sizeof(int)+1);
      for(i=0;i<a->n;i++){
         if(a->p.i[i]!=0)ind[c++]=i+1;
      }
      res=DCreaInt(c);
      if(c)memcpy((char*)(res->p.i),(char*)ind,c*sizeof(int));
      DFree(ind);DLibera(a);
      return(res);
   }
}

/*C*/


/*C*/

D *_copy1(a) D *a;
{
   if(a->t==D_TIPO_INT&&a->aux.c!=0)return(a);
   return(__copy1(a));
}

/*C*/


/*C*/

D *_rcopy1(a) D *a;
{
   if(!DRun)return(a);
   if(a->t>=D_TIPO_LISTA){
      D *res;int i;
      res=DCreaLista();
      for(i=0;i<a->n;i++){
         res=DInserta(res,_rcopy1(DLink(a->p.l[i])));
         if(!DRun){
            DError("rcopy");
            break;
         }
      }
      DLibera(a);
      return(res);
   }
   return(_copy1(a));
}

/*C*/


/*C*/

D *_join1(l) D *l;
{
   if(!DRun)return(l);
   if(l->t<D_TIPO_LISTA){
      DError("join : arg is not a list");
      return(l);
   }
   if(l->n==0){
      DError("join : arg empty");
      return(l);
   }
   {
      D * res,*ele;
      int tmin,tmax,n,i,j,t;
      n=l->p.l[0]->n;
      tmin=tmax=l->p.l[0]->t;
      for(i=1;i<l->n;i++){
         t=l->p.l[i]->t;
         tmin=t<tmin?t:tmin;
         tmax=t>tmax?t:tmax;
         n += l->p.l[i]->n;
      }
      if(tmin>=D_TIPO_CHAR&&tmax<=D_TIPO_DOUBLE){
         t=tmax; j=0;
         switch(t){
         case D_TIPO_CHAR:
            res=DCreaChar(n);
            for(i=0;i<l->n;i++){
               ele=__char1(DLink(l->p.l[i]));
               memcpy(res->p.c+j,ele->p.c,ele->n);
               j +=ele->n;
               DLibera(ele);
            }
            break;
         case D_TIPO_INT:
            res=DCreaInt(n);
            for(i=0;i<l->n;i++){
               ele=__int1(DLink(l->p.l[i]));
               memcpy(res->p.i+j,ele->p.i,ele->n*sizeof(int));
               j +=ele->n;
               DLibera(ele);
            }
            break;
         case D_TIPO_REAL:
            res=DCreaReal(n);
            for(i=0;i<l->n;i++){
               ele=__real1(DLink(l->p.l[i]));
               memcpy(res->p.r+j,ele->p.r,ele->n*sizeof(real));
               j +=ele->n;
               DLibera(ele);
            }
            break;
         case D_TIPO_DOUBLE:
            res=DCreaDouble(n);
            for(i=0;i<l->n;i++){
               ele=__double1(DLink(l->p.l[i]));
               memcpy(res->p.d+j,ele->p.d,ele->n*sizeof(double));
               j +=ele->n;
               DLibera(ele);
            }
            break;
         }
      }
      else if(tmax>=D_TIPO_LISTA&&tmin>=D_TIPO_LISTA){
         res=DCreaLista();
         for(i=0;i<l->n;i++){
            ele=l->p.l[i];
            for(j=0;j<ele->n;j++)DInserta(res,DLink(ele->p.l[j]));
         }
      }
      else{
         DError("join : bad element in list");
         return(l);
      }
      DLibera(l);return(res);
   }
}

/*C*/


/*C*/

D *_split3(t,i1,i2)
D *t,*i1,*i2;
{
   D *res;
   if(!DRun){DLibera(i1);DLibera(i2);return(t);}
   i1=__int1(i1);i2=__int1(i2);
   if(!DRun){
      DError("split");
      DLibera(i1);DLibera(i2);return(t);
   }
   if(i1->n!=i2->n){
      DError("split : arg2,arg3 have different number of elements");
      DLibera(i1);DLibera(i2);return(t);
   }
   {
      int j;
      res=DCreaLista();
      for(j=0;j<i1->n;j++){
         D *sub;
         int l,base,last;
         base=i1->p.i[j]-1;
         base=base<0?0:base;
         base=base>=t->n?t->n-1:base;
         last=i2->p.i[j]-1;
         last=last<0?0:last;
         last=last>=t->n?t->n-1:last;
         l=last-base+1;
         l=l<0?0:l;
         switch(t->t){
         case D_TIPO_CHAR :
            sub=DCreaChar(l);
            if(l>0) memcpy(sub->p.c,t->p.c+base,l);
            break;
         case D_TIPO_INT :
            sub=DCreaInt(l);
            if(l>0) memcpy(sub->p.c,t->p.c+base*sizeof(int),l*sizeof(int));
            break;
         case D_TIPO_REAL :
            sub=DCreaReal(l);
            if(l>0) memcpy(sub->p.c,t->p.c+base*sizeof(real),l*sizeof(real));
            break;
         case D_TIPO_DOUBLE :
            sub=DCreaDouble(l);
            if(l>0)
                memcpy(sub->p.c,t->p.c+base*sizeof(double),l*sizeof(double));
            break;
         default :
            if(t->t>=D_TIPO_LISTA){
               sub=DCreaLista();
               {
                  int k;
                  for(k=0;k<l;k++){
                     DInserta(sub,DLink(t->p.l[base+k]));
                  }
               }
            }
            else{
               DError("split : arg1 invalid type");
               DLibera(i1);DLibera(i2);DLibera(t);return(res);
            }
         }
         DInserta(res,sub);
      }
   }
   DLibera(i1);DLibera(i2);DLibera(t);return(res);
}

/*C*/


/*C*/

D *_cut_first1(a) D *a;
{
   int i;
   if(!DRun)return(a);
   if(a->n<1){
      DError("cut_first : too short");
      return(a);
   }
   a=__copy1(a);
   if(a->t==D_TIPO_CHAR){
      for(i=0;i<a->n;i++)a->p.c[i]=a->p.c[i+1];
      a->n--;
   }
   else if(a->t==D_TIPO_INT){
      a->n--;
      for(i=0;i<a->n;i++)a->p.i[i]=a->p.i[i+1];
   }
   else if(a->t==D_TIPO_REAL){
      a->n--;
      for(i=0;i<a->n;i++)a->p.r[i]=a->p.r[i+1];
   }
   else if(a->t==D_TIPO_DOUBLE){
      a->n--;
      for(i=0;i<a->n;i++)a->p.d[i]=a->p.d[i+1];
   }
   else if(a->t>=D_TIPO_LISTA){
      DLibera(a->p.l[0]);
      a->n--;
      for(i=0;i<a->n;i++)a->p.l[i]=a->p.l[i+1];
   }
   else{
      DError("cut_first : bad argument");
   }
   return(a);
}

/*C*/


/*C*/

D *_cut_last1(a) D *a;
{
   if(!DRun)return(a);
   if(a->n<1){
      DError("cut_first : too short");
      return(a);
   }
   a=__copy1(a);
   a->n--;
   if(a->t==D_TIPO_CHAR)  a->p.c[a->n]=0;
   if(a->t>=D_TIPO_LISTA) DLibera(a->p.l[a->n]);
   return(a);
}

/*C*/


#define FREE_LOCALS {int i;for(i=0;i<8;i++)F(v[i]);F(a0);F(a1);}
D*_separa2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[8];static D*c[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DInt(1);
static_count+=4;
ivez=0;}
{int i;for(i=0;i<8;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Mul(DLink(a0),C(0))));
F(DAsigna(v+1,GetSize(DLink(a1))));
for(
F(DAsigna(v+2,C(1)));
DRun&&DTest(Ge(V(1),V(2)));
F(DAsigna(v+2,Add(V(2),C(1)))))
{
F(DAsigna(v+0,Or(V(0),Eq(DLink(a0),Extrae(DLink(a1),V(2))))));
}
F(DAsigna(v+3,Cat(C(1),V(0))));
F(DAsigna(v+4,Cat(V(0),C(1))));
F(DAsigna(v+5,And(V(3),Neg(V(4)))));
F(DAsigna(v+6,And(Neg(V(3)),V(4))));
F(DAsigna(v+7,_split3(DLink(a0),_pos1(V(5)),Sub(_pos1(V(6)),C(1)))));
if(DRun){D*r;
r=V(7);
FREE_LOCALS;return(r);}
if(!DRun)DError("separa");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/

D *_divide2(s,d) D*s,*d;
{
   D *res;
   char *buffer;
   int i,j;
   if(!DRun){DLibera(s);return(d);}
   if(s->t!=D_TIPO_CHAR||d->t!=D_TIPO_CHAR||d->n!=1){
      DError("divide: bad argument");
      DLibera(s);return(d);
   }
   buffer=DMalloc(s->n+1);
   res=DCreaLista();
   j=0;
   for(i=0;i<s->n;i++){
      if(s->p.c[i]==d->p.c[0]){
         buffer[j]=0;
         DInserta(res,DText(buffer));
         j=0;
      }
      else{
         buffer[j]=s->p.c[i];
         j++;
      }
   }
   buffer[j]=0;
   DInserta(res,DText(buffer));
   DFree(buffer);
   DLibera(s);DLibera(d);
   return(res);
}

/*C*/


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);F(a0);F(a1);}
D*_ListToLine2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[2];static D*c[4];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(0);
c[1]=DText("");
c[2]=DInt(1);
c[3]=DInt(2);
static_count+=8;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,GetSize(DLink(a0))));
if(DRun&&DTest(Eq(V(0),C(0))))
if(DRun){D*r;
r=C(1);
FREE_LOCALS;return(r);}
F(DAsigna(v+1,DCreaLista()));
F(Reinserta(V(1),Sub(Mul(To(C(2),V(0)),C(3)),C(2)),DLink(a0)));
F(Reinserta(V(1),Mul(To(C(2),Sub(V(0),C(2))),C(3)),DCreaLista1(DLink(a1))));
if(DRun){D*r;
r=_join1(V(1));
FREE_LOCALS;return(r);}
if(!DRun)DError("ListToLine");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


#define FREE_LOCALS {int i;for(i=0;i<2;i++)F(v[i]);F(a0);F(a1);}
D*_XYFormat2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[2];static D*c[2];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DInt(2);
static_count+=4;
ivez=0;}
{int i;for(i=0;i<2;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,Cat(DLink(a0),DLink(a1))));
F(DAsigna(v+1,Mul(To(C(0),GetSize(DLink(a0))),C(1))));
F(Reinserta(V(0),V(1),DLink(a1)));
F(Reinserta(V(0),Sub(V(1),C(0)),DLink(a0)));
if(DRun){D*r;
r=V(0);
FREE_LOCALS;return(r);}
if(!DRun)DError("XYFormat");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
D * _keyname1(D *a)
{
   D *res;
   if(!DRun)return(a);
   if(a->t<D_TIPO_LISTA){
      if(a->aux.c != NULL){
         res=DText(a->aux.c);
      }
      else{
         res=DText("unnamed");
      }
   }
   else{
      int i;
      res=DCreaLista();
      for(i=0;i<a->n;i++){
         DLibera(DInserta(DLink(res),_keyname1(DLink(a->p.l[i]))));
      }
   }
   DLibera(a);
   return(res);
}
/*C*/


