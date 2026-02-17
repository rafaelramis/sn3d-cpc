$==============================================================================
$$=R26_derdepo()
$$   res=R26_derdepo(area, areac, control, cn, ct, np, volambda, tc)
$$
$$   Compute approximation to matrix M_ij = partial Q_i / partial F_j for a 
$$   given direction and per unit of solid angle
$$
$$   Input:
$$
$$      *area      - "vector areas of interfaces"
$$      *areai     - "projected areas"
$$      control    - integer flag: 
$$                   1 - print everything, 
$$                   0 - no print
$$      *cn        - 'cell-to-node'
$$      *ct        - 'cell-to-triangle'
$$      *np        - 'number of nodes'
$$      *volambda  - cell volumes divided by mean-free-path
$$      *tc        - 'triangle-to-cell' 
$$
$$   Output:
$$
$$       res.m     - cell contribution matrices of M_ij. In each cell, 16 
$$                   elements corresponding to the derivatives of deposition of
$$                   cell nodes with respect to source funtion at cell nodes.
$$                   The first 4 elements in each matrix correspond to 
$$                   the index i of the first node of the cell, and the
$$                   four indices j of the four nodes as sorted in the 
$$                   cell-to-node connectivity array (cn)
$$                   The matrices are packed in an double array of size 16*nc
$$       res.md    - diagonal of M_ij (double array of size np)
$$       res.L     - optical depth of the cell 
$$                   (double of size nc)
$$       res.beta  - radiation attenuation factor (1 - exp(-L))    
$$                   (double of size nc)
$$       res.gamma - factor (1- (1 + L) * exp(-L)) / L
$$                   (double of size nc)
$$
$$   NOTE: standard arguments marked with asherisk are described elsewere
$$         in detail
$$
$$   NOTE: arrays res.L, res.beta, and res.gamma are used internally and
$$         are returned by debugging purposes
$$
$$          Global variable TESTINDICES forces an expensive check of
$$          the range of array indices
$==============================================================================

R26_derdepo(area, areai, control, cn, ct, np, volambda, tc){

$-------------------------------------------------
$ verify arguments type and size
$-------------------------------------------------

    nt = verify(area     , "area"     , <double> , *) / 3;
         verify(areai    , "areai"    , <double> , nt);
         verify(control  , "control"  , <int>    , 1);
    nc = verify(cn       , "cn"       , <int>    , *) / 4;
         verify(ct       , "ct"       , <int>    , nc * 4);
         verify(np       , "np"       , <int>    , 1);
         verify(volambda , "volambda" , <double> , nc);  
         verify(tc       , "tc"       , <int>    , nt * 2);  

$-------------------------------------------------
$ check ranges of indices (this time consuming task
$ is not necessary in a debugged code)
$------------------------------------------------

    if(TESTINDICES){
        if(max(cn) > np | min(cn) < 1){
            error("bad indices in 'cn'");
        }
        if(max(ct) > nt | min(ct) < 1){
            error("bad indices in 'ct'");
        }
        if(max(tc) > nc){
            error("bad indices in 'tc'");
        }
    }

$-------------------------------------------------
$ perform calculation
$-------------------------------------------------

    if(1){
        res  = derdepo(area, areai, control, cn, ct, np, volambda, tc);
        res  = [[<m>,<L>,<beta>,<gamma>,<md>]]:res;
        ?res = <o>;
        return(res);
    }
}

$==============================================================================
$ check the type and size of r94 variables
$==============================================================================

