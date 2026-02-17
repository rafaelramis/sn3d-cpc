$==============================================================================
$$=R26_order()
$$   res = R26_order(dep, order)
$$
$$   Algorithm to sort cells for radiation transport. The grid is defined by
$$   the dependence array 'dep'. 
$$      dep - for a given cell i:
$$            dep[5 * (i - 1) + 1] - number of upstream cells
$$            dep[5 * (i - 1) + 2] - number of downstream cells (maximum of 3)
$$            dep[5 * (i - 1) + 3] - downstream cell #1 
$$            dep[5 * (i - 1) + 4] - downstream cell #2 
$$            dep[5 * (i - 1) + 5] - downstream cell #3
$$            (integer array of size 5 * nc)
$$
$$   The rules are
$$      - a cell can be solved only when all upstreams cells are solved
$$      - a counter of unsolved upstream cells is maintained for each cell
$$      - after a cell has been solved, the counters of their downstreams 
$$        cells is decremented
$$
$$   Sometimes, a deadlock situation can occur; no cell have its counter equal 
$$   to zero. In that case, a non-solvable cell is selected, the 'unsol'
$$   variable (whose value is the number of cell-to-cell interfaces 
$$   artificially solved) is incremented by the counter of this cell, and 
$$   the counter of this cell is set to zero. At some time, this cell will 
$$   be found again as a downstream cell whose counter is zero and cannot be 
$$   decremented again. In that case, the 'unsol' variable is decremented
$$   (i.e., one of the cell-to-cell interfaces artificially considered solved
$$   has been done available). This process is optionally controlled by 
$$   the array 'order' 
$$      order     - cell numbers sorted by some criteria
$$                  (integer array of size nc)
$$      order     - ignore this option (null)
$$   When a deadlock situation occurs, the unsolved cell to be taken is
$$   the first unsolved cell in 'order'. As long 'unsol' is not zero, cells
$$   with lower position in 'order' have priority to be solved.
$$   The output of the routine
$$      res.order - cell indices (integer of size nc)
$$      res.unsol - number of unsolved inputs when solving the cell
$$                  (integer of size nc)
$$      res.flag  - some value in res.unsol is not zero (integer)
$$
$$   Example. If the ouput of the routine is
$$      res.order = 1:4:5:7:2:9:3:8:6
$$      res.unsol = 0:0:0:1:2:1:1:0:0  (res.flag=1)
$$   The cells have to be solved in the order
$$      1, 4, 5, 
$$      7, 2, 9, 3  (these cells are solved with unsolved inputs)
$$      7, 2, 9, 3  (iterate several times  ...)
$$      . . . . .
$$      7, 2, 9, 3  (... until convergence)
$$      8, 6 
$$
$$   Global variable TESTINDICES forces an expensive check of
$$   the range of array indices
$==============================================================================

