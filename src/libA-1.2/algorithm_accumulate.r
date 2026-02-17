$$=algorithm_accumulate()
$$   out=algorithm_accumulate(index,in,sz)
$$   out=algorithm_accumulate(index,in)
$$
$$   Accumulate the value in 'in' in the positions defined by 'index'.
$$   E.g., if index=1:2:1, in=1:4:5, sz=3
$$      out[1] = in[1] + in[3] = 6
$$      out[2] = in[2] = 4
$$      out[3] = 0
$$   If the size of 'index' is M times the size of 'in', each value in 'in'
$$   is used in M consecutive values of 'index'.
$$   Example: index=nodes of triangles, in=mass of triangles, out=mass of
$$   nodes (multiplied by 3)
$$
$$   index - array of NxM integer numbers (converted to integer)
$$   in    - array N numbers (if precision lower than double, it is
$$           converted to real)
$$   sz    - size of the output data or maximum value in index
$$   out   - real of double array of size 'sz', of the type determined by
$$           'in' (real or double)
$$
$$   WARNING: for efficiency, the values in 'index' are not checked
$$   in is required 1 <= index[k] <= sz
algorithm_accumulate(index,in)
{
   return(algorithm_accumulate(index,in,max(index)));
}
algorithm_accumulate(index,in,sz);
/*C*/
D *_algorithm_accumulate3(D *index,D *in,D *size)
{
   D *res;
   int n,m,nn,i,j,k;
   if(!DRun){
      DLibera(index);DLibera(in);return(size);
   }
   index       = __int1(index);
   if(in->t<D_TIPO_DOUBLE) in=__real1(in);
   else                    in=__double1(in);
   size        = __int1(size);
   if(!DRun||in->n==0||size->n!=1){
      DError("algorithm_accumulate : bad argument");
      DLibera(index);DLibera(in);return(size);
   }
   n    = in->n;
   m    = index->n/n;
   nn   = size->p.i[0];
   if(in->t==D_TIPO_REAL){
      res  = DCreaReal(nn); for(i=0;i<nn;i++) res->p.r[i]=0;
      k=0;
      for(i=0;i<n;i++){
         for(j=0;j<m;j++){
	    res->p.r[index->p.i[k]-1]+=in->p.r[i];
            k++;
         }
      }
   }
   else{
      res  = DCreaDouble(nn); for(i=0;i<nn;i++) res->p.d[i]=0;
      k=0;
      for(i=0;i<n;i++){
         for(j=0;j<m;j++){
	    res->p.d[index->p.i[k]-1]+=in->p.d[i];
            k++;
         }
      }
   }
   DLibera(index);DLibera(in);DLibera(size);return(res);
}
/*C*/
