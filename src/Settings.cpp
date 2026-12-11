/*
 *  AmbiX12 for X-Plane 12.4.5+
 *  Copyleft 2017, 2027 Vital Dziadziula
 *  Licensed under the GNU General Public License v3.0
 */

#include "Settings.h"
#include <cmath>
#include <algorithm>
#include <fstream>
#include <vector>

AmbiState g_ambi;

// Null-safe wrappers for reading and writing X-Plane DataRefs
static inline void SetF(XPLMDataRef ref, float val) {
    if (ref) XPLMSetDataf(ref, val);
}
static inline float GetF(XPLMDataRef ref, float fallback = 0.0f) {
    return ref ? XPLMGetDataf(ref) : fallback;
}
static inline void SetI(XPLMDataRef ref, int val) {
    if (ref) XPLMSetDatai(ref, val);
}

// Resolves all X-Plane DataRef pointers (called once after simulator startup)
void FindAllDataRefs() {
    auto& d = g_ambi.dr;
    d.airport_lights_on             = XPLMFindDataRef("sim/graphics/scenery/airport_lights_on");
    d.autoexposure_gain_lo          = XPLMFindDataRef("sim/private/controls/autoexposure/gain_lo");
    d.barometer_sealevel_inhg       = XPLMFindDataRef("sim/weather/barometer_sealevel_inhg");
    d.barometer_setting_pilot       = XPLMFindDataRef("sim/cockpit2/gauges/actuators/barometer_setting_in_hg_pilot");
    d.barometer_setting_copilot     = XPLMFindDataRef("sim/cockpit2/gauges/actuators/barometer_setting_in_hg_copilot");
    d.barometer_setting_stby        = XPLMFindDataRef("sim/cockpit2/gauges/actuators/barometer_setting_in_hg_stby");
    d.bloom1                        = XPLMFindDataRef("sim/private/controls/hdr/bloom1");
    d.bloom_end_mip                 = XPLMFindDataRef("sim/private/controls/hdr/bloom_end_mip");
    d.bloom_exponent                = XPLMFindDataRef("sim/private/controls/hdr/bloom_exponent");
    d.cars_lod                      = XPLMFindDataRef("sim/private/controls/cars/lod_min");
    d.cloud_ms_length               = XPLMFindDataRef("sim/private/controls/cloud/ms_length");
    d.cloud_ms_attenuation          = XPLMFindDataRef("sim/private/controls/cloud/ms_attenuation");
    d.cloud_ms_attenuation_mix      = XPLMFindDataRef("sim/private/controls/cloud/ms_attenuation_mix");
    d.cloud_opacity_floor           = XPLMFindDataRef("sim/private/controls/cloud/opacity_floor");
    d.cloud_shadow_length           = XPLMFindDataRef("sim/private/controls/cloud/shadow_length");
    d.cloud_sunset_threshold        = XPLMFindDataRef("sim/private/controls/cloud/sunset_threshold");
    d.draw_cars                     = XPLMFindDataRef("sim/private/controls/reno/draw_cars_05");
    d.ev100_min                     = XPLMFindDataRef("sim/private/controls/photometric/ev100_min");
    d.ev100_max                     = XPLMFindDataRef("sim/private/controls/photometric/ev100_max");
    d.expo_inc_speed                = XPLMFindDataRef("sim/private/controls/exposure/speed_up");
    d.expo_dec_speed                = XPLMFindDataRef("sim/private/controls/exposure/speed_down");
    d.kill_3D_rain                  = XPLMFindDataRef("sim/private/controls/rain/kill_3d_rain");
    d.lightning_brightness          = XPLMFindDataRef("sim/private/controls/lightning/brightness");
    d.lights_attenuation1           = XPLMFindDataRef("sim/private/controls/lights/photobb/attenuation1");
    d.lights_attenuation2           = XPLMFindDataRef("sim/private/controls/lights/photobb/attenuation2");
    d.lights_attenuation3           = XPLMFindDataRef("sim/private/controls/lights/photobb/attenuation3");
    d.lights_cellx1                 = XPLMFindDataRef("sim/private/controls/lights/photobb/cellx1");
    d.lights_cellx2                 = XPLMFindDataRef("sim/private/controls/lights/photobb/cellx2");
    d.lights_cellx3                 = XPLMFindDataRef("sim/private/controls/lights/photobb/cellx3");
    d.lights_celly1                 = XPLMFindDataRef("sim/private/controls/lights/photobb/celly1");
    d.lights_celly2                 = XPLMFindDataRef("sim/private/controls/lights/photobb/celly2");
    d.lights_celly3                 = XPLMFindDataRef("sim/private/controls/lights/photobb/celly3");
    d.lights_dist_exp1              = XPLMFindDataRef("sim/private/controls/lights/photobb/dist_exp1");
    d.lights_exp_lim1               = XPLMFindDataRef("sim/private/controls/lights/photobb/exp_lim1");
    d.lights_exp_lim2               = XPLMFindDataRef("sim/private/controls/lights/photobb/exp_lim2");
    d.lights_exp_lim3               = XPLMFindDataRef("sim/private/controls/lights/photobb/exp_lim3");
    d.lights_mult1                  = XPLMFindDataRef("sim/private/controls/lights/photobb/mult1");
    d.lights_mult2                  = XPLMFindDataRef("sim/private/controls/lights/photobb/mult2");
    d.lights_mult3                  = XPLMFindDataRef("sim/private/controls/lights/photobb/mult3");
    d.lights_size1                  = XPLMFindDataRef("sim/private/controls/lights/photobb/size1");
    d.lights_size2                  = XPLMFindDataRef("sim/private/controls/lights/photobb/size2");
    d.lights_size3                  = XPLMFindDataRef("sim/private/controls/lights/photobb/size3");
    d.lights_vasi_papi_red_b        = XPLMFindDataRef("sim/private/controls/lights/vasi_papi/red/b");
    d.lights_vasi_papi_red_g        = XPLMFindDataRef("sim/private/controls/lights/vasi_papi/red/g");
    d.lights_vasi_papi_red_r        = XPLMFindDataRef("sim/private/controls/lights/vasi_papi/red/r");
    d.lights_vasi_papi_white_b      = XPLMFindDataRef("sim/private/controls/lights/vasi_papi/white/b");
    d.lights_vasi_papi_white_g      = XPLMFindDataRef("sim/private/controls/lights/vasi_papi/white/g");
    d.lights_vasi_papi_white_r      = XPLMFindDataRef("sim/private/controls/lights/vasi_papi/white/r");
    d.moon_nits                     = XPLMFindDataRef("sim/private/controls/moon/nits");
    d.new_clouds_density            = XPLMFindDataRef("sim/private/controls/new_clouds/density");
    d.new_clouds_direct             = XPLMFindDataRef("sim/private/controls/new_clouds/direct");
    d.new_clouds_high_freq_amp      = XPLMFindDataRef("sim/private/controls/new_clouds/high_freq_amp");
    d.new_clouds_high_freq_rat      = XPLMFindDataRef("sim/private/controls/new_clouds/high_freq_rat");
    d.new_clouds_low_freq_rat       = XPLMFindDataRef("sim/private/controls/new_clouds/low_freq_rat");
    d.new_clouds_march_seg_count    = XPLMFindDataRef("sim/private/controls/new_clouds/march/seg_count");
    d.new_clouds_march_seg_steps    = XPLMFindDataRef("sim/private/controls/new_clouds/march/seg_steps");
    d.override_airport_lites        = XPLMFindDataRef("sim/operation/override/override_airport_lites");
    d.ozone_r                       = XPLMFindDataRef("sim/private/controls/atmo/ozone_r");
    d.ozone_g                       = XPLMFindDataRef("sim/private/controls/atmo/ozone_g");
    d.ozone_b                       = XPLMFindDataRef("sim/private/controls/atmo/ozone_b");
    d.ozone_center                  = XPLMFindDataRef("sim/private/controls/atmo/ozone_center");
    d.ozone_width                   = XPLMFindDataRef("sim/private/controls/atmo/ozone_width");
    d.reno_LOD_bias_rat             = XPLMFindDataRef("sim/private/controls/reno/LOD_bias_rat");
    d.scattering_earth_albedo       = XPLMFindDataRef("sim/private/controls/scattering/earth_albedo");
    d.scattering_mie_absorption_exp = XPLMFindDataRef("sim/private/controls/scattering/mie_absorption_exponent");
    d.scattering_mie_albedo         = XPLMFindDataRef("sim/private/controls/scattering/mie_albedo");
    d.scattering_mie_scattering_exp = XPLMFindDataRef("sim/private/controls/scattering/mie_scattering_exponent");
    d.scattering_multi_rat          = XPLMFindDataRef("sim/private/controls/scattering/multi_rat");
    d.scattering_single_rat         = XPLMFindDataRef("sim/private/controls/scattering/single_rat");
    d.skyc_min_dsf_vis_ever         = XPLMFindDataRef("sim/private/controls/skyc/min_dsf_vis_ever");
    d.skyc_max_dsf_vis_ever         = XPLMFindDataRef("sim/private/controls/skyc/max_dsf_vis_ever");
    d.stars_gain_photometric        = XPLMFindDataRef("sim/private/controls/stars/gain_photometric");
    d.static_plane_density          = XPLMFindDataRef("sim/private/controls/park/static_plane_density");
    d.sun_glare_falloff_max         = XPLMFindDataRef("sim/private/controls/sun/glare_falloff_max");
    d.terrain_far_lit_ratio         = XPLMFindDataRef("sim/private/controls/terrain/far_lit_ratio");
    d.use_system_time               = XPLMFindDataRef("sim/time/use_system_time");
    d.view_y_meters                 = XPLMFindDataRef("sim/graphics/view/view_y");
    d.agl_meters                    = XPLMFindDataRef("sim/flightmodel/position/y_agl");
    d.rain_scale                    = XPLMFindDataRef("sim/private/controls/rain/scale");
    d.brightness_gain               = XPLMFindDataRef("sim/private/controls/color_management/sdr/output_gain");
    d.saturation_gain               = XPLMFindDataRef("sim/private/controls/color_management/sdr/saturation");
    d.output_gamma                  = XPLMFindDataRef("sim/private/controls/color_management/sdr/output_gamma");
    d.airport_light_level           = XPLMFindDataRef("sim/graphics/scenery/airport_light_level");
    d.masterVolume                  = XPLMFindDataRef("sim/operation/sound/master_volume_ratio");
    d.exteriorVolume                = XPLMFindDataRef("sim/operation/sound/exterior_volume_ratio");
    d.interiorVolume                = XPLMFindDataRef("sim/operation/sound/interior_volume_ratio");
    d.pilotVolume                   = XPLMFindDataRef("sim/operation/sound/pilot_volume_ratio");
    d.copilotVolume                 = XPLMFindDataRef("sim/operation/sound/copilot_volume_ratio");
    d.radioVolume                   = XPLMFindDataRef("sim/operation/sound/radio_volume_ratio");
    d.enviroVolume                  = XPLMFindDataRef("sim/operation/sound/enviro_volume_ratio");
    d.uiVolume                      = XPLMFindDataRef("sim/operation/sound/ui_volume_ratio");
}
// Applies base visual tweaks on plugin initialization
void InitSettings() {
    auto& d = g_ambi.dr;
    SetF(d.bloom1, -5.0f);
    SetF(d.bloom_end_mip, 10.0f);
    SetF(d.cloud_ms_length, 80.0f);
    SetF(d.cloud_ms_attenuation, 0.1f);
    SetF(d.cloud_ms_attenuation_mix, 0.7f);
    SetF(d.cloud_opacity_floor, 0.01f);
    SetF(d.cloud_shadow_length, 1600.0f);
    SetF(d.cloud_sunset_threshold, -5.5f);
    SetF(d.ev100_max, 14.8f);
    SetF(d.ev100_min, 3.5f);
    SetF(d.expo_dec_speed, 600.0f);
    SetF(d.expo_inc_speed, 600.0f);
    SetF(d.lightning_brightness, 5000.0f);
    SetF(d.lights_attenuation1, 4.25f);
    SetF(d.lights_attenuation2, 0.00015f);
    SetF(d.lights_attenuation3, 0.0009f);
    SetF(d.lights_cellx1, 8.0f);
    SetF(d.lights_cellx2, 8.0f);
    SetF(d.lights_cellx3, 8.0f);
    SetF(d.lights_celly1, 4.0f);
    SetF(d.lights_celly2, 6.0f);
    SetF(d.lights_celly3, 0.0f);
    SetF(d.lights_exp_lim1, 9.8f);
    SetF(d.lights_exp_lim2, 7.0f);
    SetF(d.lights_exp_lim3, 2.0f);
    SetF(d.lights_mult1, 2.0f);
    SetF(d.lights_mult2, 2.0f);
    SetF(d.lights_mult3, 4.0f);
    SetF(d.lights_size1, 0.85f);
    SetF(d.lights_size2, 20.0f);
    SetF(d.lights_size3, 16.0f);
    SetF(d.moon_nits, 650.0f);
    SetF(d.new_clouds_march_seg_steps, 80.0f);
    SetF(d.ozone_center, 15000.0f);
    SetF(d.ozone_width, 58000.0f);
    SetF(d.rain_scale, 0.4f);
    SetF(d.scattering_earth_albedo, 0.15f);
    SetF(d.scattering_mie_absorption_exp, -1.3f);
    SetF(d.scattering_mie_scattering_exp, 0.6f);
    SetF(d.scattering_mie_albedo, 0.7f);
    SetF(d.scattering_multi_rat, 1.25f);
    SetF(d.skyc_min_dsf_vis_ever, 100000.0f);
    SetF(d.skyc_max_dsf_vis_ever, 200000.0f);
    SetF(d.sun_glare_falloff_max, 200.0f);
}

