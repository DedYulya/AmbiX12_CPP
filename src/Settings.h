/*
 *  AmbiX12 for X-Plane 12.4.5+
 *  Copyleft 2017, 2027 Vital Dziadziula
 *  Licensed under the GNU General Public License v3.0
 */

#pragma once
#include "XPLMDataAccess.h"
#include <string>

// Container for all X-Plane DataRef pointers used by the plugin
struct AmbiDataRefs {
    // Barometer & Altimeters
    XPLMDataRef barometer_sealevel_inhg           = nullptr;
    XPLMDataRef barometer_setting_pilot           = nullptr;
    XPLMDataRef barometer_setting_copilot         = nullptr;
    XPLMDataRef barometer_setting_stby            = nullptr;

    // Atmosphere & Scattering
    XPLMDataRef ozone_r                           = nullptr;
    XPLMDataRef ozone_g                           = nullptr;
    XPLMDataRef ozone_b                           = nullptr;
    XPLMDataRef ozone_center                      = nullptr;
    XPLMDataRef ozone_width                       = nullptr;
    XPLMDataRef scattering_earth_albedo           = nullptr;
    XPLMDataRef scattering_mie_absorption_exp     = nullptr;
    XPLMDataRef scattering_mie_albedo             = nullptr;
    XPLMDataRef scattering_mie_scattering_exp     = nullptr;
    XPLMDataRef scattering_multi_rat              = nullptr;
    XPLMDataRef scattering_single_rat             = nullptr;
    XPLMDataRef skyc_min_dsf_vis_ever             = nullptr;
    XPLMDataRef skyc_max_dsf_vis_ever             = nullptr;
    XPLMDataRef sun_glare_falloff_max             = nullptr;

    // Volumetric Clouds & Precipitation
    XPLMDataRef cloud_ms_length                   = nullptr;
    XPLMDataRef cloud_ms_attenuation              = nullptr;
    XPLMDataRef cloud_ms_attenuation_mix          = nullptr;
    XPLMDataRef cloud_opacity_floor               = nullptr;
    XPLMDataRef cloud_shadow_length               = nullptr;
    XPLMDataRef cloud_sunset_threshold            = nullptr;
    XPLMDataRef new_clouds_density                = nullptr;
    XPLMDataRef new_clouds_direct                 = nullptr;
    XPLMDataRef new_clouds_high_freq_amp          = nullptr;
    XPLMDataRef new_clouds_high_freq_rat          = nullptr;
    XPLMDataRef new_clouds_low_freq_rat           = nullptr;
    XPLMDataRef new_clouds_march_seg_count        = nullptr;
    XPLMDataRef new_clouds_march_seg_steps        = nullptr;
    XPLMDataRef kill_3D_rain                      = nullptr;
    XPLMDataRef rain_scale                        = nullptr;
    XPLMDataRef lightning_brightness              = nullptr;

    // Lighting, Exposure & Color Management
    XPLMDataRef airport_lights_on                 = nullptr;
    XPLMDataRef override_airport_lites            = nullptr;
    XPLMDataRef airport_light_level               = nullptr;
    XPLMDataRef autoexposure_gain_lo              = nullptr;
    XPLMDataRef ev100_min                         = nullptr;
    XPLMDataRef ev100_max                         = nullptr;
    XPLMDataRef expo_inc_speed                    = nullptr;
    XPLMDataRef expo_dec_speed                    = nullptr;
    XPLMDataRef bloom1                            = nullptr;
    XPLMDataRef bloom_end_mip                     = nullptr;
    XPLMDataRef bloom_exponent                    = nullptr;
    XPLMDataRef moon_nits                         = nullptr;
    XPLMDataRef stars_gain_photometric            = nullptr;
    XPLMDataRef terrain_far_lit_ratio             = nullptr;
    XPLMDataRef brightness_gain                   = nullptr;
    XPLMDataRef saturation_gain                   = nullptr;
    XPLMDataRef output_gamma                      = nullptr;

    // Photometric Billboard & VASI/PAPI Lights
    XPLMDataRef lights_attenuation1               = nullptr;
    XPLMDataRef lights_attenuation2               = nullptr;
    XPLMDataRef lights_attenuation3               = nullptr;
    XPLMDataRef lights_cellx1                     = nullptr;
    XPLMDataRef lights_cellx2                     = nullptr;
    XPLMDataRef lights_cellx3                     = nullptr;
    XPLMDataRef lights_celly1                     = nullptr;
    XPLMDataRef lights_celly2                     = nullptr;
    XPLMDataRef lights_celly3                     = nullptr;
    XPLMDataRef lights_dist_exp1                  = nullptr;
    XPLMDataRef lights_exp_lim1                   = nullptr;
    XPLMDataRef lights_exp_lim2                   = nullptr;
    XPLMDataRef lights_exp_lim3                   = nullptr;
    XPLMDataRef lights_mult1                      = nullptr;
    XPLMDataRef lights_mult2                      = nullptr;
    XPLMDataRef lights_mult3                      = nullptr;
    XPLMDataRef lights_size1                      = nullptr;
    XPLMDataRef lights_size2                      = nullptr;
    XPLMDataRef lights_size3                      = nullptr;
    XPLMDataRef lights_vasi_papi_red_b            = nullptr;
    XPLMDataRef lights_vasi_papi_red_g            = nullptr;
    XPLMDataRef lights_vasi_papi_red_r            = nullptr;
    XPLMDataRef lights_vasi_papi_white_b          = nullptr;
    XPLMDataRef lights_vasi_papi_white_g          = nullptr;
    XPLMDataRef lights_vasi_papi_white_r          = nullptr;

    // Scenery, Traffic, Position & Time
    XPLMDataRef cars_lod                          = nullptr;
    XPLMDataRef draw_cars                         = nullptr;
    XPLMDataRef reno_LOD_bias_rat                 = nullptr;
    XPLMDataRef static_plane_density              = nullptr;
    XPLMDataRef use_system_time                   = nullptr;
    XPLMDataRef view_y_meters                     = nullptr;
    XPLMDataRef agl_meters                        = nullptr;

    // Sound Volume Ratios
    XPLMDataRef masterVolume                      = nullptr;
    XPLMDataRef exteriorVolume                    = nullptr;
    XPLMDataRef interiorVolume                    = nullptr;
    XPLMDataRef pilotVolume                       = nullptr;
    XPLMDataRef copilotVolume                     = nullptr;
    XPLMDataRef radioVolume                       = nullptr;
    XPLMDataRef enviroVolume                      = nullptr;
    XPLMDataRef uiVolume                          = nullptr;
};

// Global plugin state and configuration variables
struct AmbiState {
    AmbiDataRefs dr;
    bool settings_saved = true;  // Tracks whether current settings match the saved config file
    int airport_lights  = 0;     // 0 = AUTO, 1 = ON, 2 = OFF
    int road_trf        = 0;     // 0 = OFF, 1 = ON
    float placeholder   = 0.0f;  // Reserved slot for backward-compatible .cfg file format
    std::string config_path;     // Full path to AmbiX12_settings.cfg
};

extern AmbiState g_ambi;

// Initialization, persistence, and preset functions
void FindAllDataRefs();
void InitSettings();
void DefaultSettings();
void SaveSettings();
void LoadSettings();

// Real-time environment and aircraft helpers
void SetQnhBaro();
void SetStdBaro();
void UpdateDynamicStarGain();
void UpdateAirportLights();
void UpdateRoadTraffic();
