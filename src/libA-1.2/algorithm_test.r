$$=test_algorithm()
$$    Test programs for routines in this package

entry test_lgraba()
{
   file="K_test_lgraba";
   a=[*,"A",1,real(1),double(1)];
   b=[a,a];
   display(b);
   lgraba(file,b);
   c=carga(file);
   display(c);
   d=lcarga(file);
   display(d);
}

entry test_algorithm_accumulate()
{
   tn      = 1:2:1;
   in      = 1:4:5;
   mn      = algorithm_accumulate(tn,in,3);
   display([tn,in,mn]);
   tn      = 1:2:3:2:3:4;
   in      = 1:3;
   mn      = algorithm_accumulate(tn,in);
   display([tn,in,mn]);
   mn      = algorithm_accumulate(tn,in,6);
   display([tn,in,mn]);
}

entry test_algorithm_interpola_lin1d()
{
   x=0:1:3;
   y=2:0:4;
   xx=0.5:2;
   display(algorithm_interpola_lin1d(x,y,xx,xx));
   display(algorithm_interpola_lin1d(x,double(y),xx,xx));
}

entry test_algorithm_interpola_lin2d()
{
   x           = 0.5:1:2;
   y           = 1:1.5:2.5;
   z           = 0:0:0:0:1:2:0:0:0;
   xx          = 0:1:1.5:1.5;
   yy          = 2:2:2:3;
   zz          = algorithm_interpola_lin2d(x,y,z,xx,yy);
   display([x,y,z,xx,yy,zz]);
}

entry test_algorithm_random()
{
   algorithm_srand(4);
   display(algorithm_rand(5));
   display(algorithm_rand(5));
   algorithm_srand(4);
   display(algorithm_rand(5));
}

entry test_algorithm_IEEE_nan()
{
    a           = double(0:0:3);
    b           = ((-1:1:1)/a):log(-1 .. 4):sqrt(-1);
    c           = algorithm_IEEE_nan(b);
    display([b,c]);
}

entry test_algorithm_struct()
{
    a           = algorithm_struct();
    algorithm_struct(a,<one>,"text");
    algorithm_struct(a,<two>,1 .. 4);
    display(a);
    algorithm_struct(a,<three>,atan(1)*4);
    algorithm_struct(a,<one>,[1,2]);
    display(a);
}

entry test_algorithm_root()
{
   COUNTER=0;
   a=[[<e>,<m>],e=double(0.9),m=double(3)];
   x=algorithm_root(a.m,a.m+1,'f(2)',a);
}

local f(x,a)
{
   y=x-a.e*sin(x)-a.m; $--Kepler equation
   COUNTER=COUNTER+1;
   p(encode("%4g",COUNTER):encode("%30.15e",x:y));
   return(y);
}

entry test_algorithm_rk4()
{
   var         = double(1:0:0:1);
   arg         = copy(0);
   p(encode("%18.12f ",var));
   tmax        = 8*atan(double(1));
   n           = 64;
   for(i=1;i<=n;i=i+1){
      old      = copy(var);
      algorithm_rk4(old,var,'kepler(3)',tmax/n,arg);
$     p(encode("%18.12f ",var));
   } 
   p(encode("%18.12f ",var));
   p(encode("evaluations = %g",arg));
}

entry test_algorithm_rk4double()
{
   var         = double(1:0:0:1);
   arg         = copy(0);
   p(encode("%18.12f ",var));
   tmax        = 8*atan(double(1));
   n           = 32;
   for(i=1;i<=n;i=i+1){
      var      = algorithm_rk4double(var,'kepler(3)',tmax/n,arg)#1;
$     p(encode("%18.12f ",var));
   }
   p(encode("%18.12f ",var));
   p(encode("evaluations = %g",arg));
}

