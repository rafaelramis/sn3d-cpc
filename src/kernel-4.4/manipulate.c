/*PMQQG*/
#include "D.h"
/*C*/

#include <math.h>
#include <string.h>

/*
$$=_to()
$$    c=_to(a,b)
$$
$$    a and b are converted to integer type, the integer vector
$$    a, a+1, a+2, ... , b-1, b is returned. If b<a, the vector is empty
*/

D *__to2(a,b) D *a,*b;
{
   if(!DRun){DLibera(b);return(a);}
   a=__int1(a);
   b=__int1(b);
   if(!DRun){
      DError("_to");
      DLibera(b);return(a);
   }
   if(a->n!=1||b->n!=1){
      DError("_to : bad argument");
      DLibera(b);return(a);
   }
   {
      D *res; int n1,n2,i;
      n1=a->p.i[0];
      n2=b->p.i[0];
      if(n1>n2){
         res=DCreaInt(0);
      }
      else {
         res=DCreaInt(n2-n1+1);
         for(i=0;i<n2-n1+1;i++)
            res->p.i[i]=i+n1;
      }
      DLibera(a);DLibera(b);
      return(res);
   }
}

/* 
$$=_reinsert()
$$   s=_reinsert(d,i,s)
$$   
$$   This routine sets some of the elements of an vector/list. 'd' is the
$$   destination. 'i' is a vector of indexes of elements to be changed 
$$   (converted to integer), 's' is a vector/list of elements to be inserted. 
$$   Either the number of elements in 's' and 'i' must be the same, or 's'
$$   must have only one element. The values of 'i' have to be positive. 
$$   If one of them is greather than the number of elements in 'd', 
$$   'd' is enlarged as necessary.
*/

#define escadena(a) ((a)->t>=D_TIPO_CHAR&&(a)->t<=D_TIPO_DOUBLE)
#define eslista(a) ((a)->t>=D_TIPO_LISTA)

#define RETORNO {DLibera(d);DLibera(i);return(s);}

D *__reinsert3(d,i,s) D *d,*i,*s;
{
   int jmin,jmax,j,incr;
   if(!DRun)RETORNO;
   i=__int1(i);
   if(!DRun){DError("_reinsert");RETORNO;}
   if(i->n!=s->n&&s->n!=1){
      DError("_reinsert : bad arguments");RETORNO;
   }
   if(i->n==0)RETORNO;
   {
      jmin=jmax=i->p.i[0];
      for(j=1;j<i->n;j++){
         jmin=i->p.i[j]<jmin?i->p.i[j]:jmin;
         jmax=i->p.i[j]>jmax?i->p.i[j]:jmax;
      }
   }
   if(jmin<=0){
      DError("_reinsert : negative value in arg2");RETORNO;
   }
   incr=s->n!=1;
   if(jmax>d->n)d=DAmplia(d,jmax);
   if(escadena(s)&&escadena(d)){
      switch(d->t){
      case D_TIPO_CHAR:
         s=__char1(s);
         if(!DRun){DError("_reinsert");RETORNO;}
         for(j=0;j<i->n;j++){
            d->p.c[i->p.i[j]-1]=s->p.c[incr?j:0];
         }
         break;
      case D_TIPO_INT:
         s=__int1(s);
         if(!DRun){DError("_reinsert");RETORNO;}
         for(j=0;j<i->n;j++){
            d->p.i[i->p.i[j]-1]=s->p.i[incr?j:0];
         }
         break;
      case D_TIPO_REAL:
         s=__real1(s);
         if(!DRun){DError("_reinsert");RETORNO;}
         for(j=0;j<i->n;j++){
            d->p.r[i->p.i[j]-1]=s->p.r[incr?j:0];
         }
         break;
      case D_TIPO_DOUBLE:
         s=__double1(s);
         if(!DRun){DError("_reinsert");RETORNO;}
         for(j=0;j<i->n;j++){
            d->p.d[i->p.i[j]-1]=s->p.d[incr?j:0];
         }
         break;
      }
      RETORNO;
   }
   if(eslista(s)&&eslista(d)){
      if(!DRun){DError("_reinsert");RETORNO;}
      for(j=0;j<i->n;j++){
           DLibera(d->p.l[i->p.i[j]-1]);
           d->p.l[i->p.i[j]-1]=DLink(s->p.l[incr?j:0]);
      }
      RETORNO;
   }
   DError("_reinsert : arg1 y arg3 types disagree");RETORNO;
}

#undef RETORNO

/*
$$=_extract()
$$   e=_extract(s,i) 
$$
$$   Extract elements of vector/list 's' with indexes given in vector 'i'
$$   (converted to integer). The type of 'e' is the same as the type of 's'
*/

#define RETORNO {DLibera(i);return(s);}

