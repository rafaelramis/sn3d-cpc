$==============================================================================
$$=R26_example()
$$    entry R26_example()
$$
$$    This simple configuration allows to illustrate the use of this package
$==============================================================================

entry R26_example()
{

$-------------------------------------------------
$ generate the 'state' (all independent variables)
$-------------------------------------------------

   state = state();
   
$-------------------------------------------------
$ integration loop
$-------------------------------------------------

   ssi    = 1;                             $ 1 - use SSI method, 
                                           $ 0 - use explicit method
   tmax   = 4;                             $ simulated time
   dt     = 0.1;                           $ time step
   nsteps = ceil(tmax / dt);               $ number of steps
   output(state, -1);                      $ output initial values
   for(i = 1 ; i <= nsteps ; i = i + 1){
       state = step(state, dt, ssi);       $ integrate
       output(state, -2);                  $ output current values
   }
}

$==============================================================================
$ output on teminal and disk
$==============================================================================

local output(state, mode)
{
    text  = encode("%7.4f ", 
                   state.time:                  $ time
                   state.t:                     $ temperatures
                   sum(state.t*state.c):        $ total energy
                   sum(state.ge)):              $ ghost energy 
                   "\n";
    print(text);                                $ print on terminal
    filewrite("R26_example.out", mode, text);   $ mode=-1 rewind + write
                                                $ mode=-2 append
}

$==============================================================================
$ generate the 'state' (all indepent variable)
$==============================================================================

local state(){

$-------------------------------------------------
$ grid with very few elements
$-------------------------------------------------

    r   = (0:0:0):    $ coordinates of point #1
          (0:1:0):    $ coordinates of point #2
          (1:0:0):    $ . . . 
          (1:1:0):
          (0:0:1):
          (1:1:1);

    cn  = (1:2:3:5):  $ tetrahedron #1 with vertices on points 1, 2, 3, and 5
          (2:4:3:6):  $ tetrahedron #2 . . . 
          (2:3:5:6);

    res = R26_topo(r, cn); $ compute additional connectivities

$-------------------------------------------------
$ initial 'temperate' at nodes (dimensionless)
$-------------------------------------------------

    t   = 1:1:1:0:1:0;

$-------------------------------------------------
$ 'thermal capacity' at nodes 
$ computed adding the volumes of adjacent cells
$-------------------------------------------------

    c   = algorithm_accumulate(cn, res.v);

$-------------------------------------------------
$ radiation mean free path at cells and 
$ volambda = cell volume / mean free path
$-------------------------------------------------

    lambda   = 0.1:1:10; 
    volambda = res.v / lambda;

$-------------------------------------------------
$ 'ghost' energy (set to zero)
$-------------------------------------------------

    ge = t * 0;

$-------------------------------------------------
$ external power deposition 
$-------------------------------------------------

    depo = t * 0;
    depo[1] = 4;

$-------------------------------------------------
$ initial time
$-------------------------------------------------

    time = 0;

$-------------------------------------------------
$ pack quantities in a structure and return
$ double precission is required by some routines
$-------------------------------------------------

    state = algorithm_struct();     $ define 'state' as a r94-structure
    algorithm_struct(state, <time>,       double(time));  $ insert members
    algorithm_struct(state, <r>,          double(r));
    algorithm_struct(state, <cn>,         res.cn);
    algorithm_struct(state, <ct>,         res.ct);
    algorithm_struct(state, <tn>,         res.tn);
    algorithm_struct(state, <tc>,         res.tc);
    algorithm_struct(state, <t>,          double(t));
    algorithm_struct(state, <c>,          double(c));
    algorithm_struct(state, <ge>,         double(ge));
    algorithm_struct(state, <volambda>,   double(volambda));
    algorithm_struct(state, <depo>,       double(depo));
    return(state);
}

$==============================================================================
$ perform a time step
$==============================================================================

local step(state, dt, ssi){

$-------------------------------------------------
$ compute q    (deposition at nodes)
$         dqdf (derivative of q respecto to source function)
$-------------------------------------------------

    aux  = radia(state);
    q    = aux.q;
    dqdf = aux.dqdf;

$-------------------------------------------------
$   add external power deposition 
$-------------------------------------------------

    q    = q + state.depo;

$-------------------------------------------------
$ the SSI equations are, for each node
$
$   en - e = c (tn - t) = (q + alpha dqdf (tn^4 - t^4)) dt + beta g
$   en + gn - e - g = q dt
$
$ g is the 'ghost' energy, f = t^4, and dqdf <= 0
$
$ to solve the first equation for tn 
$ 
$   c tn - alpha dqdf dt tn^4 = c t + (q - alpha dqdf t^4) dt + beta g
$
$   aa tn + bb tn^4 = cc
$
$-------------------------------------------------

    if(ssi == 1){           $ use SSI method
        t     = state.t;    $ temperature
        c     = state.c;    $ heat capacity
        g     = state.ge;   $ ghost energy
        alpha = 1;          $ standard value
        beta  = 0.5;        $ standard value
        err   = 1e-6;       $ rounding error
        f     = t^4;        $ source function
        f[pos(t < 0)] = 0;  $ source function zero for negative temperature
        aa    = c;
        bb    = - alpha * dqdf * dt;
        cc    = c * t + (q - alpha * dqdf * f) * dt + beta * g;
        tn    = R26_SSI(aa, bb, cc, n = 4, err);

$-------------------------------------------------
$   obtain new 'ghost' energy
$   gn - g = q dt - (en - e) = q dt - c (tn - t)
$-------------------------------------------------

        gn = g + q * dt - c * (tn - t);
    }

$-------------------------------------------------
$ explicit method
$-------------------------------------------------

    if(ssi == 0){           $ use explicit method
        t     = state.t;    $ temperature
        c     = state.c;    $ heat capacity
        tn    = t + q * dt / c;
        gn    = 0;
    }

$-------------------------------------------------
$ upgrade state
$-------------------------------------------------

    state.t  = tn;
    state.ge = gn;

$-------------------------------------------------
$ advance time and return
$-------------------------------------------------

    state.time = state.time + dt;
    return(state);
}

