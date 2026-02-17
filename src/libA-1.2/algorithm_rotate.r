$$=algorithm_rotate_vector()
$$   b=algorithm_rotate_vector(m,a)
$$
$$   this routine performs coordinate transformation
$$      m is a 12 elements vector
$$      a is a 3xn vector
$$   perform the operation
$$      / b1  b4  .. \     / m1  m4  m7  m10 \     / a1  a4  .. \
$$      | b2  b5  .. |  =  | m2  m5  m8  m11 |  x  | a2  a5  .. |
$$      | b3  b6  .. |     | m3  m6  m9  m12 |     | a3  a6  .. |
$$      \  1   1  .. /     \  0   0   0   1  /     \  1   1  .. /
$$
$$      b[i]  =m[1]*a[i]+m[4]*a[i+1]+m[7]*a[i+2]+m[10]
$$      b[i+1]=m[2]*a[i]+m[5]*a[i+1]+m[8]*a[i+2]+m[11]
$$      b[i+2]=m[3]*a[i]+m[6]*a[i+1]+m[9]*a[i+2]+m[12]
$$   for i=1,4,...,(3*n-2)
$$

algorithm_rotate_vector(m,a);

/*C*/

D* _algorithm_rotate_vector2(D *m,D *a)
{
   D * b;
   int type,n,k;
   if(!DRun){DLibera(m);return(a);}
   type = (m->t)>(a->t)?(m->t):(a->t);
   if(type<=D_TIPO_REAL){
      type=D_TIPO_REAL;
      m=__real1(m);
      a=__real1(a);
      b=DCreaReal(a->n);
   }
   else{
      type=D_TIPO_DOUBLE;
      m=__double1(m);
      a=__double1(a);
      b=DCreaDouble(a->n);
   }
   if(!DRun||m->n!=12){
      DError("algorithm_rotate_vector : bad argument");
      DLibera(m);DLibera(a);return(b);
   }
   n=a->n/3;
   if(type==D_TIPO_REAL){
      real b1,b2,b3,a1,a2,a3,m1,m2,m3,m4,m5,m6,m7,m8,m9,m10,m11,m12,*pm;
      pm = m->p.r;
      m1 = pm[0];  m2 = pm[1];  m3 = pm[2];  m4 = pm[3];
      m5 = pm[4];  m6 = pm[5];  m7 = pm[6];  m8 = pm[7];
      m9 = pm[8];  m10= pm[9];  m11= pm[10]; m12= pm[11];
      for(k=0;k<3*n;k=k+3){
         a1=a->p.r[k];
         a2=a->p.r[k+1];
         a3=a->p.r[k+2];
         b->p.r[k]   =m1*a1+m4*a2+m7*a3+m10;
         b->p.r[k+1] =m2*a1+m5*a2+m8*a3+m11;
         b->p.r[k+2] =m3*a1+m6*a2+m9*a3+m12;
      }
   }
   else{
      double b1,b2,b3,a1,a2,a3,m1,m2,m3,m4,m5,m6,m7,m8,m9,m10,m11,m12,*pm;
      pm = m->p.d;
      m1 = pm[0];  m2 = pm[1];  m3 = pm[2];  m4 = pm[3];
      m5 = pm[4];  m6 = pm[5];  m7 = pm[6];  m8 = pm[7];
      m9 = pm[8];  m10= pm[9];  m11= pm[10]; m12= pm[11];
      for(k=0;k<3*n;k=k+3){
         a1=a->p.d[k];
         a2=a->p.d[k+1];
         a3=a->p.d[k+2];
         b->p.d[k]   =m1*a1+m4*a2+m7*a3+m10;
         b->p.d[k+1] =m2*a1+m5*a2+m8*a3+m11;
         b->p.d[k+2] =m3*a1+m6*a2+m9*a3+m12;
      }
   }
   DLibera(m);DLibera(a);return(b);
}

/*C*/

$$=algorithm_rotate_product()
$$   c=algorithm_rotate_product(a,b)
$$
$$   this routine performs multiplication of two transformation matrices
$$      a, b and c  are 12 elements real vectors
$$   perform the operation
$$      / c1  c4  c7  c10 \     / a1  a4  a7  a10 \     / b1  b4  b7  b10 \
$$      | c2  c5  c8  c11 |  =  | a2  a5  a8  a11 |  x  | b2  b5  b8  b11 |
$$      | c3  c6  c9  c12 |     | a3  a6  a9  a12 |     | b3  b6  b9  b12 |
$$      \  0   0   0   1  /     \  0   0   0   1  /     \  0   0   0   1  /

algorithm_rotate_product(a,b);

/*C*/

