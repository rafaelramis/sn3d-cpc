$$=algorithm_vector()
$$  vector=algorithm_vector(c)
$$  
$$  c - is a list of M arrays of size N (numeric or list)
$$  v - is an array of size MxN
$$      (c#1[1]):(c#2[1]): .... :(c#M[1]):
$$      (c#1[2]):(c#2[2]): .... :(c#M[2]):
$$      ..................................
$$      (c#1[N]):(c#2[N]): .... :(c#M[N]):

algorithm_vector(a);

/*C*/

D *_algorithm_vector1(D *l)
{
   if(!DRun)return(l);
   if(l->t<D_TIPO_LISTA){
      DError("algorithm_vector : arg is not a list");
      return(l);
   }
   if(l->n==0){
      DError("algorithm_vector : arg empty");
      return(l);
   }
   {
      D * res,*ele;
      int tmin,tmax,nmin,nmax,i,j,t,n;
      tmin=tmax=l->p.l[0]->t;
      nmin=nmax=l->p.l[0]->n;
      for(i=1;i<l->n;i++){
         t=l->p.l[i]->t;
         tmin=t<tmin?t:tmin;
         tmax=t>tmax?t:tmax;
         n=l->p.l[i]->n;
         nmin=n<nmin?n:nmin;
         nmax=n>nmax?n:nmax;
      }
      if(nmin!=nmax){
         DError("algorithm_vector : different component size");
         return(l);
      }
      if(tmin>=D_TIPO_CHAR&&tmax<=D_TIPO_DOUBLE){
         switch(tmax){
         case D_TIPO_CHAR:
            res=DCreaChar(nmax*l->n);
            for(i=0;i<l->n;i++){
               ele=__char1(DLink(l->p.l[i]));
               for(j=0;j<nmax;j++) res->p.c[j*l->n+i]=ele->p.c[j];
               DLibera(ele);
            }
            break;
         case D_TIPO_INT:
            res=DCreaInt(nmax*l->n);
            for(i=0;i<l->n;i++){
               ele=__int1(DLink(l->p.l[i]));
               for(j=0;j<nmax;j++) res->p.i[j*l->n+i]=ele->p.i[j];
               DLibera(ele);
            }
            break;
         case D_TIPO_REAL:
            res=DCreaReal(nmax*l->n);
            for(i=0;i<l->n;i++){
               ele=__real1(DLink(l->p.l[i]));
               for(j=0;j<nmax;j++) res->p.r[j*l->n+i]=ele->p.r[j];
               DLibera(ele);
            }
            break;
         case D_TIPO_DOUBLE:
            res=DCreaDouble(nmax*l->n);
            for(i=0;i<l->n;i++){
               ele=__double1(DLink(l->p.l[i]));
               for(j=0;j<nmax;j++) res->p.d[j*l->n+i]=ele->p.d[j];
               DLibera(ele);
            }
            break;
         }
      }
      else if(tmax>=D_TIPO_LISTA&&tmin>=D_TIPO_LISTA){
         res=DCreaLista();
         for(j=0;j<nmax;j++)
            for(i=0;i<l->n;i++)
               DInserta(res,DLink(l->p.l[i]->p.l[j]));
      }
      else{
         DError("algorithm_vector : bad element in list");
         return(l);
      }
      DLibera(l);return(res);
   }
}

/*C*/

$$=algorithm_components(dimension,vector)
$$     c=algorithm_components(d,v)
$$     
$$     v is an array of size d*N (numeric or list)
$$     c is a list of d elements
$$        c#1=v[1]:v[d+1]:v[2*d+1]: .. :v[(N-1)*d+1]
$$        c#2=v[2]:v[d+2]:v[2*d+2]: .. :v[(N-1)*d+2]
$$            ......
$$        c#d=v[d]:v[2*d]:v[3*d]:  ..  :v[N*d]

algorithm_components(d,v);

/*C*/

D *_algorithm_components2(D *d,D *t)
{
   D *res;
   if(!DRun){DLibera(d);return(t);}
   d=__int1(d);
   if(!DRun||d->p.i[0]<=0){
      DError("algorithm_components : bad arguments");
      DLibera(d);return(t);
   }
   {
      int i,j,n,dim; D *sub; 
      dim=d->p.i[0];
      n=t->n/dim;
      res=DCreaLista();
      for(j=0;j<dim;j++){
         switch(t->t){
         case D_TIPO_CHAR :
            sub=DCreaChar(n);
            for(i=0;i<n;i++)sub->p.c[i]=t->p.c[dim*i+j];
            break;
         case D_TIPO_INT :
            sub=DCreaInt(n);
            for(i=0;i<n;i++)sub->p.i[i]=t->p.i[dim*i+j];
            break;
         case D_TIPO_REAL :
            sub=DCreaReal(n);
            for(i=0;i<n;i++)sub->p.r[i]=t->p.r[dim*i+j];
            break;
         case D_TIPO_DOUBLE :
            sub=DCreaDouble(n);
            for(i=0;i<n;i++)sub->p.d[i]=t->p.d[dim*i+j];
            break;
         default :
            if(t->t>=D_TIPO_LISTA){
               sub=DCreaLista();
               for(i=0;i<n;i++)DInserta(sub,DLink(t->p.l[dim*i+j]));
            }
            else{
               DError("algorithm_components : invalid argument");
               DLibera(d);DLibera(t);return(res);
            }
         }
         DInserta(res,sub);
      }
   }
   DLibera(d);DLibera(t);return(res);
}

/*C*/
