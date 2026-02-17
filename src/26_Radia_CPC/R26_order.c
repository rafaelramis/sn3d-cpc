/*PMQQG*/
#include "D.h"
#define C(a) DLink(c[a])
#define F(a) DLibera(a)
#define V(a) DLink(v[a])
#define G(a) DLink(*g[a])
D*_error1();
D*_algorithm_components2();
D*_join1();
D*_min1();
D*_max1();
D*_sum1();
static D*_permute2();
static D*_sortcells2();
D*_copy1();
D*_R26_order2();
D*_double1();
static D*_dep3();
D*_R26_sortdep3();


#define FREE_LOCALS {int i;for(i=0;i<6;i++)F(v[i]);F(a0);F(a1);}
D*_R26_order2(a0,a1)D*a0,*a1;{
static D *nulo;D*v[6];static D*c[11];static D**g[5];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DText("bad argument type (1)");
c[2]=DText("bad argument type (2)");
c[3]=DInt(5);
c[4]=DText("bad argument size");
c[5]=DInt(2);
c[6]=DReal( 3.);
c[7]=DInt(0);
c[8]=DInt(3);
c[9]=DText("corrupted argument (1)");
c[10]=DText("corrupted argument (2)");
static_count+=22;
g[0]=DGlobal("TESTINDICES");
g[1]=DGlobal("<order>");
g[2]=DGlobal("<unsol>");
g[3]=DGlobal("<flag>");
g[4]=DGlobal("<o>");
ivez=0;}
{int i;for(i=0;i<6;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,GetType(C(0))));
if(DRun&&DTest(Ne(GetType(DLink(a0)),V(0))))
{
F(_error1(C(1)));
}
if(DRun&&DTest(GetType(DLink(a1))))
{
if(DRun&&DTest(Ne(GetType(DLink(a1)),V(0))))
{
F(_error1(C(2)));
}
if(DRun&&DTest(Ne(GetSize(DLink(a0)),Mul(C(3),GetSize(DLink(a1))))))
{
F(_error1(C(4)));
}
}
if(DRun&&DTest(G(0)))
{
F(DAsigna(v+1,_algorithm_components2(C(3),DLink(a0))));
F(DAsigna(v+2,_join1(Extrae(V(1),Cat(C(0),C(5))))));
F(DAsigna(v+3,_join1(Extrae(V(1),To(C(6),C(3))))));
F(DAsigna(v+4,GetSize(SacaElemento(V(1),C(0)))));
if(DRun&&DTest(Or(Or(Or(Or(Gt(C(7),_min1(V(2))),Gt(_max1(V(2)),C(8))),Gt(C(7),_min1(V(3)))),Gt(_max1(V(3)),V(4))),Ne(_sum1(SacaElemento(V(1),C(0))),_sum1(SacaElemento(V(1),C(5)))))))
{
F(_error1(C(9)));
}
if(DRun&&DTest(GetType(DLink(a1))))
{
if(DRun&&DTest(Or(Gt(C(0),_min1(DLink(a1))),Gt(_max1(DLink(a1)),V(4)))))
{
F(_error1(C(10)));
}
}
}
if(DRun&&DTest(GetType(DLink(a1))))
{
F(DAsigna(&a0,_permute2(DLink(a0),DLink(a1))));
F(DAsigna(v+5,_sortcells2(_copy1(DLink(a0)),Cat(C(0),C(7)))));
F(DAsigna(v+5,Cat(DCreaLista1(DCreaLista3(G(1),G(2),G(3))),V(5))));
F(SetType(V(5),G(4)));
F(PoneItem(V(5),G(1),Extrae(DLink(a1),SacaItem(V(5),G(1)))));
if(DRun){D*r;
r=V(5);
FREE_LOCALS;return(r);}
}
else
{
F(DAsigna(v+5,_sortcells2(_copy1(DLink(a0)),Cat(C(7),C(7)))));
F(DAsigna(v+5,Cat(DCreaLista1(DCreaLista3(G(1),G(2),G(3))),V(5))));
F(SetType(V(5),G(4)));
if(DRun){D*r;
r=V(5);
FREE_LOCALS;return(r);}
}
if(!DRun)DError("R26_order");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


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


#define FREE_LOCALS {int i;for(i=0;i<4;i++)F(v[i]);F(a0);F(a1);F(a2);}
D*_R26_sortdep3(a0,a1,a2)D*a0,*a1,*a2;{
static D *nulo;D*v[4];static D*c[5];
static int ivez=1;if(ivez){
nulo=DCreaNulo();
c[0]=DInt(1);
c[1]=DText("bad argument type");
c[2]=DInt(2);
c[3]=DText("bad argument size");
c[4]=DText("corrupted argument");
static_count+=10;
ivez=0;}
{int i;for(i=0;i<4;i++)v[i]=nulo;}
if(!DRun){FREE_LOCALS;return(nulo);}
F(DAsigna(v+0,GetType(C(0))));
F(DAsigna(v+1,GetType(_double1(C(0)))));
if(DRun&&DTest(Or(Or(Ne(GetType(DLink(a0)),V(0)),Ne(GetType(DLink(a1)),V(1))),Ne(GetType(DLink(a2)),V(0)))))
{
F(_error1(C(1)));
}
F(DAsigna(v+2,GetSize(DLink(a1))));
if(DRun&&DTest(Or(Ne(GetSize(DLink(a0)),Mul(V(2),C(2))),Ne(GetSize(DLink(a2)),C(0)))))
{
F(_error1(C(3)));
}
if(DRun&&DTest(C(0)))
{
if(DRun&&DTest(Gt(_max1(DLink(a0)),DLink(a2))))
{
F(_error1(C(4)));
}
}
if(DRun&&DTest(C(0)))
{
F(DAsigna(v+3,_dep3(DLink(a0),DLink(a1),DLink(a2))));
if(DRun){D*r;
r=V(3);
FREE_LOCALS;return(r);}
}
if(!DRun)DError("R26_sortdep");
FREE_LOCALS;return(nulo);}
#undef FREE_LOCALS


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


