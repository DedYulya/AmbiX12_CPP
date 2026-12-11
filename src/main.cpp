/*
 *  AmbiX12 for X-Plane 12.4.5+
 *  Copyleft 2017, 2027 Vital Dziadziula
 *  Licensed under the GNU General Public License v3.0
 */

#include "XPLMPlugin.h"
#include "XPLMDisplay.h"
#include "XPLMGraphics.h"
#include "XPLMProcessing.h"
#include "XPLMDataAccess.h"
#include "XPLMMenus.h"
#include "XPLMUtilities.h"

#include "ImgWindow.h"
#include "imgee.h"
#include "Settings.h"

#include <cmath>
#include <cstring>
#include <cstdio>
#include <vector>
#include <string>

static int g_menu_container_idx = -1;
static XPLMMenuID g_menu_id = nullptr;
static XPLMCommandRef g_toggle_cmd = nullptr;
static bool g_initialized = false;

// Helper wrapper for float sliders with reset button and mouse-wheel step control
static bool UiSliderFloat(const char* label, XPLMDataRef ref, float min_v, float max_v, float def_v, const char* fmt, float step, bool marks_unsaved = true) {
    if (!ref) return false;
    float val = XPLMGetDataf(ref);
    if (ImGui::SliderWithReset(label, &val, def_v, min_v, max_v, fmt, 0, step)) {
        XPLMSetDataf(ref, val);
        if (marks_unsaved) g_ambi.settings_saved = false;
        return true;
    }
    return false;
}

// Main floating ImGui window class
class AmbiX12Window : public ImgWindow {
public:
    AmbiX12Window(int left, int top, int right, int bottom)
        : ImgWindow(left, top, right, bottom, xplm_WindowDecorationRoundRectangle, xplm_WindowLayerFloatingWindows) {
        SetWindowTitle("AmbiX12 - Environment Control");
        SetWindowResizingLimits(540, 445, 540, 445); // Lock window dimensions
    }

protected:
    void buildInterface() override {
        auto& d = g_ambi.dr;
        float qnh = d.barometer_sealevel_inhg ? XPLMGetDataf(d.barometer_sealevel_inhg) : 29.92f;
        int hpa   = static_cast<int>(std::round(qnh * 33.8639f));

        // --- Header Bar (Title, Version Badge, QNH Readout & Altimeter Sync Buttons) ---
        char header_buf[128];
        std::snprintf(header_buf, sizeof(header_buf), "**AmbiX12** <badge orange>v2.0.1</badge>   |   QNH: **%d hPa** / **%.2f inHg**", hpa, qnh);
        ImGui::MD::Text(header_buf);

        const float qnh_w       = 75.0f;
        const float std_w       = 75.0f;
        const float top_spacing = 8.0f;
        const float top_total_w = qnh_w + std_w + top_spacing;

        ImGui::SameLine();
        float top_avail_w = ImGui::GetContentRegionAvail().x;
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + top_avail_w - top_total_w);

        if (ImGui::Button("SET QNH", ImVec2(qnh_w, 24.0f))) {
            SetQnhBaro();
        }
        ImGui::TimedTooltip::Text("Set aerodrome pressure on all altimeters (X-Plane Barometer only)");

        ImGui::SameLine(0.0f, top_spacing);
        if (ImGui::Button("SET QNE", ImVec2(std_w, 24.0f))) {
            SetStdBaro();
        }
        ImGui::TimedTooltip::Text("Set standard pressure (X-Plane Barometer only)");

        ImGui::Separator();
        ImGui::Spacing();

        // Store vertical Y position of the tab bar to align the Real Time toggle later
        float tabs_y = ImGui::GetCursorPosY();