D *__extract2(s,i) D *s,*i;
{
   if(!DRun) RETORNO;
   i=__int1(i);
   if(!DRun){
      DError("_extract");
      RETORNO;
   }
   {
      D *res;
      int j,jmin,jmax;
      if(i->n>0){
         jmin=jmax=i->p.i[0];
         for(j=1;j<i->n;j++){
            jmin=i->p.i[j]<jmin?i->p.i[j]:jmin;
            jmax=i->p.i[j]>jmax?i->p.i[j]:jmax;
         }
      }
      else{
         jmin=1;
         jmax= -1;
      }
      if(jmin<1||jmax>s->n){
         DError("_extract : arg2 out of range");
         RETORNO;
      }
      if(eslista(s)){
         res=DCreaLista();
         res=DAmplia(res,i->n);
         for(j=0;j<i->n;j++){
            DLibera(res->p.l[j]);
            res->p.l[j]=DLink(s->p.l[i->p.i[j]-1]);
         }
         DLibera(s);DLibera(i);
         return(res);
      }
      else if(s->t==D_TIPO_CHAR){
         res=DCreaChar(i->n);
         for(j=0;j<i->n;j++){
            res->p.c[j]=s->p.c[i->p.i[j]-1];
         }
         DLibera(s);DLibera(i);
         return(res);
      }
      else if(s->t==D_TIPO_INT){
         res=DCreaInt(i->n);
         for(j=0;j<i->n;j++){
            res->p.i[j]=s->p.i[i->p.i[j]-1];
         }
         DLibera(s);DLibera(i);
         return(res);
      }
      else if(s->t==D_TIPO_REAL){
         res=DCreaReal(i->n);
         for(j=0;j<i->n;j++){
            res->p.r[j]=s->p.r[i->p.i[j]-1];
         }
         DLibera(s);DLibera(i);
         return(res);
      }
      else if(s->t==D_TIPO_DOUBLE){
         res=DCreaDouble(i->n);
         for(j=0;j<i->n;j++){
            res->p.d[j]=s->p.d[i->p.i[j]-1];
         }
         DLibera(s);DLibera(i);
         return(res);
      }
      DError("_extract : bad arg1");
      RETORNO;
   }
}

#undef RETORNO

/*
$$=_put_item()
$$   e=_put_item(l,i,e)
$$
$$   The element number 'i' of the r94-list 'l' is set to value 'e'. 
$$   If 'i' is larger than the number of elements in 'l', the size
$$   of 'l' is incremented. 'e' is returned.
*/

#define RETORNO {DLibera(l);DLibera(i);return(e);}

D *__put_item3(l,i,e) D *l,*i,*e;
{
   int pos;
   if(!DRun) RETORNO;
   if(!eslista(l)){
      DError("_put_item : arg1 is not a list");
      RETORNO;
   }
   i=__int1(i);
   if(!DRun||i->n!=1){
      DError("_put_item : bad arg2");
      RETORNO;
   }
   pos=i->p.i[0]-1;
   if(pos<0){
      DError("_put_item : bad arg2");
      RETORNO;
   }
   if(pos>=l->n)DAmplia(l,pos+1);
   DLibera(l->p.l[pos]);
   l->p.l[pos]=DLink(e);
   RETORNO;
}

#undef RETORNO

/*
$$=_get_item() 
$$    e=_get_item(l,i)
$$
$$    The element number 'i' of list 'l' is returned.
*/

#define RETORNO {DLibera(i);return(l);}

D *__get_item2(l,i) D *l,*i;
{
   D *res;
   int pos;
   if(!DRun) RETORNO;
   if(!eslista(l)){
      DError("_get_item : arg1 is not a list");
      RETORNO;
   }
   i=__int1(i);
   if(!DRun||i->n!=1){
      DError("_get_item : bad arg2");
      RETORNO;
   }
   pos=i->p.i[0]-1;
   if(pos<0||pos>=l->n){
      DError("_get_item : out of range arg2");
      RETORNO;
   }
   res=DLink(l->p.l[pos]);
   DLibera(l);DLibera(i);return(res);
}

#undef RETORNO

/*
$$=_copy()
$$    b=_copy(a)
$$
$$    Returns a copy (independent memory storage) of argument.
$$    In the case of a list only the references to elements are 
$$    copied not the elements selves !!
*/

