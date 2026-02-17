$$=test_root()
$$   entry test_root()
$$
$$   This example shows the differences and similarities between 
$$   r94 and C programing languages.

$--------------- r94 ---------------$---------------- C ----------------
                                    $  
                                    $  #include <math.h>
                                    $  #include <stdio.h>
entry test_root()                   $  main()
{                                   $  {
   a=2; b=3; c=4;                   $     float a=2, b=3, c=4, d;
   d=b*b-4*a*c;                     $     d=b*b-4*a*c;
   if(d>0){                         $     if(d>0){
                                    $        float r1,r2;
      r1=(-b+sqrt(d))/(2*a);        $        r1=(-b+sqrt(d))/(2*a);
      r2=(-b-sqrt(d))/(2*a);        $        r2=(-b-sqrt(d))/(2*a);
      p(encode("r1=%g",r1));        $        printf("r1=%g\n",r1);
      p(encode("r2=%g",r2));        $        printf("r2=%g\n",r2);
   }                                $     }
   else{                            $     else{
                                    $        float r,i;
      r=-b/(2*a);                   $        r=-b/(2*a);
      i=sqrt(-d)/(2*a);             $        i=sqrt(-d)/(2*a);
      p(encode("real=%g",r));       $        printf("real=%g\n",r);
      p(encode("imag=%g",i));       $        printf("imag=%g\n",i);
   }                                $     }
}                                   $  }

$$=test_integral()
$$    entry test_integral()
$$
$$    This example introduces the use of vector arithmetic in r94

entry test_integral()
{
   for(n=1;n<=2^16;n=n*2){
      x=(0 ... n)/n*atan(double(1))*2;     $ double precision vector
      y=cos(x);                            $ function
      z=integral(x,y);                     $ integral 
      rms=sqrt(sum((z-sin(x))^2)/n);       $ RMS error
      p(                                   $ print string
        encode("n=%8g ",n):                $ encode n and rms using
        encode("rms=%16e",rms)             $ C-style format definitions
      );
   }
}

local integral(x,y) $ x and y are vectors of size N (integer, float or double
                    $ values are accepted indistinctly)
{
   xb=cut_last(x);  $ the (N-1) values at the begin of each interval
   xe=cut_first(x); $ the (N-1) values at the end of each interval
   dx=xe-xb;        $ the (N-1) sizes of the (N-1) intervals
   ym=(cut_last(y)+cut_first(y))/2;  $ the (N-1) average values of y
   a=ym*dx;         $ the areas of (N-1) trapezoids
   i=0:acc(a);      $ accumulated values: i[1]=0, i[2]=a[1], i[3]=a[1]+a[2], ..
                    $ i[N]=a[1]+a[2]+ .... +a[N-1]
   return(i);
}

$$=test_primes()
$$    entry test_primes()
$$
$$    This example introduces the use of vector programing in r94

entry test_primes(){p(primes(1000));}    $ Compute prime numbers less than 1000

local primes(n)
{
   p=2...n;
   for(k=1;p[k]^2<n;k=k+1)
      p=p[pos(p%p[k]|p==p[k])];
   return(p);
}

$$=test_plot()
$$    entry test_plot()
$$
$$    Simplest graphical package using an array of characters as pixmap

entry test_plot()
{
   pixmap = pixmap(72,20," ","-");          $ create raster buffer
   xmax   = 2*3.1415926;
   x      = (0 ... 200)/200*xmax;
   draw(pixmap,x/xmax,0.0*x+0.5);           $ plot x-axis
   pixmap.fore="S";                         $ set "color"
   draw(pixmap,x/xmax,0.4*sin(x)+0.5);      $ plot sin(x)
   pixmap.fore="C";                         $ set "color"
   draw(pixmap,x/xmax,0.4*cos(x)+0.5);      $ plot cos(x)
   p(pixmap.a);                             $ output
}

