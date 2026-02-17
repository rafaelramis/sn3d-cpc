$$=algorithm_3D_sect_A()
$$     tab=algorithm_3D_sect_A(cn,f);
$$
$$  Finds isovalue surface on an unstructured solid.
$$     cn - conectivities cell-node (4 succesives indices to nodes
$$          for each tetrahedrical cell: base in CCW and top)
$$     f  - is a logic value in each vertex: 0=outise, 1=inside domain
$$  The result is returned as an array of triangular elements
$$     tab - integer array with 7 numbers for each triangle:
$$           the index of the intersected tetrahedra
$$           and the 3 vertices of the triange in CCW when observed from
$$           outside. Each vertex is a pair of numbers, the indices of
$$           the vertices of intersected tetrahedra.

algorithm_3D_sect_A(cn,f);

/*C*/

/*
  intersection of a tetrahedra with a 3d surface.
  given:
     tetrahedra of base 0,1,2 (counterclockwise) and cusp 3 with values
     i0,i1,i2,i3  (0 for outside, 1 for inside)
  return:
     pointer to an array of integers, first value is the number of
     triangular sections (0,1, or 2). Each defined by three vertices
     (in counterclockwise sense when observed from outside), and each
     vertex defined by a the segment between two tetrahedra vertices.
*/

static int *a(int i0,int i1,int i2,int i3)
{
   static int data[]={0, 0,0,0,0,0,0,  0,0,0,0,0,0,
                      1, 0,3,2,3,1,3,  0,0,0,0,0,0,
		      1, 0,2,1,2,2,3,  0,0,0,0,0,0,
		      2, 0,2,1,2,1,3,  0,3,0,2,1,3,
		      1, 0,1,1,3,1,2,  0,0,0,0,0,0,
		      2, 0,1,0,3,2,3,  1,2,0,1,2,3,
		      2, 0,1,1,3,2,3,  0,2,0,1,2,3,
		      1, 0,1,0,3,0,2,  0,0,0,0,0,0,
		      1, 0,1,0,2,0,3,  0,0,0,0,0,0,
		      2, 0,1,0,2,2,3,  1,3,0,1,2,3,
		      2, 0,1,1,2,2,3,  0,3,0,1,2,3,
		      1, 0,1,1,2,1,3,  0,0,0,0,0,0,
		      2, 0,2,0,3,1,3,  1,2,0,2,1,3,
		      1, 0,2,2,3,1,2,  0,0,0,0,0,0,
                      1, 0,3,1,3,2,3,  0,0,0,0,0,0,
		      0, 0,0,0,0,0,0,  0,0,0,0,0,0};
   return(data+(i0*8+i1*4+i2*2+i3)*13);
}

D *_algorithm_3D_sect_A2(D *cn,D *f)
{
   int nc,i,ii,*_cn,*_f;
   int *res;
   int *buffer,ibuffer,nbuffer;
   D *tab;
   if(!DRun){
      DLibera(cn); return(f);
   }
   cn     = __int1(cn);
   f      = __int1(f);
   if(!DRun){
      DError("algorithm_3D_sect_A : bad argument");
      DLibera(cn); return(f);
   }
   nc     = cn->n/4;
   _cn    = cn->p.i;
   _f     = f->p.i-1;
   nbuffer= 1024;
   ibuffer= 0;
   buffer = (int*)DMalloc(nbuffer*7*sizeof(int));
   for(i=0;i<nc;i++){
      ii     = i*4;
      res=a(_f[_cn[ii]],_f[_cn[ii+1]],_f[_cn[ii+2]],_f[_cn[ii+3]]);
      if(res[0]){
         int j,k;
         for(j=0;j<res[0];j++){
	    if(ibuffer==nbuffer*7){
	       nbuffer= 2*nbuffer;
	       buffer = (int*)DRealloc((char*)buffer,nbuffer*7*sizeof(int));
	    }
	    buffer[ibuffer++]=i+1;
	    for(k=j*6+1;k<j*6+7;k++)buffer[ibuffer++]=_cn[ii+res[k]];
	 }
      }
   }
   DLibera(cn); DLibera(f);
   tab=DCreaInt(ibuffer);
   for(i=0;i<ibuffer;i++)tab->p.i[i]=buffer[i];
   DFree((char*)buffer);
   return(tab);
}

/*C*/
