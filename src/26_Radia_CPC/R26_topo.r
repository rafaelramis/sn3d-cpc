$==============================================================================
$$=R26_topo()
$$   res = R26_topo(r,cn)
$$
$$   Compute topology of a 3D grid
$$
$$   Input:
$$
$$      *r      - 3d-coordinates
$$      *cn     - cell-to-node connectivity (nodes in arbitrary order)
$$
$$   Output:
$$
$$      *res.cn - cell-to-node connectivity (sorted for positive volumes)
$$      *res.tn - triangle-to-node connectivity
$$      *res.tc - triangle-to-cell connectivity
$$      *res.ct - cell-to-triangle connectivity
$$      *res.cc - cell-to-cell connectivity
$$      res.fc  - hydro-face-to-cell connectivity (not used in radiation)
$$      res.fn  - hydro-face-to-node connectivity (not used in radiation)
$$      res.v   - volume of cells 
$$
$$   NOTES: Quantities marked with astherisc are described elsewere in detail
$==============================================================================

R26_topo(r,cn){

$-------------------------------------------------
$ sort nodes in appropriate order so that cell volumes are positive
$-------------------------------------------------

    aux = algorithm_components(4, cn);
    i0  = aux#1;      i1 = aux#2;      i2 = aux#3;     i3  = aux#4;
    aux = algorithm_components(3, r);
    x   = aux#1;      y  = aux#2;      z  = aux#3;
    x0  = x[i0];      y0 = y[i0];      z0 = z[i0];
    ax  = x[i1] - x0; ay = y[i1] - y0; az = z[i1] - z0;
    bx  = x[i2] - x0; by = y[i2] - y0; bz = z[i2] - z0;
    cx  = x[i3] - x0; cy = y[i3] - y0; cz = z[i3] - z0;
    v   = (ax * (by * cz - bz * cy)
        +  ay * (bz * cx - bx * cz)
        +  az * (bx * cy - by * cx)) / 6;
    ii  = pos(v<0);
    if(#ii){
        aux    = i0[ii];
        i0[ii] = i1[ii];
        i1[ii] = aux;
        cn     = algorithm_vector([i0,i1,i2,i3]);
    }

$-------------------------------------------------
$ obtain standard topology
$-------------------------------------------------

    aux  = topo(cn);
    tn   = aux#1;
    tc   = aux#2;
    ct   = aux#3;
    cc   = aux#4;

$-------------------------------------------------
$ face definitions for hydrodynamics
$-------------------------------------------------

    fn          = tn-1;   $-- index from zero to number of nodes
    fc          = tc;     $-- index from zero (external cell) to number of
                          $-- ordinary cells
$-------------------------------------------------
$ pack results and return
$-------------------------------------------------

    res         = algorithm_struct();
    algorithm_struct(res,<cn>,cn);
    algorithm_struct(res,<tn>,tn);
    algorithm_struct(res,<tc>,tc);
    algorithm_struct(res,<ct>,ct);
    algorithm_struct(res,<cc>,cc);
    algorithm_struct(res,<fn>,fn);
    algorithm_struct(res,<fc>,fc);
    algorithm_struct(res,<v>, fabs(v));
    return(res);
}

$==============================================================================
$  C-Routine callable from r94
$------------------------------------------------------------------------------
$
$  [tn, tc, ct, cc] = topo(cn)
$
$  Return triangle-node, triangle-cell, cell-triangle, and cell-to-cell
$  connectivities from cell-node connectivity
$
$  Definitions:
$     index - integer number labelling some geometric elements. For example,
$             the nodes of a grid. Properties of the elements can be put 
$             in linear arrays; from the index one can retrieve the property.
$             For example, the coordinates of a grid node.
$             A zero value means that the element does not exist.
$     cn    - cell to node connectivity for a non-structured solid composed
$             of tetrahedra. Is a linear array with 4 indices for each
$             tetrahedra. Standard orientation: the first 3 indices
$             define the base in counterclock sense.
$     tn    - triangle to node connectivity for a non-structured 
$             3d surface composed of triangles.
$             Is a linear array with 3 indices for each triangle.
$             Standard orientation: the triangle nodes are given in
$             counterclock sense whe observed from outside.
$     tc    - triangle to cell connectivity, for each triangle the index of
$             the cells in both sides, the first is the one where the 
$             normal is pointing. Zero means no cell.
$     ct    - cell to triangle connectivity: for each cell the number of
$             triangles. Ordered such that each triangle is oposite to the 
$             corresponding cell node in cn.
$     cc    - cell to cell connectivity: for each cell the number of
$             adjacent cell. Zero means no cell. 
$             Ordered such that each cell is oposite to the 
$             corresponding cell node in cn.
$
$     This routine is an adapted version of [25_octo]/O25_003.r that in
$     turn was addapted from [21_Radia]/SV_Topo_001.r and [ray-2.1]/ray_topo3d
$
$     The algorithm is described in [doc-multi3d_2009]/multi3d_2009.tex
$     where an example is given.
$==============================================================================

local topo(cn);

$-------------------------------------------------
$ this comment indicates the beginning of C-code
$-------------------------------------------------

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