        if (ImGui::BeginTabBar("AmbiX12Tabs")) {

            // --- Tab 1: Clouds & Atmosphere ---
            if (ImGui::BeginTabItem("Clouds & Atmo")) {
                ImGui::Spacing();
                UiSliderFloat("Atmospheric Scattering", d.scattering_multi_rat,       0.0f,   2.0f,   1.25f, "%.2f", 0.01f);
                UiSliderFloat("Sun Glare Scattering",   d.scattering_single_rat,      0.0f,   2.0f,   1.00f, "%.2f", 0.01f);
                UiSliderFloat("Clouds Density",         d.new_clouds_density,        10.0f, 500.0f,  25.00f, "%.0f", 5.00f);
                UiSliderFloat("Clouds Direct Lighting", d.new_clouds_direct,          0.0f,   3.0f,   1.00f, "%.2f", 0.01f);
                UiSliderFloat("High Freq Amplitude",    d.new_clouds_high_freq_amp,  -1.0f,   0.0f,  -0.85f, "%.2f", 0.01f);
                UiSliderFloat("High Freq Ratio",        d.new_clouds_high_freq_rat,   0.0f,  20.0f,   7.30f, "%.1f", 0.10f);
                UiSliderFloat("Low Freq Ratio",         d.new_clouds_low_freq_rat,    0.0f,  20.0f,   8.00f, "%.1f", 0.10f);

                ImGui::Spacing();
                if (d.kill_3D_rain) {
                    bool rain_disabled = (XPLMGetDataf(d.kill_3D_rain) > 0.5f);
                    if (ImGui::ToggleButton("Disable 3D Rain / Snow", &rain_disabled)) {
                        XPLMSetDataf(d.kill_3D_rain, rain_disabled ? 1.0f : 0.0f);
                    }
                }
                ImGui::EndTabItem();
            }

            // --- Tab 2: Color & Lighting ---
            if (ImGui::BeginTabItem("Color & Lights")) {
                ImGui::Spacing();
                UiSliderFloat("Ozone Scattering Red",    d.ozone_r,               0.0f,  5.0f,  2.427f, "%.2f", 0.01f);
                UiSliderFloat("Ozone Scattering Green",  d.ozone_g,               0.0f,  5.0f,  1.508f, "%.2f", 0.01f);
                UiSliderFloat("Ozone Scattering Blue",   d.ozone_b,               0.0f,  5.0f,  0.105f, "%.2f", 0.01f);
                UiSliderFloat("Autoexposure Gain",       d.autoexposure_gain_lo,  0.0f,  1.0f,  0.500f, "%.2f", 0.01f);
                UiSliderFloat("Far Lights Boost",        d.lights_dist_exp1,     -2.0f, -1.0f, -1.750f, "%.2f", 0.01f);
                UiSliderFloat("Night Cities Brightness", d.terrain_far_lit_ratio, 0.1f, 10.0f,  0.150f, "%.2f", 0.10f);
                UiSliderFloat("Brightness Gain",         d.brightness_gain,       0.0f,  2.0f,  1.000f, "%.2f", 0.01f);
                UiSliderFloat("Saturation Gain",         d.saturation_gain,       0.0f,  2.0f,  1.000f, "%.2f", 0.01f);
                ImGui::EndTabItem();
            }
            // --- Tab 3: Sound Volume Mixer (Rotary Knobs + Level Bars) ---
            if (ImGui::BeginTabItem("Sound Volume")) {
                ImGui::Spacing();

                auto audio_channel = [](const char* id, const char* label, XPLMDataRef ref, float bar_w) {
                    if (!ref) return;
                    float val = XPLMGetDataf(ref);

                    std::string knob_id = std::string("##knob_") + id;
                    if (ImGui::KnobEx(knob_id.c_str(), &val, 0.0f, 1.0f, 1.0f, "", 24.0f, 0.02f, false, 0.0f, ImGuiKnobFlags_ShowTicks)) {
                        XPLMSetDataf(ref, val);
                    }
                    ImGui::TimedTooltip::Text("%s: scroll the mouse wheel or drag (double-click to reset to 100%%)", label);

                    ImGui::SameLine(0.0f, 10.0f);
                    ImGui::BeginGroup();
                    ImGui::TextUnformatted(label);
                    ImGui::PushStyleColor(ImGuiCol_PlotHistogram, 0xFF38B828);
                    char overlay[32];
                    std::snprintf(overlay, sizeof(overlay), "%.0f%%", val * 100.0f);
                    ImGui::ProgressBar(val, ImVec2(bar_w, 16.0f), overlay);
                    ImGui::PopStyleColor();
                    ImGui::EndGroup();

                    ImGui::Dummy(ImVec2(0.0f, 8.0f));
                };

                const float col_w = 196.0f;

                // Left column
                ImGui::BeginGroup();
                audio_channel("master",   "Master Volume",     d.masterVolume,   col_w);
                audio_channel("exterior", "Aircraft Exterior", d.exteriorVolume, col_w);
                audio_channel("interior", "Aircraft Interior", d.interiorVolume, col_w);
                audio_channel("enviro",   "Environmental",     d.enviroVolume,   col_w);
                ImGui::EndGroup();

                // Right column
                ImGui::SameLine(275.0f);
                ImGui::BeginGroup();
                audio_channel("pilot",    "Pilot",             d.pilotVolume,    col_w);
                audio_channel("copilot",  "Copilot",           d.copilotVolume,  col_w);
                audio_channel("radio",    "Radios",            d.radioVolume,    col_w);
                audio_channel("ui",       "User Interface",    d.uiVolume,       col_w);
                ImGui::EndGroup();

                ImGui::EndTabItem();
            }

            // --- Tab 4: Miscellaneous Settings ---
            if (ImGui::BeginTabItem("Misc Settings")) {
                ImGui::Spacing();

                static const char* const apt_labels[] = { "AUTO", "ON", "OFF" };
                static const char* const apt_tips[]   = {
                    "Automatic airport lighting control (default)",
                    "Switch on airport lights",
                    "Switch off airport lights and PAPI/VASI"
                };

                ImGui::TextUnformatted("Airport Lights:");
                ImGui::SameLine(115.0f);
                ImGui::SetNextItemWidth(75.0f);
                ImGui::SelectPulldown("##AptLights", &g_ambi.airport_lights, apt_labels, 3, apt_tips, 75.0f);

                static const char* const stat_labels[] = { "OFF", "LOW", "MID", "HI" };
                if (d.static_plane_density) {
                    int stat_idx = static_cast<int>(XPLMGetDataf(d.static_plane_density));
                    ImGui::SameLine(210.0f);
                    ImGui::TextUnformatted("Static Aircrafts:");
                    ImGui::SameLine(330.0f);
                    ImGui::SetNextItemWidth(75.0f);
                    if (ImGui::SelectPulldown("##StaticPlanes", &stat_idx, stat_labels, 4, nullptr, 75.0f)) {
                        XPLMSetDataf(d.static_plane_density, static_cast<float>(stat_idx));
                    }
                }

                ImGui::Spacing();

                UiSliderFloat("Airport Lights Level", d.airport_light_level, 0.1f,  2.0f, 1.00f, "%.1f", 0.10f, false);
                UiSliderFloat("Bloom Effect",         d.bloom_exponent,      0.2f,  2.0f, 1.51f, "%.2f", 0.01f, true);
                UiSliderFloat("LOD Bias",             d.reno_LOD_bias_rat,   0.3f, 10.0f, 1.50f, "%.1f", 0.10f, false);

                if (d.cars_lod) {
                    float lod_km = XPLMGetDataf(d.cars_lod) / 1000.0f;
                    if (ImGui::SliderWithReset("Road Traffic Visibility (km)", &lod_km, 30.0f, 1.0f, 35.0f, "%.0f km", 0, 1.0f)) {
                        XPLMSetDataf(d.cars_lod, lod_km * 1000.0f);
                        g_ambi.settings_saved = false;
                    }
                }

                ImGui::Spacing();
                bool trf_on = (g_ambi.road_trf == 1);
                if (ImGui::ToggleButton("Road Traffic", &trf_on)) {
                    g_ambi.road_trf = trf_on ? 1 : 0;
                    g_ambi.settings_saved = false;
                }

                ImGui::EndTabItem();
            }

            ImGui::EndTabBar();
        }