$==============================================================================
$ process radiation transport
$==============================================================================

local radia(state)
{

$-------------------------------------------------
$ loop on discrete ordinates
$-------------------------------------------------

    pi   = 4 * atan(double(1));    
    ndir = 10;                  $ number of 'forward' directions
    q    = 0;                   $ accumulate q for all directions
    dqdf = 0;                   $ accumulate dqdf for all directions
    dA   = 4 * pi / (2 * ndir); $ solid angle in each direction
    for(i = 1 ; i <= ndir ; i = i + 1){

$-------------------------------------------------
$ choose a random direction with ux > 0
$-------------------------------------------------

        while(1){
            ux = random(1);
            uy = 2 * random(1) - 1;
            uz = 2 * random(1) - 1;
            ur = sqrt(ux^2 + uy^2 + uz^2);
            if(ur < 1){
                u = double((ux:uy:uz) / ur);
                break;
            }
        }

$-------------------------------------------------
$ process 'forward' and 'reverse' directions
$ (per unit of solid angle)
$-------------------------------------------------

        res = direction_pair(state, u);

$-------------------------------------------------
$ accumulate 'q' and 'dqdf'
$-------------------------------------------------

        q    = q    + res.q    * dA;
        dqdf = dqdf + res.dqdf * dA;
    }

$-------------------------------------------------
$ pack data and return
$-------------------------------------------------

    res = algorithm_struct();
    algorithm_struct(res, <q>,     q);
    algorithm_struct(res, <dqdf>,  dqdf);
    return(res);
}

$==============================================================================
$ process a pair of forward+reverse directions
$==============================================================================

local direction_pair(state, u){

$-------------------------------------------------
$ compute area-vectors at interfaces
$-------------------------------------------------

    area = R26_area(state.tn, state.r);

$-------------------------------------------------
$ project area-vectors on the direction of propagation
$-------------------------------------------------

    areai = algorithm_dot_product(area, u, 3);

$-------------------------------------------------
$ obtain four projected areas for each cell with appropriate sign
$-------------------------------------------------

    areac = R26_areac(areai, state.ct, state.tc);

$-------------------------------------------------
$ cell resolution order for 'forward' direction
$-------------------------------------------------

    nc   = #state.volambda;                    $ number of cells
    deps = R26_sortdep(state.tc, areai, nc);   $ intermediate structure
    res  = R26_order(deps, *);                 $ compute order
    if(res.flag != 0){
        error("fail to obtain resolution order");
    }
    orderF = res.order;

$-------------------------------------------------
$ cell resolution order for 'resverse' direction
$-------------------------------------------------

    orderR = orderF[nc - (0 ... (nc - 1))];

$-------------------------------------------------
$ source function (F = integral of emissivity/opacity in frequency)
$ in LTE emissivity/opacity = Planck distribution
$ in LTE and gery approximation F =sigma * T^4 /pi
$ for simplicity here F = T^4
$-------------------------------------------------

    f = state.t^4;

$-------------------------------------------------
$   set node deposition to zero
$-------------------------------------------------

    q = state.t * 0;

$-------------------------------------------------
$ solve forward intensity 'int' (3 values per face)
$-------------------------------------------------

    R26_transport(areac, 
                  state.cn, 
                  ctrl = 2:1:0:0,              $ standard control flags
                  state.ct, 
                  f, 
                  int = double(state.tn * 0),  $ 3 * nt zeros 
                  orderF, 
                  state.tn, 
                  state.volambda);

$-------------------------------------------------
$ accumulate deposition associated to forward direction
$-------------------------------------------------

    R26_deposition(areac, 
                   state.cn, 
                   ctrl = 0:0,                 $ standard control flags
                   state.ct, 
                   int,                        $ evaluated by R26_transport()
                   f, 
                   q,                          $ upgraded by this routine 
                   state.volambda);

$-------------------------------------------------
$ solve reverse intensity 'int' (3 values per face)
$-------------------------------------------------

    R26_transport(-areac,                      $ interchange entry <--> exit
                  state.cn, 
                  ctrl = 2:1:0:0,              $ standard control flags
                  state.ct, 
                  f, 
                  int = double(state.tn * 0),  $ 3 * nt zeros 
                  orderR, 
                  state.tn, 
                  state.volambda);

$-------------------------------------------------
$ accumulate deposition associated to reverse direction
$-------------------------------------------------

    R26_deposition(-areac,                     $ interchange entry <--> exit
                   state.cn, 
                   ctrl = 0:0,                 $ standard control flags
                   state.ct, 
                   int,                        $ evaluated by R26_transport()
                   f, 
                   q,                          $ upgraded by this routine 
                   state.volambda);

$-------------------------------------------------
$ compute derivative dqdf at nodes (forward + reverse)
$-------------------------------------------------

    aux  = R26_derdepo(area, 
                       areai, 
                       ctrl = 0,               $ standard control flags
                       state.cn, 
                       state.ct, 
                       np = #state.t,          $ number of nodes
                       state.volambda, 
                       state.tc);
    dqdf = aux.md;

$-------------------------------------------------
$ pack data and return
$-------------------------------------------------

    res = algorithm_struct();
    algorithm_struct(res, <q>,     q);
    algorithm_struct(res, <dqdf>,  dqdf);
    return(res);
}
