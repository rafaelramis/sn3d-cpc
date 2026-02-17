$$=algorithm_cross_product();
$$   p=algorithm_cross_product(v1,v2);
$$
$$   Perform the cross product of two arrays of vectors of dimension 3
$$   Each array contains either the elements of #v/3 vectors, or the
$$   elements of a unique vector (to be used in all operations).

algorithm_cross_product(v1,v2);

/*C*/

D *_algorithm_cross_product2(D *_v1, D*_v2)
{
   D *res;
   int n,i1,i2,i;
   if(!DRun){
      DLibera(_v1);return(_v2);
   }
   if(_v1->t==D_TIPO_DOUBLE||_v2->t==D_TIPO_DOUBLE){
      _v1    = __double1(_v1);
      _v2    = __double1(_v2);
   }
   else{
      _v1    = __real1(_v1);
      _v2    = __real1(_v2);
   }
   if(!DRun){
      DError("algorithm_cross_product : bad argument");
      DLibera(_v1);return(_v2);
   }
   n      = ((_v1->n>_v2->n)?_v1->n:_v2->n);
   if(n==_v1->n) i1=1; else i1=0;
   if(n==_v2->n) i2=1; else i2=0;
   if(_v1->t==D_TIPO_DOUBLE){
      double *r,*v1,*v2,x1,y1,z1,x2,y2,z2;
      res    = DCreaDouble(n);
      r      = res->p.d;
      v1     = _v1->p.d;
      v2     = _v2->p.d;
      for(i=0;i<n;i+=3){
         x1 = v1[i*i1];  y1 = v1[i*i1+1];  z1 = v1[i*i1+2];
         x2 = v2[i*i2];  y2 = v2[i*i2+1];  z2 = v2[i*i2+2];
         r[i]   = y1*z2-y2*z1;
         r[i+1] = z1*x2-z2*x1;
         r[i+2] = x1*y2-x2*y1;
      }
   }
   else{
      real *r,*v1,*v2,x1,y1,z1,x2,y2,z2;
      res    = DCreaReal(n);
      r      = res->p.r;
      v1     = _v1->p.r;
      v2     = _v2->p.r;
      for(i=0;i<n;i+=3){
         x1 = v1[i*i1];  y1 = v1[i*i1+1];  z1 = v1[i*i1+2];
         x2 = v2[i*i2];  y2 = v2[i*i2+1];  z2 = v2[i*i2+2];
         r[i]   = y1*z2-y2*z1;
         r[i+1] = z1*x2-z2*x1;
         r[i+2] = x1*y2-x2*y1;
      }
   }
   DLibera(_v1);DLibera(_v2);return(res);
}

/*C*/

