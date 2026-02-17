$==============================================================================
$$=R26_deposition()
$$    res = R26_deposition(areac, cn, control, ct, int, f, q, volambda)
$$
$$    Compute deposition of radiation on nodes
$$    
$$    Input: 
$$
$$       *areac    - "cell-projected-areas"
$$       *cn       - "cell-to-node"
$$       *ct       - "cell-to-face"
$$        control  - control flags (integer of size 2)
$$                   control[1] - print everything
$$                   control[2] - return several quantities in res (see below)
$$       *int      - intensity of radiation (one group)
$$       *f        - source function at nodes (one group)
$$       *volambda - volume of cells divided by radiation mean-free-path
$$        
$$    Input/output:
$$
$$       *q        - deposition power at nodes, upgraded by the routine
$$                   (double of size np)
$$
$$    Output (if control[2]=0):
$$
$$        res      - a null value 
$$
$$    Output (if control[2]=1):
$$
$$        res      - structure with values at cells (double arrays of size nc)
$$           res.Q      - deposition for forward radiation
$$           res.a      - optical depth 
$$           res.Theta1 - coefficient 
$$           res.Theta2 - coefficient 
$$           res.c1     - coefficient 
$$           res.c2     - coefficient 
$$    
$$    NOTE: standard arguments marked with asterisk are described elsewere
$$          in detail
$==============================================================================