// Restores vanilla X-Plane 12 default values when "DEFAULT SETTINGS" is clicked
void DefaultSettings() {
    auto& d = g_ambi.dr;
    SetF(d.airport_light_level, 1.0f);
    SetF(d.autoexposure_gain_lo, 0.5f);
    SetF(d.bloom1, -5.9f);
    SetF(d.bloom_end_mip, 8.0f);
    SetF(d.bloom_exponent, 1.51f);
    SetF(d.cars_lod, 30000.0f);
    SetF(d.cloud_ms_length, 50.0f);
    SetF(d.cloud_ms_attenuation, 0.125f);
    SetF(d.cloud_ms_attenuation_mix, 0.5f);
    SetF(d.cloud_opacity_floor, 0.01f);
    SetF(d.cloud_shadow_length, 2000.0f);
    SetF(d.cloud_sunset_threshold, -5.5f);
    SetI(d.draw_cars, 4);
    g_ambi.road_trf = 1;
    SetF(d.ev100_max, 14.8f);
    SetF(d.ev100_min, 3.5f);
    SetF(d.expo_dec_speed, 5.0f);
    SetF(d.expo_inc_speed, 3.0f);
    SetF(d.lightning_brightness, 5.0f);
    SetF(d.lights_attenuation1, 4.25f);
    SetF(d.lights_attenuation2, 0.00015f);
    SetF(d.lights_attenuation3, 0.0009f);
    SetF(d.lights_cellx1, 8.0f);
    SetF(d.lights_cellx2, 8.0f);
    SetF(d.lights_cellx3, 8.0f);
    SetF(d.lights_celly1, 4.0f);
    SetF(d.lights_celly2, 6.0f);
    SetF(d.lights_celly3, 0.0f);
    SetF(d.lights_dist_exp1, -1.75f);
    SetF(d.lights_exp_lim1, 10.75f);
    SetF(d.lights_exp_lim2, 7.0f);
    SetF(d.lights_exp_lim3, 2.0f);
    SetF(d.lights_mult1, 2.0f);
    SetF(d.lights_mult2, 2.0f);
    SetF(d.lights_mult3, 4.0f);
    SetF(d.lights_size1, 0.85f);
    SetF(d.lights_size2, 24.0f);
    SetF(d.lights_size3, 36.0f);
    SetF(d.moon_nits, 785.0f);
    SetF(d.new_clouds_high_freq_amp, -0.85f);
    SetF(d.new_clouds_high_freq_rat, 7.3f);
    SetF(d.new_clouds_low_freq_rat, 8.0f);
    SetF(d.new_clouds_march_seg_steps, 80.0f);
    SetF(d.new_clouds_density, 25.0f);
    SetF(d.output_gamma, 1.0f);
    SetF(d.ozone_r, 2.427f);
    SetF(d.ozone_g, 1.508f);
    SetF(d.ozone_b, 0.105f);
    SetF(d.ozone_center, 22300.0f);
    SetF(d.ozone_width, 35600.0f);
    SetF(d.rain_scale, 1.0f);
    SetF(d.scattering_earth_albedo, 0.15f);
    SetF(d.scattering_mie_absorption_exp, -1.3f);
    SetF(d.scattering_mie_albedo, 0.9f);
    SetF(d.scattering_mie_scattering_exp, -1.3f);
    SetF(d.scattering_multi_rat, 1.25f);
    SetF(d.scattering_single_rat, 1.0f);
    SetF(d.skyc_min_dsf_vis_ever, 20000.0f);
    SetF(d.skyc_max_dsf_vis_ever, 100000.0f);
    SetF(d.sun_glare_falloff_max, 40.0f);
    SetF(d.terrain_far_lit_ratio, 0.15f);
    SetF(d.brightness_gain, 1.0f);
    SetF(d.saturation_gain, 1.0f);
    g_ambi.settings_saved = false;
}
// Serializes current user settings to AmbiX12_settings.cfg (24-line format)
void SaveSettings() {
    if (g_ambi.config_path.empty()) return;

    const auto& d = g_ambi.dr;
    std::vector<float> sv = {
        GetF(d.scattering_multi_rat, 1.25f),
        GetF(d.new_clouds_density, 25.0f),
        GetF(d.bloom_exponent, 1.51f),
        GetF(d.new_clouds_direct, 1.0f),
        GetF(d.new_clouds_high_freq_amp, -0.85f),
        GetF(d.new_clouds_high_freq_rat, 7.3f),
        GetF(d.new_clouds_low_freq_rat, 8.0f),
        GetF(d.new_clouds_march_seg_count, 7.0f),
        GetF(d.ozone_r, 2.427f),
        GetF(d.ozone_g, 1.508f),
        GetF(d.ozone_b, 0.105f),
        GetF(d.autoexposure_gain_lo, 0.5f),
        GetF(d.lights_dist_exp1, -1.75f),
        GetF(d.terrain_far_lit_ratio, 0.15f),
        GetF(d.brightness_gain, 1.0f),
        GetF(d.saturation_gain, 1.0f),
        GetF(d.scattering_single_rat, 1.0f),
        g_ambi.placeholder,
        GetF(d.cars_lod, 30000.0f),
        static_cast<float>(g_ambi.road_trf),
        g_ambi.placeholder,
        g_ambi.placeholder,
        g_ambi.placeholder,
        g_ambi.placeholder
    };

    std::ofstream file(g_ambi.config_path);
    if (file.is_open()) {
        for (float val : sv) {
            file << val << "\n";
        }
        g_ambi.settings_saved = true;
    }
}

