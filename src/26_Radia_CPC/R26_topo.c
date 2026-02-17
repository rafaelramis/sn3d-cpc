/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_algorithm_components2();
D*_pos1();
D*_algorithm_vector1();
static D*_topo1();
D*_algorithm_struct0();
D*_algorithm_struct3();
D*_fabs1();
D*_R26_topo2();


#define FREE_LOCALS {int i;for(i=0;i<29;i++)F(v[i]);F(a0);F(a1);}
D*_R26_topo2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[29];static D*c[6];static D**g[8];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(4);
c[1]=DInt(1);
c[2]=DInt(2);
c[3]=DInt(3);
c[4]=DInt(6);
c[5]=DInt(0);
static_count+=12;
g[0]=DGlobal("<cn>");
g[1]=DGlobal("<tn>");
g[2]=DGlobal("<tc>");
g[3]=DGlobal("<ct>");
g[4]=DGlobal("<cc>");
g[5]=DGlobal("<fn>");
g[6]=DGlobal("<fc>");
g[7]=DGlobal("<v>");
ivez=0;}
{int i;for(i=0;i<29;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,_algorithm_components2(C(0),DLink(a1))));
F(DAsigna(v+1,SacaElemento(V(0),C(1))));
F(DAsigna(v+2,SacaElemento(V(0),C(2))));
F(DAsigna(v+3,SacaElemento(V(0),C(3))));
F(DAsigna(v+4,SacaElemento(V(0),C(0))));
F(DAsigna(v+0,_algorithm_components2(C(3),DLink(a0))));
F(DAsigna(v+5,SacaElemento(V(0),C(1))));
F(DAsigna(v+6,SacaElemento(V(0),C(2))));
F(DAsigna(v+7,SacaElemento(V(0),C(3))));
F(DAsigna(v+8,Extrae(V(5),V(1))));
F(DAsigna(v+9,Extrae(V(6),V(1))));
F(DAsigna(v+10,Extrae(V(7),V(1))));
F(DAsigna(v+11,Sub(Extrae(V(5),V(2)),V(8))));
F(DAsigna(v+12,Sub(Extrae(V(6),V(2)),V(9))));
F(DAsigna(v+13,Sub(Extrae(V(7),V(2)),V(10))));
F(DAsigna(v+14,Sub(Extrae(V(5),V(3)),V(8))));
F(DAsigna(v+15,Sub(Extrae(V(6),V(3)),V(9))));
F(DAsigna(v+16,Sub(Extrae(V(7),V(3)),V(10))));
F(DAsigna(v+17,Sub(Extrae(V(5),V(4)),V(8))));
F(DAsigna(v+18,Sub(Extrae(V(6),V(4)),V(9))));
F(DAsigna(v+19,Sub(Extrae(V(7),V(4)),V(10))));
F(DAsigna(v+20,Div(Add(Add(Mul(V(11),Sub(Mul(V(15),V(19)),Mul(V(16),V(18)))),Mul(V(12),Sub(Mul(V(16),V(17)),Mul(V(14),V(19))))),Mul(V(13),Sub(Mul(V(14),V(18)),Mul(V(15),V(17))))),C(4))));
F(DAsigna(v+21,_pos1(Gt(C(5),V(20)))));
if(DRun&&DTest(GetSize(V(21))))
{
F(DAsigna(v+0,Extrae(V(1),V(21))));
F(Reinserta(V(1),V(21),Extrae(V(2),V(21))));
F(Reinserta(V(2),V(21),V(0)));
F(DAsigna(&a1,_algorithm_vector1(DCreaLista4(V(1),V(2),V(3),V(4)))));
}
F(DAsigna(v+0,_topo1(DLink(a1))));
F(DAsigna(v+22,SacaElemento(V(0),C(1))));
F(DAsigna(v+23,SacaElemento(V(0),C(2))));
F(DAsigna(v+24,SacaElemento(V(0),C(3))));
F(DAsigna(v+25,SacaElemento(V(0),C(0))));
F(DAsigna(v+26,Sub(V(22),C(1))));
F(DAsigna(v+27,V(23)));
F(DAsigna(v+28,_algorithm_struct0()));
F(_algorithm_struct3(V(28),G(0),DLink(a1)));
F(_algorithm_struct3(V(28),G(1),V(22)));
F(_algorithm_struct3(V(28),G(2),V(23)));
F(_algorithm_struct3(V(28),G(3),V(24)));
F(_algorithm_struct3(V(28),G(4),V(25)));
F(_algorithm_struct3(V(28),G(5),V(26)));
F(_algorithm_struct3(V(28),G(6),V(27)));
F(_algorithm_struct3(V(28),G(7),_fabs1(V(20))));
if(DRun){D*r;
r=V(28);
FREE_LOCALS;return(r);}
if(!DRun)DError("R26_topo");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


/*C*/

/*------------------------------------------------
 standard includes
------------------------------------------------*/

#include <stdlib.h>

/*------------------------------------------------
 auxiliar rutine used to sort items based on 3 integer fields
------------------------------------------------*/

static int *ibuffer;

static int topo_compare(const void *a, const void *b)
{
    int i1, i2, dif;
    i1  = (*(int*)a) * 7;                    /* pointer to first item */
    i2  = (*(int*)b) * 7;                    /* pointer to second item */
    dif = ibuffer[i1] - ibuffer[i2];         /* compare the first fields */
    if(dif != 0) return(dif);
    dif = ibuffer[i1 + 1] - ibuffer[i2 + 1]; /* compare the second fields */
    if(dif != 0)return(dif);
    dif = ibuffer[i1 + 2] - ibuffer[i2 + 2]; /* compare third fields */
    return(dif);
}

