$$=algorithm_interpola_lin1d()
$$   r=algorithm_interpola_lin1d(x,y,xx,yy)
$$
$$   Simple interpolation routine
$$      x=x-data (n-elements array)
$$      y=y-data (n-elements array)
$$      xx=values of x (m-element array)
$$      yy=default values of y (m-element array)
$$      r=m-element array, r[i] is the y-values for
$$         xx[i] obtained by linear interpolation on
$$         tables y(x)  (or yy[i] if xx[i] is outside
$$         the range of "x"). Only the first found
$$         value is returned.

algorithm_interpola_lin1d(x,y,xx,yy);

/*C*/

D *_algorithm_interpola_lin1d4(x,y,xx,yy)
D *x,*y,*xx,*yy;
{
   D *res;
   int mode;
   if(!DRun){
      DLibera(x); DLibera(y); DLibera(xx); return(yy);
   }
   mode=1;
   if( x->t>D_TIPO_REAL || y->t>D_TIPO_REAL ||
      xx->t>D_TIPO_REAL || yy->t>D_TIPO_REAL) mode=2;
   if(mode==1){
      x=__real1(x); y=__real1(y); xx=__real1(xx); yy=__real1(yy);
   }
   else{
      x=__double1(x); y=__double1(y); xx=__double1(xx); yy=__double1(yy);
   }
   if(!DRun){
      DError("algorithm_interpola_lin1d: bad argument");
      DLibera(x); DLibera(y); DLibera(xx); return(yy);
   }
   if(x->n != y->n || xx->n != yy->n){
      DError("algorithm_interpola_lin1d: bad argument");
      DLibera(x); DLibera(y); DLibera(xx); return(yy);
   }
   if(mode==1){
      int i,j;
      res=DCreaReal(yy->n);
      for(i=0;i<xx->n;i++){
         res->p.r[i]=yy->p.r[i];
      }
      for(i=0;i<xx->n;i++){
         for(j=1;j<x->n;j++){
            real a,b,f;
            a=xx->p.r[i]-x->p.r[j-1];
            b=x->p.r[j]-x->p.r[j-1];
            if(b!=0){
               f=a/b;
               if(f>=0&&f<=1){
                  res->p.r[i]=y->p.r[j-1]*(1-f)+y->p.r[j]*f;
               }
            }
         }
      }
   }
   else{
      int i,j;
      res=DCreaDouble(yy->n);
      for(i=0;i<xx->n;i++){
         res->p.d[i]=yy->p.d[i];
      }
      for(i=0;i<xx->n;i++){
         for(j=1;j<x->n;j++){
            real a,b,f;
            a=xx->p.d[i]-x->p.d[j-1];
            b=x->p.d[j]-x->p.d[j-1];
            if(b!=0){
               f=a/b;
               if(f>=0&&f<=1){
                  res->p.d[i]=y->p.d[j-1]*(1-f)+y->p.d[j]*f;
               }
            }
         }
      }
   }
   DLibera(x); DLibera(y); DLibera(xx); DLibera(yy); return(res);
}

/*C*/