        // --- Persistent Real Time Toggle (Top-Right of Tab Bar) ---
        ImGui::SetCursorPosY(tabs_y);
        ImGui::SetCursorPosX(438.0f);
        if (d.use_system_time) {
            bool sys_time = (XPLMGetDatai(d.use_system_time) == 1);
            if (ImGui::ToggleButton("Real Time", &sys_time)) {
                XPLMSetDatai(d.use_system_time, sys_time ? 1 : 0);
            }
            ImGui::TimedTooltip::Text("Use Real System Time");
        }

        // --- Bottom Action Bar (Centered Preset Buttons) ---
        ImGui::SetCursorPosY(395.0f);
        ImGui::Separator();
        ImGui::Spacing();

        const float btn_w   = 162.0f;
        const float btn_h   = 30.0f;
        const float spacing = 10.0f;
        const float total_w = (btn_w * 3.0f) + (spacing * 2.0f);
        const float avail_w = ImGui::GetContentRegionAvail().x;
        const float start_x = ImGui::GetCursorPosX() + std::floor((avail_w - total_w) / 2.0f);

        ImGui::SetCursorPosX(start_x);

        // Highlight SAVE SETTINGS button in red when unsaved changes exist
        bool was_unsaved = !g_ambi.settings_saved;
        if (was_unsaved) {
            ImGui::PushStyleColor(ImGuiCol_Button, 0xFF2222AA);
            ImGui::PushStyleColor(ImGuiCol_ButtonHovered, 0xFF3333CC);
        }
        if (ImGui::Button("SAVE SETTINGS", ImVec2(btn_w, btn_h))) {
            SaveSettings();
        }
        if (was_unsaved) {
            ImGui::PopStyleColor(2);
        }