// Loads user settings from AmbiX12_settings.cfg or creates a default file if missing
void LoadSettings() {
    if (g_ambi.config_path.empty()) return;

    std::ifstream file(g_ambi.config_path);
    if (!file.is_open()) {
        SaveSettings();
        return;
    }

    std::vector<float> sv;
    float val = 0.0f;
    while (sv.size() < 24 && (file >> val)) {
        sv.push_back(val);
    }

    if (sv.size() < 24) {
        SaveSettings();
        return;
    }

    auto& d = g_ambi.dr;
    SetF(d.scattering_multi_rat,       sv[0]);
    SetF(d.new_clouds_density,         sv[1]);
    SetF(d.bloom_exponent,             sv[2]);
    SetF(d.new_clouds_direct,          sv[3]);
    SetF(d.new_clouds_high_freq_amp,   sv[4]);
    SetF(d.new_clouds_high_freq_rat,   sv[5]);
    SetF(d.new_clouds_low_freq_rat,    sv[6]);
    SetF(d.new_clouds_march_seg_count, sv[7]);
    SetF(d.ozone_r,                    sv[8]);
    SetF(d.ozone_g,                    sv[9]);
    SetF(d.ozone_b,                    sv[10]);
    SetF(d.autoexposure_gain_lo,       sv[11]);
    SetF(d.lights_dist_exp1,           sv[12]);
    SetF(d.terrain_far_lit_ratio,      sv[13]);
    SetF(d.brightness_gain,            sv[14]);
    SetF(d.saturation_gain,            sv[15]);
    SetF(d.scattering_single_rat,      sv[16]);
    SetF(d.cars_lod,                   sv[18]);
    g_ambi.road_trf = static_cast<int>(sv[19]);

    g_ambi.settings_saved = true;
}

