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

## Thermal SN pre-driving

For a dedicated isolated preparation run, build with these Config.sh options

```text
FIRE_PHYSICS_DEFAULTS=3
GALSF_SN_PREDRIVE
```

Use ComovingIntegrationOn 0 and choose the duration with TimeMax. This
mode replaces star formation with gas-triggered heating and suppresses
Type 2, 3 and 4 stellar feedback throughout the run. When written, the snapshot SFR
reports zero. For production, rebuild without GALSF_SN_PREDRIVE and use
the prepared snapshot as fresh initial conditions. Use native restarts
only to continue a preparation run with the same build.

After cooling, each active gas element with hydrogen number density
strictly above 0.1 cm^-3 draws an event count with mean
0.002 (m_gas / 100 Msun) dt / t_ff, where t_ff = sqrt(3 pi / (32 G rho)).
The standard GIZMO Poisson sampler uses a Gaussian approximation for
means of 30 or more. Each event adds 1e51 erg to that element alone,
with no ejecta, metals or direct momentum. Heating therefore depends on
gas mass resolution. SN_PREDRIVE log lines report the global expected and
drawn counts and the injected energy for each step with positive expectation.
