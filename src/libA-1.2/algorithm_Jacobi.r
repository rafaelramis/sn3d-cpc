$==============================================================================
$$=algorithm_Jacobi()
$$    [lambda,x,nrot]=algorithm_jacobi(a)
$$
$$    Apply Jacobi method to solve an symmetric matrix eigensystem
$$    using the method and (modified) routines from "NUMERICAL RECIPES
$$    IN C: THE ART OF SCIENTIFIC COMPUTING (ISBN 0-521-43108-5)" by
$$    W.H. Press, S.A. Teukolsky, W.T. Vetterling, and B.P. Flannery
$$    1988-1992 Cambridge University Press. Sec 11.1 (Pag.463-469)
$$        a      - symmetric matrix (double array of size NxN)
$$        lambda - eigenvalues (double array of size N)
$$        x      - eigenvectors (each of size N, double array of size NxN)
$$        nrot   - number of "rotations" (only informative) (integer scalar)
$$
$$    Tested with up to 1024x1024 random matrices
algorithm_Jacobi(a);
/*C*/
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#define NRANSI
#include "nrutil.h"
#define ROTATE(a,i,j,k,l) g=a[i][j];h=a[k][l];a[i][j]=g-s*(h+g*tau);\
a[k][l]=h+s*(g-h*tau);
static void jacobi(double **a, int n, double d[], double **v, int *nrot)
{
   int j,iq,ip,i;
   double tresh,theta,tau,t,sm,s,h,g,c,*b,*z;
   b=dvector(1,n);
   z=dvector(1,n);
   for (ip=1;ip<=n;ip++) {
      for (iq=1;iq<=n;iq++) v[ip][iq]=0.0;
      v[ip][ip]=1.0;
   }
   for (ip=1;ip<=n;ip++) {
      b[ip]=d[ip]=a[ip][ip];
      z[ip]=0.0;
   }
   *nrot=0;
   for (i=1;i<=50;i++) {
      sm=0.0;
      for (ip=1;ip<=n-1;ip++) {
         for (iq=ip+1;iq<=n;iq++)
            sm += fabs(a[ip][iq]);
      }
      if (sm == 0.0) {
         free_dvector(z,1,n);
         free_dvector(b,1,n);
         return;
      }
      if (i < 4)
         tresh=0.2*sm/(n*n);
      else
         tresh=0.0;
      for (ip=1;ip<=n-1;ip++) {
         for (iq=ip+1;iq<=n;iq++) {
            g=100.0*fabs(a[ip][iq]);
            if (i > 4 && (double)(fabs(d[ip])+g) == (double)fabs(d[ip])
               && (double)(fabs(d[iq])+g) == (double)fabs(d[iq]))
               a[ip][iq]=0.0;
            else if (fabs(a[ip][iq]) > tresh) {
               h=d[iq]-d[ip];
               if ((double)(fabs(h)+g) == (double)fabs(h))
                  t=(a[ip][iq])/h;
               else {
                  theta=0.5*h/(a[ip][iq]);
                  t=1.0/(fabs(theta)+sqrt(1.0+theta*theta));
                  if (theta < 0.0) t = -t;
               }
               c=1.0/sqrt(1+t*t);
               s=t*c;
               tau=s/(1.0+c);
               h=t*a[ip][iq];
               z[ip] -= h;
               z[iq] += h;
               d[ip] -= h;
               d[iq] += h;
               a[ip][iq]=0.0;
               for (j=1;j<=ip-1;j++) {
                  ROTATE(a,j,ip,j,iq)
               }
               for (j=ip+1;j<=iq-1;j++) {
                  ROTATE(a,ip,j,j,iq)
               }
               for (j=iq+1;j<=n;j++) {
                  ROTATE(a,ip,j,iq,j)
               }
               for (j=1;j<=n;j++) {
                  ROTATE(v,j,ip,j,iq)
               }
               ++(*nrot);
            }
         }
      }
      for (ip=1;ip<=n;ip++) {
         b[ip] += z[ip];
         d[ip]=b[ip];
         z[ip]=0.0;
      }
   }
   nrerror("Too many iterations in routine jacobi");
}
#undef ROTATE
#undef NRANSI
D*_algorithm_Jacobi1(D *_a)
{
   int n;
   D * _v,*_d,*_nrot,*res;
   if(!DRun) return(_a);
   _a   = __double1(_a);
   n    = _a->n;
   n    = floor(sqrt(n)+0.5);
   if(!DRun||n*n!=_a->n){
      DError("algorithm_Jacobi: bad argument");
      return(_a);
   }
   _d   = DCreaDouble(n);
   _v   = DCreaDouble(n*n);
   _nrot= DCreaInt(1);
   res  = DCreaLista();
          DInserta(res,_d);
          DInserta(res,_v);
          DInserta(res,_nrot);
   {
      int nrot,i,j;
      double **a,**v,*d;
      a  = dmatrix(1,n,1,n);
      v  = dmatrix(1,n,1,n);
      for(i=1;i<=n;i++) for(j=1;j<=n;j++) a[i][j]=_a->p.d[(i-1)*n+(j-1)];
      jacobi(a,n,_d->p.d-1,v,_nrot->p.i);
      for(i=1;i<=n;i++) for(j=1;j<=n;j++) _v->p.d[(i-1)*n+(j-1)]=v[j][i];
      free_dmatrix(a,1,n,1,n);
      free_dmatrix(v,1,n,1,n);
   }
   DLibera(_a);
   return(res);
}
/*C*/
$==============================================================================