// Syncs Pilot, Copilot, and Standby altimeters with current local sea-level QNH
void SetQnhBaro() {
    float qnh = GetF(g_ambi.dr.barometer_sealevel_inhg, 29.92f);
    SetF(g_ambi.dr.barometer_setting_pilot, qnh);
    SetF(g_ambi.dr.barometer_setting_copilot, qnh);
    SetF(g_ambi.dr.barometer_setting_stby, qnh);
}

// Sets Pilot, Copilot, and Standby altimeters to standard pressure (29.92 inHg / 1013 hPa)
void SetStdBaro() {
    SetF(g_ambi.dr.barometer_setting_pilot, 29.92f);
    SetF(g_ambi.dr.barometer_setting_copilot, 29.92f);
    SetF(g_ambi.dr.barometer_setting_stby, 29.92f);
}

// Adjusts photometric star brightness dynamically based on MSL (65%) and AGL (35%) altitude
void UpdateDynamicStarGain() {
    float msl_m = std::max(0.0f, GetF(g_ambi.dr.view_y_meters));
    float agl_m = std::max(0.0f, GetF(g_ambi.dr.agl_meters));

    constexpr float min_gain = 20.0f;
    constexpr float max_gain = 100.0f;

    float msl_factor = std::pow(std::min(1.0f, msl_m / 11000.0f), 0.7f);
    float agl_factor = std::pow(std::min(1.0f, agl_m / 2500.0f), 0.6f);
    float combined   = (msl_factor * 0.65f) + (agl_factor * 0.35f);

    SetF(g_ambi.dr.stars_gain_photometric, min_gain + (max_gain - min_gain) * combined);
}

