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

Add `GALSF_SN_PREDRIVE` to Config.sh for an independent thermal source
in isolated runs (`ComovingIntegrationOn 0`). It runs throughout the
simulation. Choose cooling, star formation and stellar feedback separately.
For example, use the following for cooling and pre-driving alone, with
no star formation or stellar feedback preset.

```text
COOLING
GALSF_SN_PREDRIVE
```

With `FIRE_PHYSICS_DEFAULTS=3`, the FIRE preset also enables cooling,
star formation and stellar feedback. All enabled sources add to the gas
energy budget. The Type 2 and Type 3 switches above apply to stellar
sources only. Snapshot SFR follows the normal star formation model.

For a separate preparation phase, choose its duration with TimeMax,
then rebuild without GALSF_SN_PREDRIVE and use the prepared snapshot as
fresh initial conditions. Continue native restarts with the same build.

The parameter file accepts two optional settings when GALSF_SN_PREDRIVE
is enabled. These are the defaults.

```text
PreSNCritPhysDensity 0.1
PreSNSfEffPerFreeFall 0.002
```

Both values must be finite and nonnegative. PreSNCritPhysDensity is the
hydrogen number density threshold in cm^-3. PreSNSfEffPerFreeFall is
the dimensionless pseudo-SFR efficiency per free-fall time (0.002 means
0.2%). Set it to zero to turn off pre-driving. These settings are read
again on restart and are independent of CritPhysDensity and SfEffPerFreeFall.

After any cooling and before star formation, each active gas element with
hydrogen number density strictly above PreSNCritPhysDensity draws an event
count with mean PreSNSfEffPerFreeFall (m_gas / 100 Msun) dt / t_ff,
where t_ff = sqrt(3 pi / (32 G rho)).
The standard GIZMO Poisson sampler uses a Gaussian approximation for
means of 30 or more. Each event adds 1e51 erg to that element alone,
with no ejecta, metals or direct momentum. Heating therefore depends on
gas mass resolution. SN_PREDRIVE log lines report the global expected and
drawn counts and the injected energy for each step with positive expectation.
