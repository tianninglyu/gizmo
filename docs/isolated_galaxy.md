# Isolated galaxy controls

Set these options in the copy of `src/Template_Config.sh` used as
`src/Config.sh`, then rebuild. The two switches are independent:

```text
GALSF_DISABLE_TYPE2_FEEDBACK
GALSF_DISABLE_TYPE3_FEEDBACK
```

They suppress mechanical and thermal stellar feedback, local H II heating,
radiation pressure, and stellar luminosity sources (including CHIMES local
stellar radiation) for the selected particle types. The particles retain
their gravitational mass. Type4 feedback still follows the compiled model.

## Cooling background

For isolated runs with the built-in cooling network, set
`CoolingRedshift` in the parameter file. The default is 0. It changes
the UV background, the redshift slice of the species cooling tables, and
the CMB used by cooling. Physical coordinates and density units are independent
of this parameter. Cosmological runs use the evolving scale factor.
With `RT_ISRF_BACKGROUND`, `Redshift_RT_Background` and `z_background`
are alternate names for the same value. Use one spelling per run.
External CHIMES and Grackle cooling tables follow their own configuration.

## Thermal supernova timing

With the one-shot `GALSF_FB_THERMAL` model, set `ThermalFBDelayMyr` to a
finite nonnegative stellar age in physical Myr. It defaults to 5. A value of
0 allows feedback at the first eligible evaluation. This parameter applies to
the thermal model, while FIRE mechanical SN use their age-dependent event rates.

For standalone thermal feedback, restartable HDF5 snapshots carry a
`ThermalFeedbackDone` field for each stellar population. A value of 1
means the one-shot event is spent. A snapshot restart rejects older snapshots
that lack the field because the original event history cannot be recovered
from stellar age. Native restart files must use a compatible build layout.