local verify(var, name, type, size)
{
    if(type == <int>){
        if(?var != ?1) error("bad argument: '":name:"' not integer");
    }
    else if(type == <double>){
        if(?var != ?double(1)) error("bad argument: '":name:"' not double");
    }
    if(?size){
        if(#var != size) error("bad argument: '":name:"' size ":
                               encode("%g",#var):
                               " not equal to ":encode("%g",size));
    }
    else{
        return(#var);
    }
}

$==============================================================================
$ C-Routine callable from r94
$==============================================================================

local derdepo(area, areai, control, cn, ct, np, volambda, tc);

$-------------------------------------------------
$ this comment indicates the beginning of C-code
$-------------------------------------------------

/*C*/

/*------------------------------------------------
 standard C libraries and a flag to allow debug messages
------------------------------------------------*/

#define DEBUG 1
#include <stdio.h>
#include <math.h>

/*------------------------------------------------
 entry point
------------------------------------------------*/

static D *_derdepo8(D *_area, D *_areai, D *_control, D *_cn, D *_ct, D *_np,
D *_volambda, D *_tc){

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

    D *res;                                   /* return variable */
    int print;                                /* print control */
    int i, j, k ;                             /* loop indices */
    double dummy;                             /* auxiliar */
    int cell;                                 /* cell index */
    int nc, np, (*cn)[4], (*ct)[4], (*tc)[2]; /* connectivities */
    double *volambda, *areai, (*area)[3];     /* pointers to variables */
    double *L, *beta, *gamma;                 /* pointers to variables */
    double *m, *md;                           /* matrix and its diagonal */

/*------------------------------------------------
 initialization of local variables from arguments.
 in some cases, the pointer are adjusted so that
 index=1 points to the beginning of the array
------------------------------------------------*/

    print    = _control->p.i[0];
    nc       = _volambda->n;
    np       = _np->p.i[0];
    cn       = (int(*)[4])    (_cn->p.i - 4);
    ct       = (int(*)[4])    (_ct->p.i - 4);
    tc       = (int(*)[2])    (_tc->p.i - 2);
    area     = (double(*)[3]) (_area->p.d - 3);
    areai    = _areai->p.d - 1;
    volambda = _volambda->p.d - 1;
    res      = DCreaLista();
               DInserta(res,DCreaDouble(nc*16));
               DInserta(res,DCreaDouble(nc));
               DInserta(res,DCreaDouble(nc));
               DInserta(res,DCreaDouble(nc));
               DInserta(res,DCreaDouble(np));
    m        = res->p.l[0]->p.d;
    L        = res->p.l[1]->p.d - 1;
    beta     = res->p.l[2]->p.d - 1;
    gamma    = res->p.l[3]->p.d - 1;
    md       = res->p.l[4]->p.d - 1;
    for(i = 1 ; i <= np ; i++) md[i] = 0;

#if DEBUG
    if(print)printf("enter derdepo()\n");
#endif

/*------------------------------------------------
 first loop on cells: compute coefficients
------------------------------------------------*/

    for(cell=1;cell<=nc;cell++){
        double AT=0;

#if DEBUG
        if(print){
            printf("   phase 1 - process cell = %d\n", cell);
            printf("      nodes: %d %d %d %d\n",
                   cn[cell][0], cn[cell][1], cn[cell][2], cn[cell][3]);
        }
#endif

        for(i = 0 ; i < 4 ; i++){
           int face;
           face  = ct[cell][i];
           if(tc[face][0] == cell) dummy =  areai[face];
           else                    dummy = -areai[face];
           if(dummy > 0) AT += dummy;

#if DEBUG
           if(print) printf("      A[%d] = %g\n", face, dummy);
#endif

        }
        L[cell]  = volambda[cell] / AT;
        if(L[cell] < 0.01){
           double l, z;
           l           = L[cell];
           z           = -l / 720 * (360 - l * (120 - l * (30 - l * (6 - l))));
           beta[cell]  = dummy = l * (1 + z);
           gamma[cell] = z + dummy;
        }
        else{
           double l, beta1;
           l             = L[cell];
           beta1         = exp(-l);
           beta[cell]    = dummy = 1 - beta1;
           gamma[cell]   = dummy / l - beta1;
        }

#if DEBUG
        if(print){
            printf("      AT     = %g\n", AT);
            printf("      L      = %g\n", L[cell]);
            printf("      beta   = %g\n", beta[cell]);
            printf("      gamma  = %g\n", gamma[cell]);
        }
#endif

    }

/*------------------------------------------------
 second loop on cells: the contribution to matrix 
------------------------------------------------*/

    for(cell = 1 ; cell <= nc ; cell++){
        double A[4], AT=0, AH[4], S=0, SA=0;

#if DEBUG
        if(print) printf("   phase 2 - process cell = %d\n",cell);
#endif

/*------------------------------------------------
 loop over cell faces
------------------------------------------------*/

        for(i = 0 ; i < 4 ; i++){      
            int face, next;
            face  = ct[cell][i];       /* cell face */

/*------------------------------------------------
 compute face signed area A[i]
------------------------------------------------*/

            if(tc[face][0] == cell) {
                dummy = A[i] = areai[face];
                next  = tc[face][1]; 
            }
            else{
                dummy = A[i] = -areai[face];
                next  = tc[face][0]; 
            }
            if(dummy>0) AT += dummy;   /* accumulate total area */


/*------------------------------------------------
 compute face effective area AH[i]
------------------------------------------------*/

            if(next>0){                /* a neighbor cell exists */
                AH[i] = A[i] * sqrt(beta[next]);
            }
            else if(next == 0){        /* boundary face (vacuum) */
                AH[i] = 0;
            }
            else{                      /* boundary face (mirror) */
                double AI0, AI1, AI2, factor, Ar=0;
                int facej;
                AI0     = area[face][0];
                AI1     = area[face][1];
                AI2     = area[face][2];
                factor  = 2 * areai[face] / (AI0 * AI0 + AI1 * AI1 + AI2 * AI2);
                AI0    *= factor;
                AI1    *= factor;
                AI2    *= factor;

#if DEBUG
                if(print)printf("      reflected cell on face %d\n",face);
#endif 

                for(j = 0 ; j < 4 ; j++){       /* loop on faces */
                    double Ap;
                    facej   = ct[cell][j];
                    Ap      = areai[facej];
                    Ap     -= AI0*area[facej][0];
                    Ap     -= AI1*area[facej][1];
                    Ap     -= AI2*area[facej][2];
                    if(tc[facej][0] != cell)Ap = -Ap;

#if DEBUG
                    if(print)printf("         reflected face %d = %g\n",
                                    facej, Ap);
#endif

                    if(Ap>0) Ar += Ap;
                }
                {
                    double l,z,beta;
                    l       = volambda[cell]/Ar;
                    if(l<0.01){
                        z    = -l / 720 * (360 - l * (120 - l * (30 - l 
                               * (6 - l))));
                        beta = l * (1 + z);
                    }
                    else{
                        beta = 1 - exp(-l);
                    }
                    AH[i] = sqrt(beta) * A[i];

#if DEBUG
                    if(print){
                        printf("         area of reflected cell = %g\n", Ar);
                        printf("         optical depth          = %g\n", l);
                        printf("         value of beta          = %g\n", beta);
                    }
#endif

                }
            }

#if DEBUG
            if(print){
                printf("      face %3d (from %3d to %3d) A=%12g AH=%12g\n",
                face, cell, next, A[i], AH[i]);
            }
#endif

/*------------------------------------------------
 accumulated values 
------------------------------------------------*/

            S    += AH[i];
            SA   += fabs(AH[i]);
        }

#if DEBUG
        if(print){
            printf("      S     = %g\n", S);
            printf("      SA    = %g\n", SA);
        }
#endif

/*------------------------------------------------
 Compose matrix for this cell
------------------------------------------------*/

        {
            double b, f1, alpha1, f2L, alpha2L;
            double b0, b1, b2, c0, c1, c2, B, C;
            double *matrix;
            matrix  = m + (cell - 1) * 16;
            b       = beta[cell];
            f1      = b;
            alpha1  = b;
            f2L     = gamma[cell];
            alpha2L = gamma[cell];
            b1      = b * alpha1 / 3; 
            b2      = f1 / 3;
            b0      = b2 * SA - AT * (b + b1) / 2;
            c1      = f2L / (AT * 9);
            c2      = b * alpha2L / (AT * 9);
            c0      = c1 * S;
            for(i = 0 ; i < 4 ; i++){
                B    = b0 + b1 * fabs(A[i]) - b2 * fabs(AH[i]);
                C    = c0 - c1 * AH[i] - c2 * A[i];
                for(j = 0 ; j < 4 ; j++){
                    matrix[j + 4*i]           = C * A[j];
                    if(i == j) matrix[5 * i] += B;
                }
                md[cn[cell][i]] += B + C * A[i];
            }

#if DEBUG
            if(print){
                for(i = 0 ; i < 4 ; i++){
                    printf("      [ ");
                    for(j = 0 ; j < 4 ; j++) printf("%12g ", matrix[i * 4 + j]);
                    printf(" ]\n");
                }
            }
#endif

      }
   }

/*------------------------------------------------
 clean memory and return
------------------------------------------------*/

#if DEBUG 
   if(print) printf("exit derdepo()\n");
#endif

   DLibera(_area); DLibera(_areai); DLibera(_control);  DLibera(_cn);   
   DLibera(_ct);   DLibera(_np);    DLibera(_volambda); DLibera(_tc);
   return(res);
}
/*C*/
