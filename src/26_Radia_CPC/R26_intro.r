$$=R26_intro()
$$   Definitions of structures used in this package
$$
$$     grid  - unstructured 3D grid composed of tetrahedral elements. Each
$$             tetrahedra has four vertices (nodes) and four triangular faces.
$$             nodes and faces can be shared between several tetrahedra.
$$
$$     index - integer number labelling geometric elements. For example,
$$             the nodes of a grid. The numbers start from 1. Zero or negative
$$             values are used only for special purposes
$$
$$     nc    - number of cells (scalar integer)
$$
$$     nt    - number of faces/triangles (scalar integer)
$$
$$     np    - number of nodes (scalar integer)
$$
$$     nb    - number of faces/triangles at the boundary (scalar integer)
$$
$$     cn    - cell-to-node connectivity. Integer array with consecutive 4 
$$             indices for each tetrahedra. The first 3 indices define the 
$$             base in counterclockwise sense. (integer array of size 4*nc)
$$
$$     ct    - cell-to-triangle connectivity. For each cell, four consecutive
$$             face/triangle indices. This table is in correspondence to
$$             'cn': ct[4*(k-1)+i] is the face of tetrahedron k in front of its
$$             vertice cn[4*(k-1)+i]. (integer of size 4*nc)
$$
$$     tn    - triangle-to-node connectivity. For each triangular face,
$$             the indices of its three nodes should be sorted by increasing 
$$             values. (integer of size 3*nt)
$$
$$     tc    - triangle-to-cell connectivity. For each triangular face,
$$             two consecutive indices of the cells on both sides of the face. 
$$             For faces at the boundary, where a cell is not present in one
$$             of the sides, the index is zero or negative.
$$             The normal vector of the face points from the first index to 
$$             the second index (integer of size 3*nt).
$$
$$     cc    - cell-to-cell conectivity. For each cell, four consecutive
$$             cell indices. For cells at the boundary, where neighbor cells
$$             can not exist, the index is zero or set to a negative value.
$$             This table is in correspondence to 'cn': cc[4*(k-1)+i] is the 
$$             tetrahedron in front of vertice cn[4*(k-1)+i] of tetrahedron k. 
$$             (integer of size 4*nc)
$$
$$     r     - node coordinates. Three consecutive cartesian coordinates for
$$             each node (double array of size 3*np)
$$
$$     f     - radiation source function at nodes (double array of size np)
$$
$$     vol   - volume of cells (double array of size nc)
$$
$$     volambda - volume of cells divided by radiation mean-free-path
$$             (double array of size nc)
$$
$$     u     - direction. defined by a unit vector with three components
$$             (double array of size 3)
$$
$$     area  - vector areas of interfaces. Three consecutive components for 
$$             face/triangle. The direction of vector is defined by the order
$$             of the nodes in tn. If the sense in CCW, the vector points to
$$             the observer (double array of size 3*nt)
$$
$$     areai - vector areas of interface projected along the direction of
$$             radiation propagation u (double array of size nt)
$$
$$     areac - Projected areas of cell interfaces. For each tetrahedral cell, 
$$             four consecutive values, the projection of surface areas of the
$$             faces (pointing outwards) on the direction of radiation 
$$             propagation. I.e., negative/positive values for radiation 
$$             input/exit faces. The values are in correspondence with 
$$             array ct (double array of size 4*nc)
$$
$$     arean - the same as areac
$$
$$     int   - radiation intensities at the nodes of each triangle. In
$$             correspondence with array tn (double array of size 3*nt)
$$
$$     q     - power deposition in a node for a given frequency group and
$$             per unit of solid angle. Can correspond either to a direction
$$             or to a pair of forward/reverse directions (double array of 
$$             size np)
$$
$$     dqdf  - partial derivative, at nodes, of power deposition q respect 
$$             to the source function f (double array of size np)
$$     
$$     bfi   - array of indices to boundary faces (integer array of size nb )
$$
$$     bfs   - for each boundary face an integer value, +1/-1 if the
$$             vector area of the interface points outwards/inwards the mesh
$$             (integer array of nb)
$$
$$     order - integer array of cell indices indicating in which order the
$$             cells have to be processed to solve transport equation.
$$             (integer array of size nc or larger)
local dummy(){}
