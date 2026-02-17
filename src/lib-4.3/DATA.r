$$=pos()
$$    p=pos(l)
$$
$$    l is a logical vector (values 0 and 1). This function returns the
$$    positions of 1's as a integer vector.

pos(a);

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

$$=copy()
$$    d=copy(s)
$$
$$    This routine returns a copy of the argument. If "s" is a list, only the
$$    references to the elements are copied, not the elements selves.
$$    (except in the case of globals whose name begin with "<")

copy(a);

/*C*/

D *_copy1(a) D *a;
{
   if(a->t==D_TIPO_INT&&a->aux.c!=0)return(a);
   return(__copy1(a));
}

/*C*/

$$=rcopy()
$$    d=rcopy(s)
$$
$$    This routine returns a copy if the argument. If "s" is a list, its 
$$    elements also are copied.

rcopy(a);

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

$$=join()
$$    a=join(l)
$$
$$    l is a list. This routine concatenates its elements in a unique element
$$    provided that this is posible (all elements are vector, or all elements
$$    are lists).

join(a);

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

$$=split()
$$    l=split(a,i1,i2)
$$
$$    This routine subdivides "a" in parts and forms a list with them.
$$    The i-esim element is l#i=a[i1[i] .. i2[i]]. Obviously "a" must be
$$    vector or list.

split(a,b,c);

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

$$=cut_first()
$$   b=cut_first(a)
$$
$$   Eliminate first element

cut_first(a);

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

$$=cut_last()
$$   b=cut_last(a)
$$
$$   Eliminate last element

cut_last(a);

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

$$=separa()
$$    l=separa(string,sep) 
$$
$$    given a string and a set of separator characters (as string), a list
$$    of items (each a string) is returned. Multiple separator characters
$$    count as one separator.

separa(string,sep)
{
   flag=string*0;
   nsep=#sep;
   for(i=1;i<=nsep;i=i+1){
      flag=flag|string==sep[i]; 
   }
   left=1:flag;
   right=flag:1;
   up=left&!right;
   down=!left&right;
   l=split(string,pos(up),pos(down)-1);
   return(l);
}

$$=divide()
$$    l=divide(string,sep) 
$$
$$    given a string and a separator character, a list of items
$$    (each a string is returned). Each separator character count.

divide(string,sep);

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

$$=ListToLine()
$$    x=ListToLine(list,sep)
$$
$$    Joins the elements of list (usually strings), intercalling element
$$    sep (i.e " ") in a single variable (ussually a string)

ListToLine(list,sep)
{
   n=#list;
   if(n==0)return("");
   x=[];
   x[(1 .. n)*2-1]=list;
   x[(1 .. (n-1))*2]=[sep];
   return(join(x));
}

$$=XYFormat()
$$    a=XYFormat(x,y)
$$
$$    This routine forms a polyline in the X-Y format from coordinates

XYFormat(x,y)
{
   r=x:y; 
   ind=(1 ... #x)*2;
   r[ind]=y;
   r[ind-1]=x;
   return r;
}

$$=keyname()
$$    name=keyname(a);
$$
$$    Return the r94-name of a variable as string. Only symbolic constants
$$    (declared between "<" and ">" characters have a name).
$$    If not name has been assigned, "unnamed" is returned.
$$    If the argument is a list, a list with the names of elements
$$    is returned. Example:
$$       b=keyname([<a>,34.8,*]);
$$    returns
$$       b=["<a>","unnamed","unnamed"];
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
