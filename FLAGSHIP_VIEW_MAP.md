# Reading the flagship graphics

For each ion, the moving axisymmetric AIM surface is traced from its electron
number-density gradient. Coordinates and time come from the same trajectory
as the charge, energy and momentum ledgers. A view may discard coordinates,
so the caption identifies the slice or projection.

| Representation | Flagship object and annotation |
| --- | --- |
| 0D | The intersection of the AIM surface with the bond axis. Mark it as a point in each frame. Its time-series panel subtracts that ion's own initial coordinate. |
| 1D | The meridional radius is the parameter along the sampled surface graph. Its slope belongs to the surface geometry. Its normal velocity supplies the sweep. |
| 2D | At a fixed time, show the meridional section through the axis. Identify the moving top, fixed floor, fixed cylinder, and outward normal. An in-plane arrow represents the local orientation. |
| 3D | Revolve the measured meridional graph about the bond axis. Each horizontal ring is one surface radius. Mark the two time caps on separate frames. |
| 4D | The spatial patch at each time traces a world tube. The cut represents it by paired frames, an axial time trace, and the time-integrated cap and face ledger. |

The zero-flux surface condition and the normal component of the number
current have different roles. The surface selects the region through
\(\nabla\rho\cdot\mathbf n=0\). The signed ordinary current is
\(\mathbf j\cdot\mathbf n\), and the separate sweep is \(-\rho v_n\).
Keep both contributions visible in a time or ledger view. For a stress
figure, a drawn traction denotes the action of the stress on the oriented
face. The axial momentum results in this cut are the measured clamped
canonical component integrated on the moving patch.

The basis view uses a fixed radial grid and highlights changing occupation
of positive-energy box spinors. It shares color and isotope labels with
the surface figures. It has its own units and ordinate. Box occupation is
an internal basis diagnostic. The figures retain the physical
coordinate chart and pulse time in their source data.

See the [series findings](FLAGSHIP_CUT.md) and
[flagship-followup](FLAGSHIP_FOLLOWUP.md) for the complete action
and Lengyel spacetime graphics work.
