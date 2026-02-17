$$=algorithm_fft()
$$    out=algorithm_fft(in,isign)
$$
$$    Fast Fourier Transform
$$       in,out   - input and ouput data: vectors containing N complex
$$                  numbers (two consecutive elements are the real and
$$                  imaginary part of a complex number)  
$$       isign=1  - return discrete Fourier transform
$$       isign=-1 - return inverse discrete Fourier transform times N
$$    NOTE - N must be a integer power of 2

algorithm_fft(r,isign);

/*C*/

/*
Routine taken from Numerical Recipes in C (pag. 507) with some modifications.
Replaces double precision complex vector a by its discrete Fourier transform,
if isign is input as 1; or replaces a by N times its inverse discrete Fourier
transform, if isign is input as -1. The cardinal of a must be 2*N, and N
MUST be an integer power of 2 (this is not checked for!).
*/

#include <math.h>
#define SWAP(a,b) tempr=(a);(a)=(b);(b)=tempr
D * _algorithm_fft2(D *a,D *_isign)
{
   int n,mmax,m,j,istep,i;
   int isign;
   double *data;
   double tempr,tempi;

   if(!DRun){DLibera(a);return(_isign);}  /* R94 interface */
   a      = __copy1(__double1(a));
   _isign = __int1(_isign);
   if(!DRun||_isign->n!=1||a->n<2){
      DError("FFT - bad argument");
      DLibera(a);return(_isign);
   }
   data   = a->p.d;
   n      = a->n;
   isign  = _isign->p.i[0];
   {
      int n1,n2;
      n1=n; n2=1;
      while(n1>0){
         n2=n2*2;n1=n1/2;
      }
      if(n*2!=n2){
         DError("FFT - cardinal of first argument must be a power of 2");
         DLibera(a);return(_isign);
      }
   }

   j=1;
   for (i=1;i<n;i+=2) {         /* This is the bit-reversal section of the */
      if (j > i) {              /* routine */
         SWAP(data[j-1],data[i-1]);    /* Exchange the two complex numbers */
         SWAP(data[j],data[i]);
      }
      m=n >> 1;
      while ( m >= 2 && j > m ) {
         j -= m;            
	 m >>= 1;
      }
      j += m;
   }
/* Here begins the Danielson-Lanczos section of the routine */
   mmax=2;
   while ( n > mmax) {          /* Outer loop executed log2(n) times    */
      double wtemp,wr,wpr,wpi,wi,theta; 
      istep=mmax << 1;
      theta=isign*(6.28318530717959/mmax);  /* Initialize trigonometric */
      wtemp=sin(0.5*theta);                 /* recurrence */
      wpr = -2.0*wtemp*wtemp;
      wpi=sin(theta);
      wr=1.0;
      wi=0.0;
      for (m=1;m<mmax;m+=2) {   /* Here are the two nested inner loops  */
         for (i=m; i<=n;i+=istep) {    /* This is the Danielson-Lanczos */
	    j=i+mmax;                  /* formula:                      */
	    tempr=wr*data[j-1]-wi*data[j];
	    tempi=wr*data[j]+wi*data[j-1];
	    data[j-1]=data[i-1]-tempr;
	    data[j]=data[i]-tempi;
	    data[i-1] += tempr;
	    data[i] += tempi;
         }
         wr=(wtemp=wr)*wpr-wi*wpi+wr;  /* Trigonometric recurrence      */
	 wi=wi*wpr+wtemp*wpi+wi;
      }
      mmax=istep;
   }

   DLibera(_isign); return(a);
}
/*C*/
