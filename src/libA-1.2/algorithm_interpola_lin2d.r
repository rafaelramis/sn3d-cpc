$==============================================================================
$$=algorithm_interpola_lin2d()
$$   zz=algorithm_interpola_lin2d(x,y,z,xx,yy);
$$
$$   interpolate in 2D table
$$
$$   x     - real array of size nx, sorted by increasing values
$$   y     - real array of size ny, sorted by increasing values
$$   z     - real of size nx*ny, first nx elements correspond to y[1]
$$   xx    - real array of n values
$$   yy    - real array of n values
$$   zz    - real array of n interpolated values
$$
$$   NOTES - types of input data will be cast to real 
$$           (i.e., single precission, 32 bytes)
$$         - nx>0, ny>0, n>=0
$$         - if xx or yy values are out of bounds, boundary values are
$$           assumed
algorithm_interpola_lin2d(x,y,z,xx,yy);
/*C*/
D*_algorithm_interpola_lin2d5(D*_x,D*_y,D*_z,D*_xx,D*_yy)
{
   int i,nx,ny,nz,nn;
   D *res;
   real *x,*y,*z;
   if(!DRun){
      DLibera(_x);DLibera(_y);DLibera(_z);DLibera(_xx);return(_yy);
   }
   _x          = __real1(_x);
   _y          = __real1(_y);
   _z          = __real1(_z);
   _xx         = __real1(_xx);
   _yy         = __real1(_yy);
   if(!DRun){
      DError("algorithm_interpola_lin2d : bad argument type");
      DLibera(_x);DLibera(_y);DLibera(_z);DLibera(_xx);return(_yy);
   }
   nn          = _xx->n;
   nx          = _x->n;
   ny          = _y->n;
   nz          = _z->n;
   if(nn != _yy->n||nx<1||ny<1||nx*ny!=nz){
      DError("algorithm1_interpola_lin2d : bad argument size");
      DLibera(_x);DLibera(_y);DLibera(_z);DLibera(_xx);return(_yy);
   }
   x           = _x->p.r;
   y           = _y->p.r;
   z           = _z->p.r;
   res         = DCreaReal(nn);
   for(i=0;i<nn;i++){
      double xx,yy,fx1,fx2,fy1,fy2;
      int i1,i2,j1,j2;
      xx       = _xx->p.r[i];
      yy       = _yy->p.r[i];
      i1       = 0;
      i2       = nx-1;
      while(i2>i1+1){
         int i3;
         i3    = (i1+i2)/2;
         if(xx<x[i3]) i2=i3; else i1=i3;
      }
      if(x[i1]!=x[i2]){
         fx2=(xx-x[i1])/(x[i2]-x[i1]);
         if(fx2<0)fx2=0;
         if(fx2>1)fx2=1;
      }
      else{
         fx2   = 0.5;
      }
      fx1      = 1-fx2;
      j1       = 0;
      j2       = ny-1;
      while(j2>j1+1){
         int j3;
         j3    = (j1+j2)/2;
         if(yy<y[j3]) j2=j3; else j1=j3;
      }
      if(y[j1]!=y[j2]){
         fy2=(yy-y[j1])/(y[j2]-y[j1]);
         if(fy2<0)fy2=0;
         if(fy2>1)fy2=1;
      }
      else{
         fy2   = 0.5;
      }
      fy1      = 1-fy2;
      {
         real z1,z2,z3,z4;
         z1=z[j1*nx+i1];
         z2=z[j1*nx+i2];
         z3=z[j2*nx+i1];
         z4=z[j2*nx+i2];
         res->p.r[i] = (z1*fx1+z2*fx2)*fy1+(z3*fx1+z4*fx2)*fy2;
      }
   }
   DLibera(_x);DLibera(_y);DLibera(_z);DLibera(_xx);DLibera(_yy);
   return(res);
}
/*C*/
$==============================================================================
