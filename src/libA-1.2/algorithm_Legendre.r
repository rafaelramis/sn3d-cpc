$==============================================================================
$$=algorithm_Legendre()
$$    p=algorithm_Legendre(l,m,x)
$$
$$    Return the associate Legendre function of degree l (positive) and
$$    order m (m<=l). The Condon-Shortley phase is included as in Abramowitz
$$    and Stegun 1972, Press et al. 1992, and Mathematica. 
$$       l     - non negative integer (degree)
$$       m     - non negative integer (order) such that m<=l
$$       x     - real of double array with values between -1 and 1
$$       p     - array of the same size and type than x
algorithm_Legendre(l,m,x)
{
   ls          = algorithm_Legendre_all(l,m,x);
                 return(ls##ls);
}
$==============================================================================
$$=algorithm_Legendre_all()
$$    p=algorithm_Legendre_all(l,m,x)
$$
$$    Return the associate Legendre functions of order m and degree from
$$    l to m, as a list of vectors with the same size as x.
$$    The Condon-Shortley phase is included as in Abramowitz
$$    and Stegun 1972, Press et al. 1992, and Mathematica
$$       l     = non negative integer (maximum degree)
$$       m     = non negative integer (order) such that m<=l
$$       x     - real of double array with values between -1 and 1
$$       p     - list of arrays of the same size and type than x
algorithm_Legendre_all(lmax,m,x)
{
   if(m>lmax)error("m should be less or equal than l");
   if(m<0)error("m should be greather or equal 0");
   x           = double(x);
   pmm         = double(1);
   for(i=1;i<=m;i=i+1) pmm=pmm*(1-2*i);
   pmm         = pmm*sqrt(fabs(1-x*x))^m;
   p           = [pmm];
   for(l=m;l<lmax;l=l+1){
      plm      = p##p;
      if(l==m){
         p    <- (2*l+1)*x*plm;
      }
      else{
         pl1m  = p#(#p-1);
         p    <- ((2*l+1)*x*plm-(l+m)*pl1m)/(l-m+1);
      }
   }
   return(p);
}
$==============================================================================
