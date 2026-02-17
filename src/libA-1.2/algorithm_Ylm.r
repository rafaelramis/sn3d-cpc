$==============================================================================
$$=algorithm_Ylm()
$$   y=algorithm_Ylm(l,m,theta,phi)
$$
$$   Return spherical harmonic of degree l (non negative integers) and 
$$   order m (0<=m<=l)
$$      y=sqrt((2l+1)(l-m)!/(4*pi*(l+m)!))*exp(i*m*phi)*
$$      algorithm_Legendre(l,m,cos(theta))
$$   theta and phi are real or double arrays of the same size.
$$   The result is an structure with y.r (real part) and y.i (imaginary part)
algorithm_Ylm(l,m,theta,phi)
{
   mod         = module(l,m,theta);
   mphi        = m*phi;
   real        = mod*cos(mphi);
   imag        = mod*sin(mphi);
   y           = [[<r>,<i>],real,imag];
   ?y          = <o>;
                 return(y);
}
local module(l,m,theta)
{
   factor      = sqrt((2*l+1)*factorial(l-m)/factorial(l+m)/4/pi());
   mod         = factor*algorithm_Legendre(l,m,cos(theta));
                 return(mod);
}
local pi()
{
   return(atan(double(1))*4);
}
local factorial(n)
{
   r=double(1);
   for(i=1;i<=n;i=i+1) r=r*i;
   return(r);
}
$==============================================================================
$$=algorithm_Ylm_grid(nphi,ntheta)
$$   g=algorith_Ylm_grid(nphi,ntheta)
$$
$$   This utility routine defines a spherical uniform grid
$$      nphi     - positive integer
$$      ntheta   - positive even integer
$$      g.phi    - longitudes (double array of size (nphi+1)*(ntheta+1))
$$                 0 <= phi <= 2*pi
$$                 the first nphi+1 values of phi correponds to first value of
$$                 latitude 
$$      g.theta  - latitudes (double array of size (nphi+1)*(ntheta+1))
$$                 0 <= theta <= pi
$$                 the first nphi+1 values of theta are equal
$$      g.w      - weight factors (double array of size (nphi+1)*(ntheta+1)),
$$                 such that if f=f(g.phi,g.theta) is a function defined in
$$                 the grid, sum(g.w,f) is the integral over unit sphere
algorithm_Ylm_grid(nphi,ntheta)
{
   if(ntheta%2==1)error("ntheta should be even");
   pi          = pi();
   nx          = nphi+1;
   ny          = ntheta+1;
   k           = 1 ... (nx*ny);
   ix          = (k-1)%nx+1;
   iy          = round((k-ix)/nx)+1;
   phi         = (ix-1)/(nx-1)*2*pi;
   theta       = (iy-1)/(ny-1)*pi;
   w           = (2-iy%2)*2/3;              $--average value ~ 1
   index       = pos(ix==1|ix==nx);         $--first and last longuitudes
   w[index]    = w[index]/2;                $--have 1/2 value
   w           = w*sin(theta);              $--latitude dependence 
   w           = 4*pi*w/sum(w);             $--normalize
   res         = [[<phi>,<theta>,<w>],phi,theta,w];
   ?res        = <o>;
   return(res);
}
$==============================================================================
