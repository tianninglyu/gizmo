// Standalone host test of the production FIRE-3 sampler and feedback payload.
// Build from the repository root with MPI and Kokkos headers on the include path:
// mpicxx -std=c++20 -DGIZMO_config_H -DFIRE_PHYSICS_DEFAULTS=3 -ffunction-sections \
//   test/fire/imf_sne_regression.cc -Wl,--gc-sections -o /tmp/imf_sne
// On macOS replace -Wl,--gc-sections with -Wl,-dead_strip.
#include "../../src/galaxy_sf/stellar_evolution.cc"
#include <cassert>

global_data_all_processes All{};
particle_data star{}, *P = &star;
static double age;
double evaluate_stellar_age_Gyr(long) {return age;}
double particle_random_number(int, uint64_t, uint64_t, uint64_t draw) {return draw ? .7 : .75;}

int main()
{
    All.HubbleParam = 1;
    All.UnitMass_in_g = SOLAR_MASS_CGS;
    All.UnitVelocity_in_cm_per_s = 1.e8;
    All.UnitLength_in_cm = 1.e6 * SECONDS_PER_YEAR * UNIT_VEL_IN_CGS;
    All.SNe_Energy_Renormalization = 1;
    All.SolarAbundances[10] = .001;
    star.Type = 4;
    star.Mass = 1.e6;

    for(double t : {.044001, .044, .04399, .1}) {
        age = t;
        for(double dt : {.1, .001, 1.}) {
            double baseline_ia = 0.;
            for(int n : {0, 1, 100}) {
                star.IMF_NumMassiveStars = n;
                mechanical_fb_calculate_eventrates_SNe(0, dt);
                addFB_evaluate_data_in_ fb{};
                particle2in_addFB_SNe(&fb, 0);
                const double cc = star.CCSNe_ThisTimeStep, ia = star.SNe_ThisTimeStep - cc;
                assert(cc >= 0 && cc <= n && ia >= 0);
                if(n == 0) {baseline_ia = ia;}
                assert(ia == baseline_ia);
                if(t <= .044) {assert(ia == 0);}
                if(t == .044001 && dt == .1) {assert(cc == n && ia == 1);}
                if(t == .044001 && dt == .001 && n == 100) {assert(cc == 2);}
                const double mcc = cc * 10 * pow(DMIN(t,.044)/.0065, log(.6)/log(.044/.0065));
                assert(fabs(fb.Msne - mcc - 1.4*ia) < 1.e-4);
                const double energy = .5 * fb.Msne * fb.SNe_v_ejecta * fb.SNe_v_ejecta * UNIT_ENERGY_IN_CGS / 1.e51;
                assert(fabs(energy - ia - cc*pow(1.e-5,-.12)) < .001);
                if(t >= .044) {assert(fabs(fb.Msne*fb.yields[10] - mcc*.00183 - ia*1.4*.558) < .0001);}
            }
        }
    }
}