R26_deposition(areac, cn, control, ct, int, f, q, volambda){

$-------------------------------------------------
$ verify arguments type and size
$-------------------------------------------------

    nc = verify(areac    , "areac"   , <double>, *) / 4;
         verify(cn       , "cn"      , <int>   , 4 * nc);
         verify(control  , "control" , <int>   , 2);
         verify(ct       , "ct"      , <int>   , 4 * nc);
         verify(int      , "int"     , <double>, *);
    np = verify(f        , "f"       , <double>, *);
         verify(q        , "q"       , <double>, np);
         verify(volambda , "volambda", <double>, nc);

$-------------------------------------------------
$ perform calculation
$-------------------------------------------------

    if(1){
        res = deposition(areac, cn, control, ct, int, f, q, volambda);
    }

$-------------------------------------------------
$  pack some intermediate variables (for debug) and return
$-------------------------------------------------

    if(control[2]==1){
        res      = [[<Q>,<a>,<Theta1>,<Theta2>,<c1>,<c2>]]:res;
        ?res     = <o>;
    }
    return(res);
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

$=============================================================================
$  C-Routine callable from r94
$=============================================================================

local deposition(cn,control,ct,areac,int,f,q,volambda);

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

static D *_deposition8(D *_areac, D *_cn, D *_control, D *_ct, D *_int, D *_f,
D *_q, D *_volambda) {

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

    D *res;                                   /* return variable */
    int print, debug;                         /* integer flags */
    int i, j, k;                              /* loop indices */
    double dummy;                             /* auxiliar */
    int cell;                                 /* cell index */
    int nc, (*ct)[4], (*cn)[4];               /* connectivities */
    double (*area)[4], *volambda, *I, *F, *Q; /* pointers to variables */

/*------------------------------------------------
 initialization of local variables from arguments.
 in some cases, the pointer are adjusted so that
 index=1 points to the beginning of the array
------------------------------------------------*/

    print     = _control->p.i[0];
    debug     = _control->p.i[1];
    nc        = _cn->n/4;
    cn        = (int(*)[4])    (_cn->p.i - 4);
    ct        = (int(*)[4])    (_ct->p.i - 4);
    area      = (double(*)[4]) (_areac->p.d - 4);
    volambda  =                (_volambda->p.d - 1);
    I         =                (_int->p.d - 1);
    F         =                (_f->p.d - 1);
    Q         =                (_q->p.d - 1);
    res       = DCreaNulo();

#if DEBUG
    if(print) printf("enter deposition()\n");
#endif

/*------------------------------------------------
 structure returned on request
------------------------------------------------*/

#if DEBUG
    if(debug){
        DLibera(res);
        res = DCreaLista();
              DInserta(res,DCreaDouble(nc));
              DInserta(res,DCreaDouble(nc));
              DInserta(res,DCreaDouble(nc));
              DInserta(res,DCreaDouble(nc));
              DInserta(res,DCreaDouble(nc));
              DInserta(res,DCreaDouble(nc));
    }
#endif


/*------------------------------------------------
 main loop, process cells
------------------------------------------------*/

    for(cell = 1 ; cell <= nc ; cell++){

/*------------------------------------------------
 local variables for the current cell
------------------------------------------------*/

        int type;              /* 1, 2, or 3, the number of input faces */
        double A1, A2, A3, A4; /* areas of faces (absolute values) */
        double A;              /* total area */
        int i1,i2,i3,i4;       /* indices of the nodes (1 to np) */ 
        int i12,i13,i14,       /* indices of the intensities (1 to 3 * nt) */ 
            i21,i23,i24,
            i31,i32,i34,
            i41,i42,i43;
        double a;              /* pptical dept */
        double Theta1, Theta2, /* coefficients */
               c1, c2; 
        double F1, F2, F3, F4; /* Source function at nodes */
        double Q1, Q2, Q3, Q4; /* Deposition at nodes */

#if DEBUG
        if(print) printf("   process cell=%d\n",cell);
#endif

/*------------------------------------------------
projected areas of cell faces are stored in array carea[4]
global indices of interfaces are stored in array cface[4]
global indices of nodes are stored in array cnode[4]
the 'type' of the cell is the number of input faces (negative area)
the above arrays are sorted with input faces in the first 'type' positions
evaluate i1, i2, i3, i4, a1, a2, a3, a4, and A
------------------------------------------------*/

        {
            int last=3, cnode[4], cface[4];
            double carea[4];
            A     = 0;
            type  = 0;
            for(j = 0 ; j < 4 ; j++){     /* loop on cell faces */

#if DEBUG
                if(print){
                    printf("      face=%d node=%d area=%g\n",
                    ct[cell][j], cn[cell][j], area[cell][j]);
                }
#endif

                if((dummy = area[cell][j]) < 0){     /* input face */
                    cnode[type] = cn[cell][j];
                    cface[type] = ct[cell][j];
                    carea[type] = -dummy;
                    type++;
                }
                else{                                /* output face */
                    cnode[last] = cn[cell][j];
                    cface[last] = ct[cell][j];
                    carea[last] = dummy;
                    A              += dummy;
                    last--;
                }
            }
            i1 = cnode[0];     /* put nodes in scalar variables */
            i2 = cnode[1];
            i3 = cnode[2];
            i4 = cnode[3];
            A1 = carea[0];     /* put relative areas in scalar variables */
            A2 = carea[1];
            A3 = carea[2];
            A4 = carea[3];

#if DEBUG
            if(print){
                printf("      cell type  = %d\n", type);
                printf("      nodes = %d %d %d %d\n", i1, i2, i3, i4);
                printf("      faces = %d %d %d %d\n",
                              cface[0], cface[1], cface[2], cface[3]);
                printf("      areas = %g %g %g %g\n", A1, A2, A3, A4);
            }
#endif

            if(type == 0 || type >= 4){
                DError("_deposition8: bad cell type");
                printf("[cell = %d  type = %d]\n",cell,type);
                DLibera(_areac); DLibera(_cn); DLibera(_control); DLibera(_ct);
                DLibera(_int);   DLibera(_f);  DLibera(_q); DLibera(_volambda);
                return(res);
            }

/*------------------------------------------------
 determine indices i12, i13, i14, i21, ...
 for each face, set a, b, and c to the indices of its nodes.
 assign 0/1/2 to the lowest/medium/highest values of the set {a,b,c}
------------------------------------------------*/

            for(j = 0 ; j < type ; j++){
            int a, c, b;
                switch(j){
                    case 0: a = i2 ; b = i3 ; c = i4 ; break;
                    case 1: a = i1 ; b = i3 ; c = i4 ; break;
                    case 2: a = i1 ; b = i2 ; c = i4 ; break;
                    case 3: a = i1 ; b = i2 ; c = i3 ; break;
                }
                if(a < b){ if(a < c){ if(b < c){a = 0 ; b = 1 ; c = 2;}
                                      else     {a = 0 ; c = 1 ; b = 2;}}
                           else                {c = 0 ; a = 1 ; b = 2;}}
                else{      if(a > c){ if(b < c){b = 0 ; c = 1 ; a = 2;}
                                      else     {c = 0 ; b = 1 ; a = 2;}}
                           else                {b = 0 ; a = 1 ; c = 2;}}
                dummy  = cface[j]*3-2;
                a     += dummy;
                b     += dummy;
                c     += dummy;
                switch(j){
                   case 0:  i12 = a ; i13 = b ; i14 = c; break;
                   case 1:  i21 = a ; i23 = b ; i24 = c; break;
                   case 2:  i31 = a ; i32 = b ; i34 = c; break;
                   case 3:  i41 = a ; i42 = b ; i43 = c; break;
                }
            }

#if DEBUG
            if(print){
                          printf("     i12=%d i13=%d i14=%d\n", i12, i13, i14);
                if(type>1)printf("     i21=%d i23=%d i24=%d\n", i21, i23, i24);
                if(type>2)printf("     i31=%d i32=%d i34=%d\n", i31, i32, i34);
            }
#endif 

        }

/*------------------------------------------------
 compute coefficients c1 and c2 with an accuracy 
 better than 1e-10
------------------------------------------------*/
        {
            double alpha_a, alpha_1, in0, in1, in2, expo;
            int flag = 0;
            a = 3 * volambda[cell] / A;

#if DEBUG
            if(print){
                printf("      a        = %20.16f\n", a);
            }
#endif

            if(a<=0.01){ 
                dummy   = (360 + a * (120 + a * (30 + a * (6 + a)))) / 720;
                alpha_a = dummy / (1 + a * dummy);
                c1      = (1 - a * alpha_a) / 2 / A;
                c2      = alpha_a / A - c1;

#if DEBUG 
                if(print){
                    printf("      use power series to compute c1 and c2\n");
                    printf("      alpha    = %20.16f\n", alpha_a * a);
                    printf("      c1       = %20.16f\n", c1);
                    printf("      c2       = %20.16f\n", c2);
                }
#endif

            }
            else{
                expo    = exp(-a);
                flag    = 1;
                alpha_1 = a * expo / (1 - expo);
                c1      = alpha_1 / 2 / A;
                c2      = (1 - alpha_1) / A / a - c1;

#if DEBUG
                if(print){
                    printf("      use exponentials to compute c1 and c2\n");
                    printf("      alpha    = %20.16f\n", 1 - alpha_1);
                    printf("      c1       = %20.16f\n", c1);
                    printf("      c2       = %20.16f\n", c2);
                }
#endif

            } 

/*------------------------------------------------
 compute coefficients Theta1 and Theta2 with an 
 accuracy better than 1e-10
------------------------------------------------*/

            if(a <= 0.1){ 
                in2    = -a / 60480 * (15120 - a * (3024 - a * (504 - a 
                         * (72 - a * (9 - a)))));
                in1    = -a / 3 * (1 + in2);
                Theta2 = -in2 / 3;
                Theta1 = -in1 - 2 * Theta2;

#if DEBUG 
                if(print){
                    printf("      use power series for Theta1 and Theta2\n");
                    printf("      Theta1   = %20.16f\n", Theta1);
                    printf("      Theta2   = %20.16f\n", Theta2);
                }
#endif

            }
            else{
                if(!flag) expo = exp(-a);
                in0    = (1 - expo) / a;
                in1    = (1 - in0) / a;
                in2    = (1 - 2 * in1) / a;
                Theta1 = 1.0 / 3.0 - 2 * (in1 - in2);
                Theta2 = 1.0 / 3.0 - in2;

#if DEBUG 
                if(print){
                    printf("      use exponentials for Theta1 and Theta2\n");
                    printf("      Theta1   = %20.16f\n",Theta1);
                    printf("      Theta2   = %20.16f\n",Theta2);
                }
#endif

            }
        }

/*------------------------------------------------
 process cells of type 1 (one input face)
------------------------------------------------*/

        if(type == 1){
            double I2, I3, I4, WTheta1, DTheta, ATheta2, Ih2, Ih3, Ih4;
            I2      = I[i12];
            I3      = I[i13];
            I4      = I[i14];
            F1      = F[i1];
            F2      = F[i2];
            F3      = F[i3];
            F4      = F[i4];
            Ih2     = I2 - F2;
            Ih3     = I3 - F3;
            Ih4     = I4 - F4;
            WTheta1 = Theta1 * (c2 / 2 * (A1 * F1 - A2 * F2 - A3 * F3 - A4 * F4)
                      - c1 * (A2 * I2 + A3 * I3 + A4 * I4));
            DTheta  = Theta1 - Theta2;
            ATheta2 = A1 * Theta2;
            Q1      = -A1 * WTheta1;
            Q2      = A2 * (WTheta1 + DTheta * Ih2) + ATheta2 * Ih2;
            Q3      = A3 * (WTheta1 + DTheta * Ih3) + ATheta2 * Ih3;
            Q4      = A4 * (WTheta1 + DTheta * Ih4) + ATheta2 * Ih4;

#if DEBUG
            if(print){
                printf("      F1=%g F2=%g F3=%g F4=%g\n", F1, F2, F3, F4);
                printf("      I2=%g I3=%g I4=%g\n", I2, I3, I4);
                printf("      WTheta1=%g DTheta=%g ATheta2=%g\n",
                              WTheta1, DTheta, ATheta2);
                printf("      Ih2=%g Ih3=%g Ih4=%g\n", Ih2, Ih3, Ih4);
                printf("      Q1=%g Q2=%g Q3=%g Q4=%g\n", Q1, Q2, Q3, Q4);
            }
#endif

            Q[i1]  += Q1;
            Q[i2]  += Q2;
            Q[i3]  += Q3;
            Q[i4]  += Q4;
        }

/*------------------------------------------------
 process cells of type 2 ( two input faces)
------------------------------------------------*/

        else if(type == 2){
            double I12, I13, I14, I21, I23, I24, I3, I4,
                   Ih1, Ih2, Ih3, Ih4, WTheta1;
            I12     = I[i12];
            I13     = I[i13];
            I14     = I[i14];
            I21     = I[i21];
            I23     = I[i23];
            I24     = I[i24];
            F1      = F[i1];
            F2      = F[i2];
            F3      = F[i3];
            F4      = F[i4];
            I3      = (A1 * I13 + A2 * I23) / A;
            I4      = (A1 * I14 + A2 * I24) / A;
            Ih1     = I21 - F1;
            Ih2     = I12 - F2;
            Ih3     = I3 - F3;
            Ih4     = I4 - F4;
            WTheta1 = Theta1 * (c2 / 2 * (A1 * F1 + A2 * F2 - A3 * F3 - A4 * F4)
                      -c1 * (A3 * I3 + A4 * I4));
            Q1      = -WTheta1 * A1 + Theta2 * A2 * Ih1; 
            Q2      = -WTheta1 * A2 + Theta2 * A1 * Ih2; 
            Q3      = WTheta1 * A3 + (Theta1 * A3 + Theta2 * A4) * Ih3;
            Q4      = WTheta1 * A4 + (Theta1 * A4 + Theta2 * A3) * Ih4;

#if DEBUG
            if(print){
                printf("      F1=%g F2=%g F3=%g F4=%g\n", F1, F2, F3, F4);
                printf("      I12=%g I13=%g I14=%g\n", I12, I13, I14);
                printf("      I21=%g I23=%g I24=%g\n", I21, I23, I24);
                printf("      I3=%g I4=%g\n",I3,I4);
                printf("      Ih1=%g Ih2=%g Ih3=%g Ih4=%g\n", 
                              Ih1, Ih2, Ih3, Ih4);
                printf("      WTheta1=%g\n", WTheta1);
                printf("      Q1=%g Q2=%g Q3=%g Q4=%g\n", Q1, Q2, Q3, Q4);
            }
#endif

            Q[i1]  += Q1;
            Q[i2]  += Q2;
            Q[i3]  += Q3;
            Q[i4]  += Q4;
        }

/*------------------------------------------------
 process cells of type 3 (three input faces)
------------------------------------------------*/

        else if(type == 3){
            double I12, I13, I14, I21, I23, I24, I31, I32, I34, 
                   AI4, AF4, WTheta1;
            I12     = I[i12];
            I13     = I[i13];
            I14     = I[i14];
            I21     = I[i21];
            I23     = I[i23];
            I24     = I[i24];
            I31     = I[i31];
            I32     = I[i32];
            I34     = I[i34];
            F1      = F[i1];
            F2      = F[i2];
            F3      = F[i3];
            F4      = F[i4];
            AI4     = A1 * I14 + A2 * I24 + A3 * I34;
            AF4     = A4 * F4;
            WTheta1 = Theta1 * (c2 / 2 * (A1 * F1 + A2 * F2 + A3 * F3 
                      - AF4) - c1 * AI4);
            Q1      = -WTheta1 * A1 + Theta2 * (A2 * (I21 - F1)
                      + A3 * (I31 - F1));
            Q2      = -WTheta1 * A2 + Theta2 * (A3 * (I32 - F2)
                      + A1 * (I12 - F2));
            Q3      = -WTheta1 * A3 + Theta2 * (A1 * (I13 - F3)
                      + A2 * (I23 - F3));
            Q4      = WTheta1 * A4 + Theta1 * (AI4 - AF4);

#if DEBUG
            if(print){
                printf("      F1=%g F2=%g F3=%g F4=%g\n", F1, F2, F3, F4);
                printf("      I12=%g I13=%g I14=%g\n", I12, I13, I14);
                printf("      I21=%g I23=%g I24=%g\n", I21, I23, I24);
                printf("      I31=%g I32=%g I34=%g\n", I31, I32, I34);
                printf("      AI4=%g AF4=%g\n", AI4, AF4);
                printf("      WTheta1=%g\n", WTheta1);
                printf("      Q1=%g Q2=%g Q3=%g Q4=%g\n", Q1, Q2, Q3, Q4);
            }
#endif

            Q[i1]  += Q1;
            Q[i2]  += Q2;
            Q[i3]  += Q3;
            Q[i4]  += Q4;
        }

/*------------------------------------------------
 structure returned on request
------------------------------------------------*/

#if DEBUG
        if(debug){
            double BA;
            switch(type){
               case 1:  BA = (A1 * F1 - A2 * F2 - A3 * F3 - A4 * F4) / a; break;
               case 2:  BA = (A1 * F1 + A2 * F2 - A3 * F3 - A4 * F4) / a; break;
               case 3:  BA = (A1 * F1 + A2 * F2 + A3 * F3 - A4 * F4) / a; break;
            }
            res->p.l[0]->p.d[cell-1]  = Q1 + Q2 + Q3 + Q4
                                        + (Theta1 + 2 * Theta2 - a / 3) * BA;
            res->p.l[1]->p.d[cell-1]  = a;
            res->p.l[2]->p.d[cell-1]  = Theta1;
            res->p.l[3]->p.d[cell-1]  = Theta2;
            res->p.l[4]->p.d[cell-1]  = c1;
            res->p.l[5]->p.d[cell-1]  = c2;
        }
#endif

    }

/*------------------------------------------------
 clean memory and return 
------------------------------------------------*/

   DLibera(_areac); DLibera(_cn); DLibera(_control); DLibera(_ct);
   DLibera(_int);   DLibera(_f);  DLibera(_q);       DLibera(_volambda);

#if DEBUG 
   if(print)printf("exit deposition()\n");
#endif 

   return(res);
}
/*C*/