// Overrides airport runway/taxiway and VASI/PAPI lights (0 = AUTO, 1 = ON, 2 = OFF)
void UpdateAirportLights() {
    auto& d = g_ambi.dr;
    if (g_ambi.airport_lights == 1) {
        SetI(d.override_airport_lites, 1);
        SetI(d.airport_lights_on, 1);
        SetF(d.lights_vasi_papi_red_b, 0.0f);
        SetF(d.lights_vasi_papi_red_g, 0.0f);
        SetF(d.lights_vasi_papi_red_r, 2.0f);
        SetF(d.lights_vasi_papi_white_b, 0.64f);
        SetF(d.lights_vasi_papi_white_g, 0.96f);
        SetF(d.lights_vasi_papi_white_r, 1.27f);
    } else if (g_ambi.airport_lights == 2) {
        SetI(d.override_airport_lites, 1);
        SetI(d.airport_lights_on, 0);
        SetF(d.lights_vasi_papi_red_b, 0.0f);
        SetF(d.lights_vasi_papi_red_g, 0.0f);
        SetF(d.lights_vasi_papi_red_r, 0.0f);
        SetF(d.lights_vasi_papi_white_b, 0.0f);
        SetF(d.lights_vasi_papi_white_g, 0.0f);
        SetF(d.lights_vasi_papi_white_r, 0.0f);
    } else {
        SetI(d.override_airport_lites, 0);
        SetF(d.lights_vasi_papi_red_b, 0.0f);
        SetF(d.lights_vasi_papi_red_g, 0.0f);
        SetF(d.lights_vasi_papi_red_r, 2.0f);
        SetF(d.lights_vasi_papi_white_b, 0.64f);
        SetF(d.lights_vasi_papi_white_g, 0.96f);
        SetF(d.lights_vasi_papi_white_r, 1.27f);
    }
}

// Toggles X-Plane default road traffic density
void UpdateRoadTraffic() {
    SetI(g_ambi.dr.draw_cars, (g_ambi.road_trf == 1) ? 5 : 0);
}