D *__copy1(a) D *a;
{ 
   D *res;
   if(!DRun)return(a);
   if(a->l==1)return(a);
   switch(a->t){
   case D_TIPO_NULO:
      res=DCreaNulo();
      DLibera(a);return(res);
   case D_TIPO_CHAR:
      res=DCreaChar(a->n);
      memcpy(res->p.c,a->p.c,a->n);
      DLibera(a);return(res);
   case D_TIPO_INT:
      res=DCreaInt(a->n);
      memcpy((char*)(res->p.i),(char*)(a->p.i),a->n*sizeof(int));
      DLibera(a);return(res);
   case D_TIPO_REAL:
      res=DCreaReal(a->n);
      memcpy((char*)(res->p.r),(char*)(a->p.r),a->n*sizeof(real));
      DLibera(a);return(res);
   case D_TIPO_DOUBLE:
      res=DCreaDouble(a->n);
      memcpy((char*)(res->p.d),(char*)(a->p.d),a->n*sizeof(double));
      DLibera(a);return(res);
   case D_TIPO_FUNCION:
      res=DCreaFuncion(a->p.f,a->n);
      DLibera(a);return(res);
   default:
      break;
   }
   if(eslista(a)){
      int i;
      res=DCreaLista();
      res=DAmplia(res,a->n);
      for(i=0;i<a->n;i++){
         DLibera(res->p.l[i]);
         res->p.l[i]=DLink(a->p.l[i]);
      }
      res->t=a->t;
      res->free=a->free;
      DLibera(a);return(res);
   }
   DError("_copy : bad arg");
   return(a);
}

/*
$$=_cat() 
$$   c=_cat(a,b)
$$
$$   Both arguments are joined. If both are lists the result is a list.
$$   If both are vectors the result is vector. In that case, the type 
$$   is converter to the higher type of the arguments 
$$   (i.e., char < int < real < double)
*/

#define RETORNO {DLibera(b);return(a);}

D *__cat2(a,b) D *a,*b;
{
   if(!DRun) RETORNO;
   a=__copy1(a);
   if(!DRun){
      DError("_cat");
      RETORNO;
   }
   if(escadena(a)&&escadena(b)){
      int tipo,la;
      tipo=a->t>b->t?a->t:b->t;
      if(tipo==D_TIPO_INT){
         a=__int1(a);
         b=__int1(b);
      }
      else if(tipo==D_TIPO_REAL){
         a=__real1(a);
         b=__real1(b);
      }
      else if(tipo==D_TIPO_DOUBLE){
         a=__double1(a);
         b=__double1(b);
      }
      if(!DRun){
         DError("_cat");
         RETORNO;
      }
      la=a->n;
      a=DAmplia(a,a->n+b->n);
      switch(tipo){
      case D_TIPO_CHAR:
         memcpy(a->p.c+la,b->p.c,b->n);
         break;
      case D_TIPO_INT:
         memcpy((char*)(a->p.i+la),(char*)(b->p.i),b->n*sizeof(int));
         break;
      case D_TIPO_REAL:
         memcpy((char*)(a->p.r+la),(char*)(b->p.r),b->n*sizeof(real));
         break;
      case D_TIPO_DOUBLE:
         memcpy((char*)(a->p.d+la),(char*)(b->p.d),b->n*sizeof(double));
         break;
      }
      RETORNO;
   }
   if(eslista(a)&&eslista(b)){
      int la,i;
      la=a->n;
      a=DAmplia(a,a->n+b->n);
      for(i=0;i<b->n;i++){
         DLibera(a->p.l[la+i]);
         a->p.l[la+i]=DLink(b->p.l[i]);
      }
      RETORNO;
   }
   DError("_cat : incompatible args");
   RETORNO;
}
#undef RETORNO


/*
$$=_coma()
$$   b=_coma(a,b)
$$
$$   Returns the second argument. 
*/

D *__coma2(a,b) D *a,*b;
{
   DLibera(a);return(b);
}

/*
$$=_getsize()
$$  n=_getsize(a)
$$
$$  Returns the cardinal of 'a' (i.e., member 'n' of the D-structure)
$$  as an integer.
*/

D *__getsize1(a) D *a;
{
   D *res;
   if(!DRun)return(a);
   res=DInt(a->n);  
   DLibera(a);
   return(res);
}

/*
$$=_gettype()
$$  t=_gettype(a)
$$
$$  Returns the type of 'a' (i.e., member 't' of the D-structure) 
$$  as an integer.
*/

D *__gettype1(a) D *a;
{
   D *res;
   if(!DRun)return(a);
   res=DInt(a->t);  
   DLibera(a);
   return(res);
}

/*
$$=_setsize() c=kernel
$$   _setsize(a,n)
$$
$$   Set the size of 'a' (i.e., member 'n' of the D-structure) to 'n'.
$$   WARNING !! This function is dangerous and must be used with care.
*/

D *__setsize2(a,n) D *a,*n;
{
   if(!DRun){DLibera(n);return(a);}
   n=__int1(n);
   if(!DRun||n->n!=1){
      DError("_setsize : bad arg2");
      DLibera(n);return(a);
   }
   a->n=n->p.i[0];
   DLibera(n);return(a);
}

/*
$$=_settype()
$$   _settype(a,n)
$$
$$   Set the type of 'a' (i.e., member 't' of the D-structure) to 'n'.
$$   WARNING !! This function is dangerous and must be used with care.
*/

