$==============================================================================
$$=R26_area()
$$   area=R26_area(tn,r)
$$
$$   Compute vector area of interfaces
$$
$$   Input:
$$
$$      *tn       - triangle-node connectivity 
$$      *r        - node coordinates 
$$
$$   Output:
$$
$$      *area     - area vector of interfaces 
$$
$$   NOTE: standard arguments marked with astherisc are described elsewere
$$         in detail
$==============================================================================

R26_area(tn,r){

$-------------------------------------------------
$ verify arguments type and size
$-------------------------------------------------

    verify(tn , "tn"   , <int>   , *);
    verify(r  , "r"    , <double>, *);

$-------------------------------------------------
$ perform calculation
$-------------------------------------------------

    if(1){
        area     = area(tn, r);
    }
    return(area);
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

local area(tn,r);

$-------------------------------------------------
$ this comment indicates the beginning of C-code
$-------------------------------------------------

/*C*/

/*------------------------------------------------
 entry point
------------------------------------------------*/

static D *_area2(D*_tn, D*_r){

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

    int i, nt, (*tn)[3];
    double (*r)[3], (*area)[3];
    D *_area;

/*------------------------------------------------
 initialization of local variables from arguments.
 in some cases, the pointer are adjusted so that
 index=1 points to the beginning of the array
------------------------------------------------*/

    nt    = (_tn->n) / 3;
    tn    = (int(*)[3])    (_tn->p.i   - 3);
    r     = (double(*)[3]) (_r->p.d    - 3);
    _area = DCreaDouble(3 * nt);
    area  = (double(*)[3]) (_area->p.d - 3);

/*------------------------------------------------
 main loop, process interfaces 
------------------------------------------------*/

    for(i = 1 ; i <= nt ; i++){
        int i1, i2, i3;
        double x1, x2, x3, y1, y2, y3, z1, z2, z3;
        i1         = tn[i][0];
        i2         = tn[i][1];
        i3         = tn[i][2];
        x1         = r[i1][0];
        y1         = r[i1][1];
        z1         = r[i1][2];
        x2         = r[i2][0] - x1;
        y2         = r[i2][1] - y1;
        z2         = r[i2][2] - z1;
        x3         = r[i3][0] - x1;
        y3         = r[i3][1] - y1;
        z3         = r[i3][2] - z1;
        area[i][0] = (y2 * z3 - y3 * z2) / 2;
        area[i][1] = (z2 * x3 - z3 * x2) / 2;
        area[i][2] = (x2 * y3 - x3 * y2) / 2;
    }

/*------------------------------------------------
 clean memory and return
------------------------------------------------*/

    DLibera(_tn); DLibera(_r); return(_area);
}

/*------------------------------------------------
 this comment indicates the end of C-code
------------------------------------------------*/

/*C*/

$==============================================================================
$$=R26_areac()
$$    areac = R26_areac(areai, ct, tc)
$$
$$    Create 'cell-projected-areas', for each cell, four values corresponding
$$    to the projected areas of faces in front of each node. The values are
$$    negative for 'entry' faces and positive por 'exit' faces
$$
$$    Input:
$$       
$$      *areai - projected areas of interfaces in the direction of radiation
$$      *ct    - cell-triangle-node connectivity 
$$      *tc    - triangle-cell connectivity
$$
$$   Output:
$$
$$      *areac - cell-projected-areas
$$
$$   NOTE: standard arguments marked with astherisc are described elsewere
$$         in detail
$==============================================================================

R26_areac(areai,ct,tc);

$-------------------------------------------------
$ this comment indicates the beginning of C-code
$-------------------------------------------------

/*C*/

/*------------------------------------------------
 entry point
------------------------------------------------*/

D *_R26_areac3(D *areai, D *ct, D *tc) {

/*------------------------------------------------
 beginning of ChatGPT generated code
 (check type and size of argument)
------------------------------------------------*/

    // Create a new D object using DCreaNulo
    D *resultado = DCreaNulo();

    // Check if DRun is zero
    if (DRun == 0) {
        // Free memory associated with the arguments
        DLibera(areai);
        DLibera(ct);
        DLibera(tc);

        // Return the newly created result
        return resultado;
    }

    // Verify that the type of "areai" is D_TIPO_DOUBLE
    if (areai->t != D_TIPO_DOUBLE) {
        // Call DError with an explanatory message
        DError("The type of 'areai' is not D_TIPO_DOUBLE.");

        // Free memory associated with the arguments
        DLibera(areai);
        DLibera(ct);
        DLibera(tc);

        // Return the newly created result
        return resultado;
    }

    // Verify that the types of "ct" and "tc" are D_TIPO_INT
    if (ct->t != D_TIPO_INT) {
        // Call DError with an explanatory message
        DError("The type of 'ct' is not D_TIPO_INT.");

        // Free memory associated with the arguments
        DLibera(areai);
        DLibera(ct);
        DLibera(tc);

        // Return the newly created result
        return resultado;
    }

    if (tc->t != D_TIPO_INT) {
        // Call DError with an explanatory message
        DError("The type of 'tc' is not D_TIPO_INT.");

        // Free memory associated with the arguments
        DLibera(areai);
        DLibera(ct);
        DLibera(tc);

        // Return the newly created result
        return resultado;
    }

    // Check if 'tc->n' is twice the value of 'areai->n'
    if (tc->n != 2 * areai->n) {
        // Call DError with an explanatory message
        DError("The member 'n' of 'tc' is not double that of 'areai'.");

        // Free memory associated with the arguments
        DLibera(areai);
        DLibera(ct);
        DLibera(tc);

        // Return the newly created result
        return resultado;
    }

    // Redefine the result by calling DCreaDouble with 'n' of 'ct'
    resultado = DCreaDouble(ct->n);

/*------------------------------------------------
 end of ChatGPT generated code
------------------------------------------------*/

    {

/*------------------------------------------------
 definition of local variables
------------------------------------------------*/

        int n, i;
        double *areac, *areai_;

/*------------------------------------------------
 initialization of local variables from arguments
------------------------------------------------*/

        areac   = resultado->p.d;
        areai_  = areai->p.d;
        n       = ct->n;

/*------------------------------------------------
 main loop, process cells
------------------------------------------------*/

        for(i = 0 ; i < n ; i++){
           int cell,trgl;
           cell         = i / 4 + 1;
           trgl         = ct->p.i[i];
           if(tc->p.i[2 * trgl - 1] == cell) areac[i] = -areai_[trgl - 1];
           else                              areac[i] =  areai_[trgl - 1];
        }
    }
 
/*------------------------------------------------
 clean memory and return
------------------------------------------------*/

    DLibera(areai); DLibera(ct); DLibera(tc);
    return resultado;
}
/*C*/