        ImGui::SameLine(0.0f, spacing);
        if (ImGui::Button("RELOAD SETTINGS", ImVec2(btn_w, btn_h))) {
            InitSettings();
            LoadSettings();
        }

        ImGui::SameLine(0.0f, spacing);
        if (ImGui::Button("DEFAULT SETTINGS", ImVec2(btn_w, btn_h))) {
            DefaultSettings();
        }
    }
};

static AmbiX12Window* g_window = nullptr;

// Creates (centered on screen) or toggles visibility of the main window
static void ToggleWindow() {
    if (!g_window) {
        int screen_w = 1920, screen_h = 1080;
        XPLMGetScreenSize(&screen_w, &screen_h);
        int left = (screen_w - 540) / 2;
        int top  = (screen_h + 445) / 2;
        g_window = new AmbiX12Window(left, top, left + 540, top - 445);
    }
    g_window->SetVisible(!g_window->GetVisible());
}

// Custom X-Plane command callback ("DedYulya/AmbiX12/popup")
static int CommandHandler(XPLMCommandRef, XPLMCommandPhase inPhase, void*) {
    if (inPhase == xplm_CommandBegin) ToggleWindow();
    return 0;
}

// Top-level Plugins menu callback
static void MenuHandler(void*, void*) {
    ToggleWindow();
}

// Per-frame flight loop callback for initialization and real-time updates
static float FlightLoopCallback(float, float, int, void*) {
    if (!g_initialized) {
        FindAllDataRefs();
        InitSettings();
        LoadSettings();
        g_initialized = true;
        return -1.0f;
    }

    UpdateAirportLights();
    UpdateDynamicStarGain();
    UpdateRoadTraffic();

    return -1.0f; // Run every simulator frame
}

// --- X-Plane SDK Plugin Entry Points ---

PLUGIN_API int XPluginStart(char* outName, char* outSig, char* outDesc) {
    std::strcpy(outName, "AmbiX12");
    std::strcpy(outSig,  "DedYulya.AmbiX12.native");
    std::strcpy(outDesc, "AmbiX12 Environment & Sound Control for X-Plane 12.4.5+");

    // Resolve plugin root directory to store AmbiX12_settings.cfg
    char plugin_path[512] = {0};
    XPLMGetPluginInfo(XPLMGetMyID(), nullptr, plugin_path, nullptr, nullptr);
    std::string path_str(plugin_path);
    size_t pos = path_str.find_last_of("/\\");
    if (pos != std::string::npos) {
        path_str = path_str.substr(0, pos);
        pos = path_str.find_last_of("/\\");
        if (pos != std::string::npos) {
            path_str = path_str.substr(0, pos + 1);
        }
    }
    g_ambi.config_path = path_str + "AmbiX12_settings.cfg";

    // Register toggle command and menu item
    g_toggle_cmd = XPLMCreateCommand("DedYulya/AmbiX12/popup", "Toggle AmbiX12 Settings Window");
    XPLMRegisterCommandHandler(g_toggle_cmd, CommandHandler, 1, nullptr);

    g_menu_container_idx = XPLMAppendMenuItem(XPLMFindPluginsMenu(), "AmbiX12", nullptr, 0);
    g_menu_id = XPLMCreateMenu("AmbiX12", XPLMFindPluginsMenu(), g_menu_container_idx, MenuHandler, nullptr);
    XPLMAppendMenuItem(g_menu_id, "Open Settings", nullptr, 0);

    // Schedule flight loop callback 1 second after startup so private DataRefs are ready
    XPLMRegisterFlightLoopCallback(FlightLoopCallback, 1.0f, nullptr);

    return 1;
}

PLUGIN_API void XPluginStop(void) {
    XPLMUnregisterFlightLoopCallback(FlightLoopCallback, nullptr);
    XPLMUnregisterCommandHandler(g_toggle_cmd, CommandHandler, 1, nullptr);
    if (g_window) {
        delete g_window;
        g_window = nullptr;
    }
}

PLUGIN_API int XPluginEnable(void) { return 1; }
PLUGIN_API void XPluginDisable(void) {}
PLUGIN_API void XPluginReceiveMessage(XPLMPluginID, int, void*) {}