# sn3d-CPC



Reference implementation accompanying:

R. Ramis, 
**An efficient three-dimensional SN radiation transport algorithm for inertial confinement fusion**,
Computer Physics Communications (2026)

## 1. Short Scientific Description

This repository contains the reference implementation of the three-dimensional discrete ordinates (SN) radiation transport algorithm described in the associated publication.

The radiation transport equation is solved on unstructured three-dimensional grids composed of tetrahedral elements. High angular resolution is achieved by representing the radiation field as a piecewise linear function defined on cell faces. This formulation naturally recovers the diffusion limit in optically thick regions.

Time integration is performed using the symmetric semi-implicit (SSI) method, providing unconditional stability and robust behavior in regimes where diffusion or flux-limited approximations are inadequate.

The present distribution provides a minimal working configuration intended to illustrate the structure and use of the solver.

## 2. Repository Contents
### src/26_Radia_CPC

Core implementation of the radiation transport algorithm.

Although computationally intensive components are written in C, the overall software is developed in the domain-specific language r94. A dedicated translator converts .r source files into standard C code prior to compilation.

Main components:

`R26_transport.r` - Computation of the radiation field (Sections 4.1–4.2 and Appendix A of the paper)

`R26_order.r` - Determination of the cell sweeping order (Section 4.3)

`R26_deposition.r` - Radiation–matter energy coupling (Section 5)

`R26_SSI.r` - Nonlinear solution of the SSI scheme (Section 6.4)

`R26_derdepo.r` - Evaluation of the temperature dependence of deposition (Appendix B)

`R26_example.r` - Minimal example integrating the above components for a simple mesh (6 nodes, 3 tetrahedra). This example is intentionally small and is designed to allow direct inspection of the numerical evolution without the need for post-processing tools. The program outputs:

    Nodal temperatures

    Physical energy

    Ghost energy
    
as functions of time. For realistic three-dimensional simulations involving large meshes, external post-processing tools are required for data visualization.

### src/kernel-4.4, src/lib-4.3, src/libA-1.2

General-purpose supporting libraries required by the solver.

### src/trasnl-4.3

Source code of the r94 to C translator.

### Additional documentation of the r94 language.
``docs/2009_r94_manual.pdf``- Only chapters 5 and 6 are relevant for understanding the present implementation.

## 3. Compilation

**Expected operating system:** Linux

**Compiler:** gcc (tested with version 11.4.0 and earlier versions)

The complete build process is controlled by the provided Makefile and auxiliary scripts in scripts/.
The commands:

    make

 builds everything including the r94 to C translator (bin/r94)  and the executable example (bin/R26_example)


    make test

executes the example and produces an ASCII output file: results/R26_example.out

Clean build artifacts

    make clean

cleans build artifacts and restores the repository to its initial state.

## 4. License

This software is distributed under the MIT License (see LICENSE file).