entry test_algorithm_rk4loop()
{
   y           = double(1:0:0:1);
   h           = 1;
   nmax        = 100;
   fder        = 'kepler(3)';
   ferr        = 'error(2)';
   fstop       = 'stop(2)';
   arg         = copy(0);
   mode        = 0;
   p(encode("%18.12f ",y));
   yres        = algorithm_rk4loop(y,h,nmax,fder,ferr,fstop,arg,mode);
   y           = yres##yres;
   mode        = 1;
   yres        = algorithm_rk4loop(y,h,nmax,fder,ferr,fstop,arg,mode);
   p(encode("%18.12f ",yres##yres));
   p(encode("evaluations = %g",arg));
}

local kepler(va,rv,arg)
{
   r           = rv[1:2];
   d           = hypot(rv[1],rv[2]); 
   va[1:2]     = rv[3:4];
   va[3:4]     = -r/d;
   arg[1]      = arg+1;
   return(va);
}

local error(rv,dummy)
{
   return(0.000002);
}

local stop(rv,dummy)
{
   x           = rv[1];
   y           = rv[2];
   return(y);
}

entry test_algorithm_Jacobi()
{
   random(10);
   n=6;
   a=random(n*n);
   a=join(algorithm_components(n,a))+a;
   p("\nMATRIX:");display(algorithm_components(n,a));

   aux=algorithm_Jacobi(a);
   d=aux#1;
   w=aux#2;
   nrot=aux#3;
   p("\nNROT:");display(nrot);

   rows=algorithm_components(n,a);
   for(i=1;i<=n;i=i+1){
      dd=d[i];
      ww=w[(1 ... n)+(i-1)*n];
      p("\nEIGENVALUE:"); display(dd);
      p("EIGENVECTOR:"); display(ww);
      aw="";
      for(j=1;j<=n;j=j+1)aw=aw:sum(ww*rows#j);
      p("MATRIX*EIGENVECTOR:"); display(aw);
      p("MATRIX*EIGENVALUE:"); display(ww*dd);
      if(i>100)break;
   }
}
 
entry test_algorithm_Sobol()
{
   rgl         = [<list>];
   rgl        <- [<l_width>,3];
   rgl        <- [<l_style>,<round>];
   s           = random(2*1000);
   s           = algorithm_Sobol(2,1000);
   s           = algorithm_components(2,s);
   x           = 400*(s#1);
   y           = 400*(s#2);
   xy          = algorithm_components(#x,x:y);
   rgl        <- [<line>]:xy;
   rgl        <- [<line>,0:0:400:0:400:400:0:400:0:0];
   rgl         = [<frame>,0:400:0:400,rgl];
   sgraba("K.rgl",rgl);
}

entry test_algorithm_Legendre()
{
   x           = ((-100) ... (100))/100; 
   s           = algorithm_Legendre(l=2,m=0,x);
   s           = algorithm_components(#x,x:s);
   out         = "";
   for(i=1;i<=#s;i=i+1)out=out:encode("%g ",s#i):"\n";
   graba(encode("p_%g",l):encode("_%g",m),out);
}

entry test_algorithm_Ylm()
{
   g           = algorithm_Ylm_grid(nphi=360,ntheta=180);
   theta       = g.theta;
   phi         = g.phi;
   w           = g.w;
   ya          = algorithm_Ylm(6,0,theta,phi);
   yb          = algorithm_Ylm(5,0,theta,phi);
   real        = ya.r*yb.r+ya.i*yb.i;
   imag        = ya.i*yb.r-ya.r*yb.i;
   p(sum(real*w):sum(imag*w));
}

entry test_algorithm_join_segments()
{
   end1=1:4:8:3:3:8:7;
   end2=2:5:6:4:2:7:6;
   line=algorithm_join_segments(end1,end2);
   display(line);
}

entry test_algorithm_sort_multiple()
{
   a=4:4:5:6:2:4;
   b=1:3:4:4:1:3;
   c=6:5:4:3:2:1;
   i=algorithm_sort_multiple([a,b,c]);
   for(k=1;k<=#i;k=k+1){
      j=i[k];
      p(a[j]:b[j]:c[j]);
   }
}

entry test_algorithm_3D_sect_A()
{
   x=0:2:4:3:5:3:5;
   y=0:0:0:2:2:1:1;
   z=0:0:0:0:0:2:2;
   cn= 1:2:4:6: 2:3:5:7: 2:5:4:6: 2:5:6:7;
   f = 1:1:1:1:1:0:0;
   tab=algorithm_3D_sect_A(cn,f);
   for(k=0;k<#tab;k=k+7){
      p(tab[k+(1 ... 7)]);
   }
}

entry test_algorithm_vector()
{
   display(x=0:2:4:3:5:3:5);
   display(y=0:0:0:2:2:1:1);
   display(z=0:0:0:0:0:2:2);
   display(algorithm_vector([x,y,z]));
}

entry test_algorithm_components()
{
   r=0:0:0:2:0:0:4:0:0:3:2:0:5:2:0:3:1:2:5:1:2;
   display(r);
   display(algorithm_components(3,r));
}

entry test_algorithm_dot_product()
{
   display(v1=1:2:3:4:5:6);
   display(v2=double(1:0:2));
   display(algorithm_dot_product(v1,v2,3));
}

entry test_algorithm_cross_product()
{
   display(v1=1:2:3:4:5:6);
   display(v2=double(1:2:3));
   display(algorithm_cross_product(v1,v2));
}

entry test_algorithm_fft()
{
   n=2^4;
   r=cos((0 ... (n-1))/n*8*atan(1));
   i=r*0;
   c=algorithm_vector([r,i]);
   display(c);
   t=algorithm_fft(c,1);
   display(t);
}

entry test_algorithm_rotate()
{
   alpha = 30 *atan(1)/45;
   beta  = 15 *atan(1)/45;
   q1    = cos(alpha/2):0:0:sin(alpha/2);
   m1    = algorithm_rotate_matrix(q1);
   q2    = cos(beta/2):sin(beta/2):0:0;
   m2    = algorithm_rotate_matrix(q2);
   m     = algorithm_rotate_product(m2,m1);
   m[10:11:12]=10:20:30;
   display(m);
   a=real(1 ... 6);
   display(a);
   b=algorithm_rotate_vector(m,a);
   display(b);
}