local pixmap(nx,ny,back,fore)
{
   a=char((1 ... (nx*ny+ny))*0+back);     $ create array of size (nx+1)*(ny)
   a[(1...ny)*(nx+1)]="\n";               $ add "linefeed" chars in last column
   return([[<a>,<nx>,<ny>,<fore>,<back>], $ return structure (fore and back 
            a,nx,ny,fore,back]);          $ are the fore and background colors)
}

local draw(pixmap,x,y)
{
   nx=pixmap.nx;    ny=pixmap.ny;           $ recover size
   ix=ceil(x*nx);   iy=ceil(y*ny);          $ rescale and convert to integer
   ind=pos(ix>=1&ix<=nx&iy>=1&iy<=ny);      $ points in the valid range
   ix=ix[ind];      iy=iy[ind];             $ filter
   pixmap.a[(ny-iy)*(nx+1)+ix]=pixmap.fore; $ fill pixels
}

$$=test_hydro()
$$    entry test_hydro()
$$
$$    Self consistent simple application: isentropic 1D gas expansion
$$    computed by a lagrangian hydrocode without artificial viscosity

entry test_hydro()
{
   state  = init(20);                     $ create initial conditions
   dt     = 0.2;                          $ time step
   for(t=0;t<50;t=t+dt){                  $ main loop
      plot(state);                        $ plot
      state=step(state,dt);               $ integration step
      sleep(0.05);                        $ wait
   }
}

local init(n)
{
   state=[[<time>,<x>,<v>]];              $ define structure with 3 members
   state.time  = 0;                       $ time is zero
   state.x     = (0 ... n);               $ positions
   state.v     = (0 ... n)*0;             $ velocities
   return(state);                         $ return
}

local plot(state)
{
   x    = state.x;                        $ x-interface co-ordinates
   rho  = 1/(cut_first(x)-cut_last(x));   $ densities
   xm   = 0.5*(cut_first(x)+cut_last(x)); $ x-co-ordinates at cells
   pixmap = pixmap(60,22,".","X");        $ create pixmap
   draw(pixmap,xm/100,rho*0.8);           $ draw into pixmap
   p(pixmap.a);                           $ print into terminal
}

local step(old,dt)
{
   new=copy(old);                         $ new structure
   new.x=old.x+old.v*dt;                  $ new positions
   dx=cut_first(new.x)-cut_last(new.x);   $ cell size
   p=dx^(-5/3);                           $ pressures
   new.v=old.v+((0:p)-(p:0))*dt;          $ new velocities
   new.v[1]=0;                            $ boundary condition
   new.time=old.time+dt;                  $ new time
   return(new);                           $ return
}

$$=test_interface()
$$    entry test_interface()
$$
$$    Show the interface between r94 and C languages

entry test_interface()
{
$--Define a global variable as a r94-structure
   MY_GLOBAL=[[<x>]];
   MY_GLOBAL.x=sqrt(0 ... 10);
$--Call C-routine
   pass_global();
}

$--Define the routine to the r94-system
local pass_global();

$--Begin C code section
/*C*/
#include <stdio.h>
static D *_pass_global0()
{
   D *x;
/* glo and tag are pointers to pointers to global values */
   static D **glo,**tag;
   static int ivez=1;
/* The first time the routine is called, define the pointers */
/* (type "static" means that they are remembered the next */
/* time the routine is called) */
   if(ivez){
      glo=DGlobal("MY_GLOBAL");
      tag=DGlobal("<x>");
      ivez=0;
   }
/* if something is wrong (an error occured outside this */
/* routine) return inmediatelly */
   if(!DRun){
      return(DCreaNulo());
   }
/* obtain MY_GLOBAL.x and convert to real */
   x=__get_member2(DLink(glo[0]),DLink(tag[0]));
   x=__real1(x);
/* this can be fail if, for example, the value is not set */
   if(DRun){
/*    this part of the code is the user's part: n is the  */
/*    number of elements and xx[i] is the i-th value      */
      int n,i; real *xx;
      n  = x->n;
      xx = x->p.r;
      for(i=0;i<n;i++) printf("%d %g\n",i,xx[i]);
   }
   DLibera(x);
   return(DCreaNulo());
}
/*C*/