D *__settype2(a,n) D *a,*n;
{
   if(!DRun){DLibera(n);return(a);}
   n=__int1(n);
   if(!DRun||n->n!=1){
      DError("_settype : bad arg2");
      DLibera(n);return(a);
   }
   a->t=n->p.i[0];
   DLibera(n);return(a);
}

/*
$$=_lexeq()
$$   i=_lexeq(a,b)
$$
$$   Compares two character arrays and returns 1 if they are identical, and
$$   0 anothermays. If 'a' or 'b' are lists, the proccess is repeated 
$$   recursivelly, joining the results in a single vector.
*/

D *__lexeq2(a,b) D *a,*b;
{
   D *r;
   if(!DRun){DLibera(a);return(b);}
   if(a->t==D_TIPO_CHAR&&b->t==D_TIPO_CHAR){
      if(a->n==b->n){
         r=DInt(strncmp(a->p.c,b->p.c,a->n)==0);
      }
      else{
         r=DInt(0);
      }
      DLibera(a);DLibera(b);return(r);
   }
   if(a->t==D_TIPO_LISTA){
      int i;
      r=DCreaInt(0);
      for(i=0;i<a->n;i++){
         r=__cat2(r,__lexeq2(DLink(a->p.l[i]),DLink(b)));
      }
      DLibera(a);DLibera(b);return(r);
   }
   if(b->t==D_TIPO_LISTA){
      int i;
      r=DCreaInt(0);
      for(i=0;i<b->n;i++){
         r=__cat2(r,__lexeq2(DLink(a),DLink(b->p.l[i])));
      }
      DLibera(a);DLibera(b);return(r);
   }
   DError("_lexeq : bad arguments");
   DLibera(a);return(b);
}

/*
$$=_put_member()
$$   e=_put_member(o,id,e)
$$
$$   Inserts an element 'e' into object 'o' using 'id' as index.
$$   An 'object' is defined as a list whose first element is a 'directory',
$$   a list of D-structures.
$$   First, the memory adress of 'id' is compared with the address of elements
$$   in the directory. If a fit is found at position 'k', 'e' is inserted in
$$   position 'k+1', otherwise an error occurs.
*/

D *__put_member3(o,id,e) D *o,*id,*e;
{
   if(!DRun){
      DLibera(o);DLibera(id);return(e);
   }
   if(o->t<D_TIPO_LISTA){
      DError("_put_member : bad object, not a list");
      DLibera(o);DLibera(id);return(e);
   }
   if(o->n<1){
      DError("_put_member : bad object, list of zero lenght");
      DLibera(o);DLibera(id);return(e);
   }
   if(o->p.l[0]->t<D_TIPO_LISTA){
      DError("_put_member : bad object, first element not a list");
      DLibera(o);DLibera(id);return(e);
   }
   {
      D *dir;
      int i;
      dir=o->p.l[0];
      for(i=0;i<dir->n;i++){
         if(dir->p.l[i]==id){
            i++;
            if(i>=o->n)DAmplia(o,i+1);
            DLibera(o->p.l[i]);
            o->p.l[i]=DLink(e);
            DLibera(o);DLibera(id);return(e);
         }
      }  
      DError("_put_member : not found");
      DLibera(o);DLibera(id);return(e);
   }
}

/*
$$=_get_member()
$$   e=_get_member(o,id)
$$
$$   Extracts element 'e' from object 'l' using 'id' as index.
$$   An 'object' is defined as a list whose first element is a 'directory',
$$   a list of D-structures.
$$   First, the memory adress of 'id' is compared with the address of elements
$$   in the directory. If a fit is found at position 'k', element at
$$   position 'k+1' is returned, otherwise, a null D-structure is returned 
*/

D *__get_member2(o,id) D *o,*id;
{
   if(!DRun){
      DLibera(o);return(id);
   }
   if(o->t<D_TIPO_LISTA){
      DError("_get_member : bad object, not a list");
      DLibera(o);return(id);
   }
   if(o->n<1){
      DError("_get_member : bad object, list of zero lenght");
      DLibera(o);return(id);
   }
   if(o->p.l[0]->t<D_TIPO_LISTA){
      DError("_get_member : bad object, first element not a list");
      DLibera(o);return(id);
   }
   {
      D *dir;
      int i;
      dir=o->p.l[0];
      for(i=0;i<dir->n;i++){
         if(dir->p.l[i]==id){
            i++;
            if(i>=o->n){
               DLibera(o);DLibera(id);
               return(DCreaNulo());
            }
            {
               D *res;
               res=DLink(o->p.l[i]);
               DLibera(o);DLibera(id);
               return(res);
            }
         }
      }  
      DLibera(o);DLibera(id);
      return(DCreaNulo());
   }
}

/*C*/
