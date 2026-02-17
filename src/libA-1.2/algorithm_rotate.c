/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_algorithm_rotate_vector2();
D*_algorithm_rotate_product2();
D*_algorithm_rotate_matrix1();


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


