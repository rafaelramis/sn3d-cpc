$==============================================================================
$$=algorithm_root()
$$    x=algorithm_root(x1,x2,f,a)
$$
$$    Find a solution of the equation f(x,a)=0 where f is continuous with
$$    positive derivative. 
$$       x1 - reference value of x
$$       x2 - reference value of x (must be larger than x1)
$$       f  - r94-function 
$$       a  - second argument of f
algorithm_root(x1,x2,f,a)
{
$--Initial checking and bracketing (x1<x<x2)
   if(x2<=x1){
      error("x2<=x1");
   }
   while(1){
      y1=exec(f,[x1,a]);
      if(y1==0)return(x1);
      if(y1<0)break;
      x1=x1+x1-x2;
   }
   while(1){
      y2=exec(f,[x2,a]);
      if(y2==0)return(x2);
      if(y2>0)break;
      x2=x2+x2-x1;
   }
$--Main loop
   k=1;
   for(i=1;i<200;i=i+1){
$-----Compute new value to be tried
$-----Method #1 : "regula falsi" - improve accuracy
      if(k==1){
         zeta = y1/(y1-y2); 
         x    = x1+(x2-x1)*zeta;
         k    = 2;
      }
$-----Method #2 : bracket interval reduction
      else if(k==2){
         zeta1=y1/(y1-y2);
         if(zeta1<0.25){
            x  = x1+2*(x2-x1)*zeta1;
         }
         else{
            zeta2=y2/(y2-y1);
            if(zeta2<0.25){
               x  = x2+2*(x1-x2)*zeta2;
            }
            else{
               x  = (x1+x2)/2.0;
            }
         }
         k    = 3;
      }
$-----Method #3 : bisection - backup for patological cases
      else{
         x  = (x1+x2)/2.0;
         if(x==x1|x2==x)break;
         k    = 1;
      }
$-----Evaluate residue and reduce bracketed interval
      if(x!=x1&x2!=x){
         y=exec(f,[x,a]);
         if(y==0)break;
         if(y>0){
            x2=x; y2=y;
         }
         else{
            x1=x; y1=y;
         }
      }
   }
   return(x);
}