D* _algorithm_rotate_product2(D *a,D *b)
{
   int type,k;
   D *c;
   if(!DRun){DLibera(a);return(b);}
   type = (a->t)>(b->t)?(a->t):(b->t);
   if(type<=D_TIPO_REAL){
      type=D_TIPO_REAL;
      a=__real1(a);
      b=__real1(b);
   }
   else{
      type=D_TIPO_DOUBLE;
      a=__double1(a);
      b=__double1(b);
   }
   if(!DRun||a->n!=12||b->n!=12){
      DError("algorithm_rotate_product : bad argument");
      DLibera(a);return(b);
   }
   if(type==D_TIPO_REAL){
      c=DCreaReal(12);
      real b1,b2,b3,a1,a2,a3,m1,m2,m3,m4,m5,m6,m7,m8,m9,m10,m11,m12,*pm;
      pm = a->p.r;
      m1 = pm[0];  m2 = pm[1];  m3 = pm[2];  m4 = pm[3];
      m5 = pm[4];  m6 = pm[5];  m7 = pm[6];  m8 = pm[7];
      m9 = pm[8];  m10= pm[9];  m11= pm[10]; m12= pm[11];
      for(k=0;k<12;k=k+3){
         a1=b->p.r[k];
	 a2=b->p.r[k+1];
	 a3=b->p.r[k+2];
	 if(k<9){
	    c->p.r[k]   =m1*a1+m4*a2+m7*a3;
            c->p.r[k+1] =m2*a1+m5*a2+m8*a3;
            c->p.r[k+2] =m3*a1+m6*a2+m9*a3;
         }
         else{
            c->p.r[k]   =m1*a1+m4*a2+m7*a3+m10;
            c->p.r[k+1] =m2*a1+m5*a2+m8*a3+m11;
            c->p.r[k+2] =m3*a1+m6*a2+m9*a3+m12;
         }
      }
   }
   else{
      c=DCreaDouble(12);
      double b1,b2,b3,a1,a2,a3,m1,m2,m3,m4,m5,m6,m7,m8,m9,m10,m11,m12,*pm;
      pm = a->p.d;
      m1 = pm[0];  m2 = pm[1];  m3 = pm[2];  m4 = pm[3];
      m5 = pm[4];  m6 = pm[5];  m7 = pm[6];  m8 = pm[7];
      m9 = pm[8];  m10= pm[9];  m11= pm[10]; m12= pm[11];
      for(k=0;k<12;k=k+3){
         a1=b->p.d[k];
	 a2=b->p.d[k+1];
	 a3=b->p.d[k+2];
	 if(k<9){
	    c->p.d[k]   =m1*a1+m4*a2+m7*a3;
            c->p.d[k+1] =m2*a1+m5*a2+m8*a3;
            c->p.d[k+2] =m3*a1+m6*a2+m9*a3;
         }
         else{
            c->p.d[k]   =m1*a1+m4*a2+m7*a3+m10;
            c->p.d[k+1] =m2*a1+m5*a2+m8*a3+m11;
            c->p.d[k+2] =m3*a1+m6*a2+m9*a3+m12;
         }
      }
   }
   DLibera(a);DLibera(b);return(c);
}

/*C*/

$$=algorithm_rotate_matrix()
$$   m=algorithm_rotate_matrix(q)
$$
$$   Generate a 12-element tranformation matrix from quaternion q=q0:qx:qy:qz
$$
$$   /  m1 m4 m7 m10 \
$$   |  m2 m5 m8 m11 |  = 
$$   \  m3 m6 m9 m12 /
$$
$$   / q0^2+qx^2-qy^2-qz^3      2(qx*qy-q0*qz)         2(qx*qz+q0*qy)     0 \
$$   |   2(qx*qy+q0*qz)       q0^2-qx^2+qy^2-qz^3      2(qy*qz-q0*qx)     0 |
$$   \   2(qx*qz-q0*qy)         2(qy*qz+q0*qx)       q0^2-qx^2-qy^2+qz^3  0 /

algorithm_rotate_matrix(q);

/*C*/

D* _algorithm_rotate_matrix1(D *q)
{
   D *m;
   if(!DRun)return(q);
   if(q->t<=D_TIPO_REAL){
      q=__real1(q);
   }
   else{
      q=__double1(q);
   }
   if(!DRun||q->n!=4){
      DError("algorithm_rotate_matrix : bad argument");
      return(q);
   }
   if(q->t<=D_TIPO_REAL){
      real q0,qx,qy,qz;
      q0   = q->p.r[0];
      qx   = q->p.r[1];
      qy   = q->p.r[2];
      qz   = q->p.r[3];
      m    = DCreaReal(12);
      m->p.r[0] = q0*q0+qx*qx-qy*qy-qz*qz;
      m->p.r[1] = 2*(qx*qy+q0*qz);
      m->p.r[2] = 2*(qx*qz-q0*qy);
      m->p.r[3] = 2*(qx*qy-q0*qz);
      m->p.r[4] = q0*q0-qx*qx+qy*qy-qz*qz;
      m->p.r[5] = 2*(qy*qz+q0*qx);
      m->p.r[6] = 2*(qx*qz+q0*qy);
      m->p.r[7] = 2*(qy*qz-q0*qx);
      m->p.r[8] = q0*q0-qx*qx-qy*qy+qz*qz;
      m->p.r[9] = m->p.r[10] = m->p.r[11] = 0;
   }
   else{
      double q0,qx,qy,qz;
      q0   = q->p.d[0];
      qx   = q->p.d[1];
      qy   = q->p.d[2];
      qz   = q->p.d[3];
      m    = DCreaDouble(12);
      m->p.d[0] = q0*q0+qx*qx-qy*qy-qz*qz;
      m->p.d[1] = 2*(qx*qy+q0*qz);
      m->p.d[2] = 2*(qx*qz-q0*qy);
      m->p.d[3] = 2*(qx*qy-q0*qz);
      m->p.d[4] = q0*q0-qx*qx+qy*qy-qz*qz;
      m->p.d[5] = 2*(qy*qz+q0*qx);
      m->p.d[6] = 2*(qx*qz+q0*qy);
      m->p.d[7] = 2*(qy*qz-q0*qx);
      m->p.d[8] = q0*q0-qx*qx-qy*qy+qz*qz;
      m->p.d[9] = m->p.d[10] = m->p.d[11] = 0;
   }
   DLibera(q);return(m);
}
/*C*/