R26_order(dep, order){

$-------------------------------------------------
$ verify arguments type and size
$-------------------------------------------------

    t_i         = ?1;
    if(?dep != t_i){
        error("bad argument type (1)");
    }
    if(?order){
        if(?order != t_i){
            error("bad argument type (2)");
        }
        if(#dep != 5 * #order){
            error("bad argument size");
        }
    }

$-------------------------------------------------
$ check ranges of indices (this time consuming task
$ is not necessary in a debugged code)
$------------------------------------------------

    if(TESTINDICES){
        aux = algorithm_components(5,dep);
        na  = join(aux[1:2]);
        nb  = join(aux[3...5]);
        nc  = #(aux#1);
        if(min(na) < 0 | max(na) > 3 | min(nb)<0 | max(nb)>nc |
           sum(aux#1) != sum(aux#2)){
           error("corrupted argument (1)");
        }
        if(?order){
           if(min(order) < 1 | max(order) > nc){
              error("corrupted argument (2)");
           }
        } 
    }

$-------------------------------------------------
$ Mode 1, (if 'order' is available)
$-------------------------------------------------

    if(?order){
        dep       = permute(dep, order);               $- permute cells
        res       = sortcells(copy(dep), 1:0);         $- obtain order
        res       = [[<order>, <unsol>, <flag>]]:res;  $- pack results
        ?res      = <o>;
        res.order = order[res.order];                  $- permute cells
        return(res);
    }

$-------------------------------------------------
$ Mode 2, (if 'order' is not available)
$-------------------------------------------------

    else{
        res       = sortcells(copy(dep), 0:0);         $- obtain order
        res       = [[<order>, <unsol>, <flag>]]:res;  $- pack results
        ?res      = <o>;
        return(res);
    }
}

$=============================================================================$
$ C-Routine callable from r94
$=============================================================================$

local sortcells(dep, control);

$-------------------------------------------------
$ this comment indicates the beginning of C-code
$-------------------------------------------------

/*C*/

/*------------------------------------------------
 standard C libraries and a flag to allow debug messages
------------------------------------------------*/

#define DEBUG 0
#include <stdio.h>
#include <stdlib.h>

/*---------------------------------------------------------------------------*/
/* buffer b contains n elements. The first n-1 elements are sorted:          */
/*    b[0] > b[1] > ... > b[n-2]                                             */
/* this routine reubicates last element b[n-1] to get                        */
/*    b[0] > b[1] > ... > b[n-2] > b[n-1]                                    */
/* to maintain the buffer sorted, the routine has to be called every time a  */
/* new element is added in the last position                                 */
/*---------------------------------------------------------------------------*/

static void sortbuffer(int *b, int n)
{
    int i,bnew;
    bnew = b[n-1];
    for(i = n - 1 ; i > 0 ; i--){
        if(bnew > b[i - 1]) b[i] = b[i - 1];
        else break;
    } 
    b[i] = bnew;
}

/*------------------------------------------------
 entry point
------------------------------------------------*/

static D*_sortcells2(D *_dep,D *_control){

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

    int nc, i, j, *buffer, nbuffer = 0;
    int (*dep)[5], *order, counter = 0, pointer = 0;
    int *profile, print, bsort, *flag;
    D *res;

/*------------------------------------------------
 initialization of local variables from arguments.
------------------------------------------------*/

    nc      = _dep->n/5;
    res     = DCreaLista();
              DInserta(res,DCreaInt(nc));
              DInserta(res,DCreaInt(nc));
              DInserta(res,DCreaInt(1));
    order   = res->p.l[0]->p.i;
    profile = res->p.l[1]->p.i;
    flag    = res->p.l[2]->p.i;
    flag[0] = 0;
    dep     = (int(*)[5]) _dep->p.i;
    buffer  = (int*) DMalloc(nc*sizeof(int));
    bsort   = _control->p.i[0];
    print   = _control->p.i[1];

#if DEBUG
    if(print){
        printf("enter sortcells()\n");
    }
#endif

/*------------------------------------------------
 Fill buffer with all the cells that are ready to be solved
------------------------------------------------*/

    for(i = 0 ; i < nc ; i++) if(dep[i][0] == 0) buffer[nbuffer++] = i;

/*------------------------------------------------
 main loop: in each cycle a cell is 'solved'
------------------------------------------------*/

    for(i=0;i<nc;i++){
        int cell;

#if DEBUG
        if(print){
             printf("\ncycle %d\n",i);
             printf("unsolved inputs for each cell: ");
             for(j = 0 ; j < nc ; j++)  
                 printf(" %d", dep[j][0]); 
             printf("\n");
             printf("buffer                       : ");
             for(j = 0 ; j < nbuffer ; j++) 
                 printf(" %d", buffer[j]);
             printf("\n");
        }
#endif


/*------------------------------------------------
 select one cell. A) Extract the cell from the buffer
------------------------------------------------*/

        if(nbuffer){
            cell = buffer[--nbuffer];

#if DEBUG
            if(print){
               printf("process cell %d (from buffer)\n", cell);        
            }
#endif
        }

/*------------------------------------------------
 select one cell.  B) If the buffer is empty, 
 locate the first non solvable cell 
------------------------------------------------*/

        else{
            flag[0] = 1;
            while(dep[pointer][0] == 0){
               pointer++;
            }
            cell          = pointer;
            counter      += dep[cell][0];  /* Increment counter */
            dep[cell][0]  = 0;             /* mark cell as solved */

#if DEBUG
            if(print){
                printf("process cell %d (from list) and ",cell);        
                printf("increment counter to %d\n",counter);        
            }
#endif
        }

/*------------------------------------------------
 store the selected cell number and counter
------------------------------------------------*/

        order[i]         = cell+1;
        profile[i]       = counter;


/*------------------------------------------------
loop over all output cells of current cell 
------------------------------------------------*/

        for(j = 0 ; j < dep[cell][1] ; j++){
            int out;
            out = dep[cell][2+j]-1;

/*------------------------------------------------
 A) cell is not yet solved, decrement the number of inputs
 If this number is cero, push the cell into buffer and,
 if necessary, sort the buffer
------------------------------------------------*/

            if(dep[out][0] != 0){
                dep[out][0] -= 1;
                if(dep[out][0] == 0) {
                    buffer[nbuffer++] = out;
                    if(bsort == 1 && counter > 0) sortbuffer(buffer, nbuffer);

#if DEBUG
                    if(print) printf("   output cell %d, to buffer\n", out);
#endif

                }
                else{

#if DEBUG
                    if(print){ printf("   output cell %d not ready\n", out);
#endif

                }            
            }

/*------------------------------------------------
B) If the cell is marked as solved, it is because it 
has been 'solved' with pending inputs. Decrement the 
counter of unsolved interfaces by one 
------------------------------------------------*/

            else{
                counter--;
#if DEBUG
                if(print){
                    printf("   output cell %d already solved,",out);
                    printf(" decrement counter to %d\n",counter);
                }
#endif
            }

        }
    }

/*------------------------------------------------
 free memory and return 
------------------------------------------------*/

#if DEBUG
    if(print){
        printf("exit  sortcells()\n");
    }
#endif

    DFree((char*)buffer); DLibera(_dep); DLibera(_control);
    return(res);
}

/*------------------------------------------------
 this comment indicates the end of C-code
------------------------------------------------*/

/*C*/

$==============================================================================
$ C-Routine callable from r94
$ change the order of array 'dep' according to 'order'
$==============================================================================

local permute(dep,order);

$-------------------------------------------------
$ this comment indicates the beginning of C-code
$-------------------------------------------------

/*C*/

/*------------------------------------------------
 entry point
------------------------------------------------*/

static D *_permute2(D *_dep, D *_order){

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

    D *res;
    int nc, i, j, (*depin)[5], (*depout)[5], *order, *value;

/*------------------------------------------------
 initialization of local variables from arguments
------------------------------------------------*/

    res    = _copy1(DLink(_dep));
    nc     = _order->n;
    value  = (int*) DMalloc(nc*sizeof(int));
    order  = _order->p.i;
    depin  = (int(*)[5]) _dep->p.i;
    depout = (int(*)[5]) res->p.i;
    for(i = 0 ; i < nc ; i++){
        value[order[i] - 1] = i + 1;
    }

/*------------------------------------------------
 permute 'depin' to 'depout'
------------------------------------------------*/

    for(i = 0 ; i < nc ; i++){
        int k;
        k            = order[i] - 1;
        depout[i][0] = depin[k][0];
        depout[i][1] = depin[k][1];
        for(j = 2 ; j <= 4 ; j++){
           int a;
           a     = depin[k][j];
           if(a > 0) a = value[a - 1];
           depout[i][j] = a;
        }
    }   

/*------------------------------------------------
 free memory and return
------------------------------------------------*/

    DFree((char*)value);DLibera(_dep);DLibera(_order);return(res);
}

/*------------------------------------------------
 this comment indicates the end of C-code
------------------------------------------------*/

/*C*/

$==============================================================================
$$=R26_sortdep()
$$   dep = R26_sortdep(tc,areai,nc)
$$
$$   Create an array with interdepencences between cells (for each cell,
$$   the cells that send/receive radiation from this cells)
$$      *tc    - triangle-cell connectivity (integer of size 2*nt)
$$      *areai - area of trinagles projected in the direction of propagation
$$      *nc    - number of cells (integer)
$$      dep    - for a given cell i:
$$               data[5*(i-1)+1]    - number of input cells
$$               data[5*(i-1)+2]    - number of output cells
$$               data[5*(i-1)+3]    - output cell #1 (if any)
$$               data[5*(i-1)+4]    - output cell #2 (if any)
$$               data[5*(i-1)+5]    - output cell #3 (if any)
$$               (integer of size 5*nc)
$$
$$   NOTES: Standard arguments marked with astherisc are described elsewere
$$          in detail
$==============================================================================

R26_sortdep(tc, area, nc){

$------------------------------------------------
$ check arguments type and size
$------------------------------------------------

    t_i = ?1;
    t_d = ?double(1);
    if(?tc != t_i | ?area != t_d | ?nc != t_i){
        error("bad argument type");
    }
    nt  = #area;
    if(#tc != nt*2 | #nc != 1){
        error("bad argument size");
    }
    if(1){
       if(max(tc) > nc){
           error("corrupted argument");
       }
    }

$------------------------------------------------
$ perform calculation
$------------------------------------------------

    if(1){
        dep = dep(tc, area, nc);
        return(dep);
    }
}

$==============================================================================
$  C-Routine callable from r94
$==============================================================================

local dep(tc, area, nc);

$-------------------------------------------------
$ this comment indicates the beginning of C-code
$-------------------------------------------------

/*C*/

/*------------------------------------------------
 entry point
------------------------------------------------*/

static D*_dep3(D*_tc,D*_area,D*_nc) {

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

    D*_dep;                             /* return variable */
    int i, j;                           /* loop indices */
    int nc, nt, (*dep)[5], (*tc)[2];    /* connectivities */
    double *area;                       /* pointers to variables */

/*------------------------------------------------
 initialization of local variables from arguments.
 in some cases, the pointer are adjusted so that
 index=1 points to the beginning of the array
------------------------------------------------*/

    nc   = _nc->p.i[0];
    _dep = DCreaInt(5 * nc);
    dep  = (int(*)[5]) (_dep->p.i - 5);
    nt   = _area->n;
    tc   = (int(*)[2]) _tc->p.i;
    area = _area->p.d;
    for(i = 1 ; i <= nc ; i++) for(j = 0 ; j < 5 ; j++) dep[i][j] = 0;

/*------------------------------------------------
 main loop, process interfaces
------------------------------------------------*/

    for(i = 0 ; i < nt ; i++){
        int c1, c2, next;
        double a;
        a = area[i];
        if(a != 0){
            if(a > 0) {c1 = tc[i][0] ; c2=tc[i][1] ;}
            else      {c1 = tc[i][1] ; c2=tc[i][0] ;}
            if(c1 > 0 && c2 > 0){  
                dep[c2][0] += 1;
                dep[c1][1] += 1;
                next        = dep[c1][1] + 1;
                if(next > 4){
                    printf("Structural error in routine dep().\n");
                    printf("Found a cell with more than 3 exit interfaces.\n");
                    exit(0);
                }
                dep[c1][next] = c2;
            }
        }
    }

/*------------------------------------------------
 clean memory and return
------------------------------------------------*/

    DLibera(_tc);DLibera(_area);DLibera(_nc);return(_dep);
}
