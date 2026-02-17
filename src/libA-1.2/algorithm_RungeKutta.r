$==============================================================================
$$=algorithm_rk4loop()
$$   yres=algorithm_rk4loop(y,h,nmax,fder,ferr,fstop,arg,mode)
$$
$$   General purpose Runge-Kutta integration routine. 
$$   It uses step integration routines algorithm_rk4double() and 
$$   algorithm_rk4() to integrate an ODE system with automatic 
$$   time-step control.
$$   Integration stops when a exit condition is reached or when 
$$   a given number of time-steps have been done.
$$      y    - initial value (double array of size n)
$$      h    - proposed time step (double scalar)
$$      nmax - allowed number of time steps (integer scalar)
$$      fder - function with the derivatives: dv=fder(dv,v,arg)
$$               v   -  variables (double array of size n)
$$               w   -  returned derivatives (double array of size n)
$$               arg -  structure with problem parameters
$$               dv  -  either, vector of derivatives (copy of w)
$$                      or, null, if derivatives does not exist 
$$                      if derivatives do not exist, a null must be returned
$$      ferr - function with the maximum error: e=ferr(v,arg)
$$               v   -  variables (double array of size n)
$$               arg -  structure with problem parameters
$$               e   -  either 1 or n values (double array)
$$      fstop- function with the stop conditions a=fstop(v,arg)
$$               v   -  variables (double array of size n)
$$               arg -  structure with problem parameters
$$               a   -  double array of values. The stop condition is
$$                      a[i]=0 for some element i
$$      arg  - structure with problem parameters
$$      mode - 0 exit when stop condition is reached
$$             1 iterate in last step to get exact stop condition
$$      yres - list of computed vectors (including the initial one)
$$
$$   NOTE: the option mode=1 is not very efficient, it uses bisection until
$$   reach precision of the order of round-error. The number of
$$   iterations is around 64, and for each iteration a double Runge-Kutta
$$   step is carried out with (1+2)*4 function evaluations.
algorithm_rk4loop(y,h,nmax,fder,ferr,fstop,arg,mode)
{
$--Type conversion
   y           = double(y);
   h           = double(h);
$--Check that derivatives exist for initial point
   yaux        = copy(y);
   flag        = exec(fder,[yaux,y,arg]);  
   if(!?flag){
      error("derivatives cannot be computed for initial value");
   }
$--Compute initial stop condition
   a1          =  exec(fstop,[y,arg]);
$--Initializate and begin main loop
   y1          =  y;
   h1          =  h;
   yres        = [y];
   for(i=0;i<nmax;i=i+1){
$-----Compute allowed error
      errmax=exec(ferr,[y1,arg]);
$-----Several integration attempts
      h2 = copy(h1);
      for(j=1;1;j=j+1){
$--------Call integration routine
         res   = algorithm_rk4double(y1,fder,h1,arg);
$--------Normal integration, compute error
         if(?res) {
            y2 = res#1;
            err= res#2;
            error = max(fabs(err/errmax));
$-----------Accept value and compute next step
            if(error<1){
               security_factor=0.8;
               h2 = h1/max((error^0.2/security_factor):(0.5));
               break;
            }
         }
$--------In case of excesive error o imposibility to integrate reduce
$--------integration step up to 100 times
         h1    = h1/2;
         if(j==100){
            error("rk4loop: too many step reductions");
         }
      }
$--Compute stop condition
      a2 = exec(fstop,[y2,arg]);
      sp = min(a1*a2);
$-----Exact zero, return (except first step)
      if(sp==0&i>0){
         yres<-y2;
         break;
      }
$-----Overpassed
      else if(sp<0){ 
$--------Exit inmediatelly
         if(mode==0){
            yres<-y2;
            break;
         }
$--------Iterate
         else{
            y2=rk4stop(y1,fder,h1,arg,fstop,a1);
            yres<-y2;
            break;
         }
      }
$-----Continue integration
      else { 
         h1    = h2;
         y1    = y2;
         a1    = a2;
         yres<-y2;
      }
   }
   return(yres);
}
$--Stop iteraction routine using bisection
local rk4stop(y,f,h,arg,fstop,a1)
{
$--Integration step to get zero is between h1 and h2
   h1          = 0;
   h2          = h;
   ym          = y;
   for(i=1;i<1000;i=i+1){
      h        = (h1+h2)/2;
      if(h==h1|h==h2){
         return(ym);
      }
      res      = algorithm_rk4double(y,f,h,arg);
      if(!?res){
         h2=h;
      }
      else{
         ym    = res#1;
         am    = exec(fstop,[ym,arg]);
         cond  = min(am*a1);
         if(cond==0){
            return(ym);
         }
         else if(cond>0){
            h1 = h;
         }
         else{
            h2 = h;
         }
      }
     
   }
   return(ym);
}
$==============================================================================
$$=algorithm_rk4double()
$$   [y2,yerr]=algorithm_rk4double(y1,f,h,arg)
$$
$$   Perform a single Runge-Kutta with h and a double step with h/2
$$   return corrected value (5th order precission) and estimated error.
$$      y1   - initial values (array of type double)
$$      h    - time step (double scalar)
$$      f    - function with the derivatives: dv=f(v,w,arg)
$$               v   -  variables (double array of size n)
$$               w   -  returned derivatives (double array of size n)
$$               arg -  parameter (any r94-structure)
$$               dv  -  either, vector of derivatives (copy of w)
$$                      or, null, if derivatives does not exist 
$$      arg  - structure with problem parameters
$$      y2   - final values (array of type double)
$$      yerr - estimated error
$$   the routine return a null if 'f' cannot be evaluated somewhere
algorithm_rk4double(y1,f,h,arg)
{
$--Type conversion
   y1          = double(y1);
   h           = double(h);
$--Storage allocation
   y2s         = copy(y1); 
   ym          = copy(y1);
   y2d         = copy(y1);
   h2          = h/2;
$--Go from y1 to y2s with a single step
   flag        = algorithm_rk4(y1,y2s,f,h, arg); if(!?flag)return;
$--Go from y1 to y2d with a double step
   flag        = algorithm_rk4(y1,ym, f,h2,arg); if(!?flag)return;
   flag        = algorithm_rk4(ym,y2d,f,h2,arg); if(!?flag)return;
$--Refine solution and evaluate error bound
   y2          = (16*y2d-y2s)/15;
   err         = y2-y2d;
$--Check that derivatives exist
$--flag=exec(f,[ym,y2,arg]);  if(!?flag)return;
   return([y2,err]);
}
$==============================================================================
$$=algorithm_rk4()
$$   y=algorithm_rk4(y1,y2,f,h,arg)
$$
$$   Perform a Runge-Kutta integration step
$$   y1     - initial values (double array of size n)
$$   y2     - final values (double array of size n) 
$$   f      - function with the derivatives: dv=f(v,w,arg)
$$             v   -  variables (double array of size n)
$$             w   -  returned derivatives (double array of size n)
$$             arg -  parameter (any r94-structure)
$$             dv  -  either, vector of derivatives (copy of w)
$$                    or, null, if derivatives does not exist 
$$   h      - integration step (double scalar)
$$   arg    - structure with problem parameters
$$   y      - either, new values (copy of y2)
$$            or, null, if integration step failed
algorithm_rk4(y1,y2,f,h,arg);
/*C*/
static void libera7(D *a1,D *a2,D *a3,D *a4,D *a5,D *a6,D *a7)
{
   DLibera(a1); DLibera(a2); DLibera(a3); DLibera(a4);
   DLibera(a5); DLibera(a6); DLibera(a7);
}
D *_algorithm_rk45(D *_y1,D *_y2,D *_f,D* _h,D *_arg)
{
   D *_ym,*_dy,*ret;
   D * (*f)();
   int n,i;
   double h1,h2,h3,h6,*dy,*ym,*y1,*y2;
   n      = _y1->n;
/* CHECKING */
   if(!DRun){
      DLibera(_y1); DLibera(_y2); DLibera(_f); DLibera(_h);
      return(_arg);
   }
   if(_y1->t!=D_TIPO_DOUBLE||_y2->t!=D_TIPO_DOUBLE||
      _h->t!=D_TIPO_DOUBLE||_f->t!=D_TIPO_FUNCION){
      DError("algorithm_rk4 : bad argument type");
      DLibera(_y1); DLibera(_y2); DLibera(_f); DLibera(_h);
      return(_arg);
   }
   if(_y2->n!=n||_h->n!=1||_f->n!=3){
      DError("algorithm_rk4 : bad argument size");
      DLibera(_y1); DLibera(_y2); DLibera(_f); DLibera(_h);
      return(_arg);
   }
/* CREATE TEMPORAL VARIABLES AND ASSIGN POINTERS */
   _ym         = DCreaDouble(n);  
   _dy         = DCreaDouble(n); 
   ym          = _ym->p.d;
   dy          = _dy->p.d;
   y1          = _y1->p.d;
   y2          = _y2->p.d;
   f           = _f->p.f;
   h1          = _h->p.d[0];
   h2          = h1/2;
   h3          = h1/3;
   h6          = h1/6;
/* FIRST SUB STEP */
   ret         = (*f)(DLink(_dy),DLink(_y1),DLink(_arg));
   if(ret->t){
      DLibera(ret);
   }
   else{
      libera7(_y1,_y2,_f,_h,_arg,_ym,_dy);
      return(ret);
   }
   for(i=0;i<n;i++){
      ym[i]    = y1[i]+dy[i]*h2;
      y2[i]    = y1[i]+dy[i]*h6;
   }
/* SECOND SUB STEP */
   ret    = (*f)(DLink(_dy),DLink(_ym),DLink(_arg));
   if(ret->t){
      DLibera(ret);
   }
   else{
      libera7(_y1,_y2,_f,_h,_arg,_ym,_dy);
      return(ret);
   }
   for(i=0;i<n;i++){
      ym[i]    = y1[i]+dy[i]*h2;
      y2[i]    = y2[i]+dy[i]*h3;
   }
/* THIRD SUB STEP */
   ret    = (*f)(DLink(_dy),DLink(_ym),DLink(_arg));
   if(ret->t){
      DLibera(ret);
   }
   else{
      libera7(_y1,_y2,_f,_h,_arg,_ym,_dy);
      return(ret);
   }
   for(i=0;i<n;i++){
      ym[i]    = y1[i]+dy[i]*h1;
      y2[i]    = y2[i]+dy[i]*h3;
   }
/* FOURTH SUB STEP */
   ret    = (*f)(DLink(_dy),DLink(_ym),DLink(_arg));
   if(ret->t){
      DLibera(ret);
   }
   else{
      libera7(_y1,_y2,_f,_h,_arg,_ym,_dy);
      return(ret);
   }
   for(i=0;i<n;i++){
      y2[i]    = y2[i]+dy[i]*h6;
   }
/* FREE VARIABLES AND RETURN */
   DLibera(_y1); DLibera(_f); DLibera(_h); 
   DLibera(_arg); DLibera(_ym); DLibera(_dy); 
   return(_y2);
}
/*C*/
$==============================================================================