/*------------------------------------------------
 entry point
------------------------------------------------*/

D *_topo1(D *cn)
{

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

    D *buffer,*index,*tn,*tc,*ct,*cc,*res;
    int nc,i,nt;

/*------------------------------------------------
 check status and arguments 
------------------------------------------------*/

    if(!DRun) return(cn);
    cn = __int1(cn);
    if(!DRun){
        DError("topo : bad argument");
        return(cn);
    }

/*------------------------------------------------
 create table with all triangles 
------------------------------------------------*/

    nc       = cn->n / 4;
    buffer   = DCreaInt(4 * 7 * nc);
    for(i = 0 ; i < nc ; i++){
        int *a, *b;
        a     = cn->p.i + i * 4;
        b     = buffer->p.i + i * 4 * 7;
        b[ 0] = a[1];   b[ 1] = a[2]; b[ 2] = a[3];
        b[ 7] = a[3];   b[ 8] = a[2]; b[ 9] = a[0];
        b[14] = a[0];   b[15] = a[1]; b[16] = a[3];
        b[21] = a[2];   b[22] = a[1]; b[23] = a[0];
        b[ 3] = b[10] = b[17] = b[24] = i + 1;
        b[ 4] = b[11] = b[18] = b[25] = 0;
        b[ 5] = i * 4 + 1;  
        b[12] = i * 4 + 2; 
        b[19] = i * 4 + 3; 
        b[26] = i * 4 + 4;
        b[ 6] = b[13] = b[20] = b[27] = 0;
    }

/*------------------------------------------------
 change order of triangles vertices 
------------------------------------------------*/

    for(i = 0 ; i < nc * 4 ; i++){
        int *b, t, f=0;
        b = buffer->p.i + i * 7;
        if(b[0] > b[1]){t = b[0] ; b[0] = b[1] ; b[1] = t ; f = 1 - f ;}
        if(b[1] > b[2]){t = b[1] ; b[1] = b[2] ; b[2] = t ; f = 1 - f ;}
        if(b[0] > b[1]){t = b[0] ; b[0] = b[1] ; b[1] = t ; f = 1 - f ;}
        if(f)          {t = b[3] ; b[3] = b[4] ; b[4] = t;}
        if(f)          {t = b[5] ; b[5] = b[6] ; b[6] = t;}
    }

/*------------------------------------------------
 sort triangles calling C routine 'qsort'
------------------------------------------------*/

    index   = DCreaInt(nc * 4);
    for(i = 0 ; i < nc * 4 ; i++) index->p.i[i] = i;
    ibuffer = buffer->p.i;
    qsort(index->p.i, index->n, sizeof(int), topo_compare);
   
/*------------------------------------------------
 join trianges
------------------------------------------------*/

    nt = 1;
    {
        int *a,*b;
        for(i = 1 ; i < nc * 4 ; i++){
            a = buffer->p.i + (index->p.i[i - 1]) * 7;
            b = buffer->p.i + (index->p.i[i]) * 7;
            if(a[0] == b[0] && a[1] == b[1] && a[2] == b[2]){ 
                if((a[3] > 0 && b[3] > 0) || (a[4] > 0 && b[4] > 0)){
	            DError("topo: bad topology");
                    DLibera(cn); DLibera(index); return(buffer);
	        }
	        a[3] += b[3];
	        a[4] += b[4];
	        a[5] += b[5];
	        a[6] += b[6];
            }
 	    else{
	        index->p.i[nt] = index->p.i[i];
	        nt++;
	    }
        }
    }
 
/*------------------------------------------------
 create final arrays 
------------------------------------------------*/

    tn     = DCreaInt(nt*3);
    tc     = DCreaInt(nt*2);
    ct     = DCreaInt(nc*4);
    cc     = DCreaInt(nc*4);
    res    = DCreaLista();
             DInserta(res,tn);
             DInserta(res,tc);
             DInserta(res,ct);
             DInserta(res,cc);
 
/*------------------------------------------------
 fill in final arrays 
------------------------------------------------*/

    {
        int j=0, *itn, *itc, *ict, *icc;
        itn =  tn->p.i;
        itc =  tc->p.i;
        ict =  ct->p.i;
        icc =  cc->p.i;
        for(i = 0 ; i < nc * 4 ; i++) icc[i] = 0;
        for(i = 0 ; i <nt ; i++){
            int *a;
            a    = buffer->p.i + (index->p.i[i]) * 7;
            itn[i * 3    ] = a[0];
            itn[i * 3 + 1] = a[1];
            itn[i * 3 + 2] = a[2];
            itc[i * 2    ] = a[3];
            itc[i * 2 +1 ] = a[4];
            if(a[3] > 0) ict[a[5] - 1] = i + 1;
            if(a[4] > 0) ict[a[6] - 1] = i + 1;
            if(a[3] > 0 && a[4] > 0){
                icc[a[5] - 1] = a[4];
                icc[a[6] - 1] = a[3];
	    }
        }
    }
   
/*------------------------------------------------
 clean memory and return
------------------------------------------------*/

    DLibera(cn); DLibera(index); DLibera(buffer);
    return(res);
}

/*C*/


