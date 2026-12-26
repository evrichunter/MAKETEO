// MAKETEO - factory presets: overrides on top of the parameter defaults.
// Calibrated for a voice around -20 dBFS RMS after CALIBRAR MIC. Session parameters (key, scale, voice type, mic level, gate) are
// never part of a preset, see isSessionParam().
#pragma once
namespace mk
{
struct PresetValue { const char* id; float value; };
struct FactoryPreset { const char* name; const PresetValue* values; int count; };
// DEFAULT
inline const PresetValue kPreset0[] = {
    { "eq1_freq", 85.0f }, { "eq3_gain", -1.5f }, { "eq3_freq", 320.0f }, { "eq5_gain", 1.0f }, { "eq5_freq", 3200.0f },
    { "mg_air", 2.5f }, { "mg_airf", 3.0f },
    { "la_gain", 3.0f },
    { "rvb_on", 1.0f }, { "rvb_mix", 0.16f }, { "rvb_lc", 220.0f }, { "rvb_hc", 9000.0f }, { "rvb_decay", 1.4f },
};
// CLEAN MODERN VOCAL
inline const PresetValue kPreset1[] = {
    { "at_retune", 35.0f }, { "at_human", 0.4f },
    { "hw_drive", 0.15f }, { "hw_sat", 0.2f },
    { "u47_amt", 0.5f },
    { "rv_amt", 0.4f },
    { "eq1_freq", 95.0f }, { "eq3_freq", 300.0f }, { "eq3_gain", -2.5f }, { "eq3_q", 1.1f }, { "eq5_freq", 3500.0f }, { "eq5_gain", 1.5f }, { "eq7_freq", 11000.0f }, { "eq7_gain", 1.5f },
    { "fet_in", 6.0f }, { "fet_color", 0.2f },
    { "la_pr", 0.35f }, { "la_gain", 4.4f },
    { "mg_air", 3.5f }, { "mg_airf", 3.0f },
    { "dh_range", 5.0f },
    { "rvb_on", 1.0f }, { "rvb_algo", 1.0f }, { "rvb_mix", 0.18f }, { "rvb_decay", 1.5f }, { "rvb_pre", 28.0f }, { "rvb_lc", 250.0f }, { "rvb_hc", 10000.0f },
    { "dly_on", 1.0f }, { "dly_mix", 0.12f }, { "dly_div", 1.0f }, { "dly_fb", 0.2f }, { "dly_hp", 350.0f }, { "dly_lp", 4500.0f },
    { "br_on", 1.0f }, { "br_mix", 0.25f },
};
// URBAN TRAP
inline const PresetValue kPreset2[] = {
    { "at_mode", 1.0f }, { "at_retune", 0.0f },
    { "hw_drive", 0.35f },
    { "u47_prox", 0.35f },
    { "rv_amt", 0.5f },
    { "eq1_freq", 110.0f }, { "eq2_type", 0.0f }, { "eq2_freq", 180.0f }, { "eq2_gain", 1.0f }, { "eq3_freq", 380.0f }, { "eq3_gain", -3.0f }, { "eq3_q", 1.2f }, { "eq5_freq", 4000.0f }, { "eq5_gain", 2.0f },
    { "fet_in", 9.0f }, { "fet_ratio", 1.0f }, { "fet_att", 0.45f }, { "fet_rel", 0.9f }, { "fet_color", 0.45f }, { "fet_out", -1.5f },
    { "la_pr", 0.4f }, { "la_gain", 5.1f },
    { "mg_air", 4.0f }, { "mg_airf", 3.0f },
    { "dh_range", 7.0f },
    { "dl_range", 4.0f },
    { "rvb_on", 1.0f }, { "rvb_algo", 2.0f }, { "rvb_hishelf", -10.0f }, { "rvb_hifreq", 3500.0f }, { "rvb_mix", 0.2f }, { "rvb_decay", 2.0f }, { "rvb_pre", 40.0f }, { "rvb_lc", 300.0f }, { "rvb_hc", 7000.0f },
    { "dly_on", 1.0f }, { "dly_mix", 0.2f }, { "dly_div", 1.0f }, { "dly_fb", 0.3f }, { "dly_hp", 400.0f }, { "dly_lp", 3500.0f },
    { "ny_on", 1.0f }, { "ny_mix", 0.3f },
    { "br_on", 1.0f }, { "br_mix", 0.35f },
    { "dbl_on", 1.0f }, { "dbl_mix", 0.3f },
    { "tb_on", 1.0f }, { "tb_mix", 0.3f },
};
// DARK R&B
inline const PresetValue kPreset3[] = {
    { "at_retune", 30.0f }, { "at_human", 0.35f }, { "at_vib", 0.9f },
    { "u47_prox", 0.5f }, { "u47_body", 0.5f }, { "u47_pres", 0.15f },
    { "hw_drive", 0.3f }, { "hw_sat", 0.5f },
    { "rv_shim", 0.15f }, { "rv_thick", 0.5f },
    { "eq1_freq", 75.0f }, { "eq2_freq", 170.0f }, { "eq2_gain", 1.5f }, { "eq3_freq", 420.0f }, { "eq3_gain", -2.0f }, { "eq7_freq", 9000.0f }, { "eq7_gain", -1.5f },
    { "fet_in", 5.0f },
    { "la_pr", 0.45f }, { "la_gain", 4.0f },
    { "mg_air", 1.5f }, { "mg_airf", 3.0f },
    { "rvb_on", 1.0f }, { "rvb_algo", 2.0f }, { "rvb_era", 0.0f }, { "rvb_mix", 0.32f }, { "rvb_decay", 3.2f }, { "rvb_pre", 45.0f }, { "rvb_lc", 220.0f }, { "rvb_hc", 6000.0f }, { "rvb_mod", 0.5f },
    { "dly_on", 1.0f }, { "dly_mix", 0.2f }, { "dly_div", 5.0f }, { "dly_fb", 0.4f }, { "dly_hp", 300.0f }, { "dly_lp", 2800.0f },
    { "dbl_on", 1.0f }, { "dbl_mix", 0.2f },
    { "tb_on", 1.0f }, { "tb_mix", 0.35f }, { "tb_warm", 0.7f }, { "tb_tone", -0.2f },
};
// MELODIC RAP
inline const PresetValue kPreset4[] = {
    { "at_retune", 8.0f }, { "at_human", 0.1f }, { "at_vib", 0.3f },
    { "hw_drive", 0.3f },
    { "eq1_freq", 100.0f }, { "eq3_freq", 350.0f }, { "eq3_gain", -2.5f }, { "eq5_freq", 3600.0f }, { "eq5_gain", 2.0f },
    { "fet_in", 8.0f }, { "fet_ratio", 1.0f }, { "fet_rel", 0.85f }, { "fet_color", 0.35f }, { "fet_out", -1.0f },
    { "la_pr", 0.38f }, { "la_gain", 4.7f },
    { "mg_air", 3.5f }, { "mg_airf", 3.0f },
    { "dh_range", 6.0f },
    { "rvb_on", 1.0f }, { "rvb_algo", 1.0f }, { "rvb_mix", 0.18f }, { "rvb_decay", 1.7f }, { "rvb_pre", 30.0f }, { "rvb_lc", 280.0f }, { "rvb_hc", 8000.0f },
    { "dly_on", 1.0f }, { "dly_mix", 0.2f }, { "dly_div", 4.0f }, { "dly_fb", 0.28f }, { "dly_hp", 350.0f }, { "dly_lp", 4000.0f },
    { "ny_on", 1.0f }, { "ny_mix", 0.22f },
    { "br_on", 1.0f }, { "br_mix", 0.3f },
    { "dbl_on", 1.0f }, { "dbl_mix", 0.28f },
};
// ARGENTINE CUMBIA
inline const PresetValue kPreset5[] = {
    { "at_retune", 5.0f }, { "at_human", 0.05f }, { "at_vib", 0.5f },
    { "u47_pres", 0.45f },
    { "hw_drive", 0.35f },
    { "eq1_freq", 120.0f }, { "eq3_freq", 400.0f }, { "eq3_gain", -2.5f }, { "eq5_freq", 3000.0f }, { "eq5_gain", 2.5f }, { "eq7_freq", 9000.0f }, { "eq7_gain", 1.5f },
    { "fet_in", 9.0f }, { "fet_ratio", 1.0f }, { "fet_out", -1.5f }, { "fet_rel", 0.85f },
    { "la_pr", 0.38f }, { "la_gain", 5.8f },
    { "ssl_hmf_freq", 2800.0f }, { "ssl_hmf_gain", 1.0f },
    { "mg_air", 3.0f }, { "mg_airf", 3.0f },
    { "dh_range", 6.0f },
    { "rvb_on", 1.0f }, { "rvb_algo", 1.0f }, { "rvb_mix", 0.24f }, { "rvb_decay", 1.6f }, { "rvb_pre", 20.0f }, { "rvb_lc", 300.0f }, { "rvb_hc", 9000.0f },
    { "dly_on", 1.0f }, { "dly_mix", 0.24f }, { "dly_div", 4.0f }, { "dly_fb", 0.38f }, { "dly_hp", 300.0f }, { "dly_lp", 4500.0f },
    { "dbl_on", 1.0f }, { "dbl_mix", 0.25f },
    { "br_on", 1.0f }, { "br_mix", 0.3f },
    { "tb_on", 1.0f }, { "tb_mix", 0.2f },
};
// POP VOCAL
inline const PresetValue kPreset6[] = {
    { "at_retune", 18.0f }, { "at_human", 0.3f }, { "at_vib", 0.6f },
    { "hw_drive", 0.2f },
    { "u47_amt", 0.6f },
    { "eq1_freq", 110.0f }, { "eq3_freq", 320.0f }, { "eq3_gain", -2.5f }, { "eq5_freq", 4000.0f }, { "eq5_gain", 1.5f }, { "eq7_freq", 12000.0f }, { "eq7_gain", 2.0f },
    { "fet_in", 7.0f }, { "fet_rel", 0.85f },
    { "la_pr", 0.36f }, { "la_gain", 4.2f },
    { "mg_air", 4.5f }, { "mg_airf", 3.0f },
    { "dh_range", 7.0f },
    { "rvb_on", 1.0f }, { "rvb_algo", 1.0f }, { "rvb_era", 2.0f }, { "rvb_hishelf", -4.0f }, { "rvb_mix", 0.24f }, { "rvb_decay", 1.9f }, { "rvb_pre", 35.0f }, { "rvb_lc", 300.0f }, { "rvb_hc", 12000.0f },
    { "dly_on", 1.0f }, { "dly_mix", 0.15f }, { "dly_div", 1.0f }, { "dly_fb", 0.25f }, { "dly_hp", 400.0f }, { "dly_lp", 5000.0f },
    { "ny_on", 1.0f }, { "ny_mix", 0.2f },
    { "br_on", 1.0f }, { "br_mix", 0.35f },
    { "dbl_on", 1.0f }, { "dbl_mix", 0.3f },
};
// HARD AUTOTUNE
inline const PresetValue kPreset7[] = {
    { "at_mode", 1.0f }, { "at_retune", 0.0f },
    { "hw_drive", 0.25f },
    { "u47_amt", 0.5f },
    { "eq1_freq", 110.0f }, { "eq3_freq", 350.0f }, { "eq3_gain", -2.5f }, { "eq5_freq", 3800.0f }, { "eq5_gain", 2.0f },
    { "fet_in", 10.0f }, { "fet_ratio", 1.0f }, { "fet_out", -2.0f }, { "fet_rel", 0.9f },
    { "la_pr", 0.4f }, { "la_gain", 5.9f },
    { "mg_air", 4.0f }, { "mg_airf", 3.0f },
    { "dh_range", 7.0f },
    { "rvb_on", 1.0f }, { "rvb_algo", 1.0f }, { "rvb_mix", 0.2f }, { "rvb_decay", 1.8f }, { "rvb_lc", 300.0f },
    { "dly_on", 1.0f }, { "dly_mix", 0.2f }, { "dly_div", 4.0f }, { "dly_hp", 350.0f }, { "dly_lp", 5000.0f },
    { "br_on", 1.0f }, { "br_mix", 0.35f },
    { "dbl_on", 1.0f }, { "dbl_mix", 0.25f },
};
// NATURAL VOCAL
inline const PresetValue kPreset8[] = {
    { "at_retune", 90.0f }, { "at_human", 0.6f }, { "at_flex", 0.4f }, { "at_vib", 1.0f },
    { "rd_range", 6.0f }, { "rd_speed", 350.0f },
    { "hw_drive", 0.1f }, { "hw_sat", 0.2f },
    { "u47_amt", 0.5f },
    { "rv_amt", 0.3f },
    { "eq1_freq", 80.0f }, { "eq3_freq", 300.0f }, { "eq3_gain", -1.5f },
    { "fet_in", 3.0f }, { "fet_color", 0.1f },
    { "la_pr", 0.32f }, { "la_gain", 5.1f }, { "la_color", 0.2f },
    { "mg_air", 1.5f }, { "mg_airf", 3.0f },
    { "dh_range", 4.0f },
    { "dl_range", 3.0f },
    { "rvb_on", 1.0f }, { "rvb_algo", 0.0f }, { "rvb_mix", 0.18f }, { "rvb_decay", 0.9f }, { "rvb_lc", 200.0f },
};
// BRIGHT LEAD
inline const PresetValue kPreset9[] = {
    { "at_retune", 20.0f },
    { "u47_pres", 0.5f },
    { "rv_shim", 0.4f },
    { "eq1_freq", 120.0f }, { "eq3_freq", 350.0f }, { "eq3_gain", -3.0f }, { "eq5_freq", 4500.0f }, { "eq5_gain", 2.0f }, { "eq7_freq", 10000.0f }, { "eq7_gain", 2.0f },
    { "ssl_hf_gain", 1.5f },
    { "fet_in", 8.0f }, { "fet_ratio", 1.0f }, { "fet_out", -1.0f }, { "fet_rel", 0.85f },
    { "la_pr", 0.36f }, { "la_gain", 5.6f },
    { "mg_air", 5.0f }, { "mg_airf", 3.0f },
    { "dh_range", 8.0f }, { "dh_sens", 0.6f },
    { "dl_range", 6.0f },
    { "rvb_on", 1.0f }, { "rvb_algo", 1.0f }, { "rvb_era", 2.0f }, { "rvb_hishelf", -4.0f }, { "rvb_mix", 0.2f }, { "rvb_decay", 1.7f }, { "rvb_lc", 350.0f },
    { "dly_on", 1.0f }, { "dly_mix", 0.15f }, { "dly_div", 1.0f }, { "dly_hp", 400.0f },
    { "br_on", 1.0f }, { "br_mix", 0.5f }, { "br_drive", 0.5f }, { "br_hiair", 0.6f },
    { "dbl_on", 1.0f }, { "dbl_mix", 0.25f },
    { "ny_on", 1.0f }, { "ny_mix", 0.2f },
};
// WARM VOCAL
inline const PresetValue kPreset10[] = {
    { "at_retune", 45.0f }, { "at_human", 0.5f }, { "at_vib", 0.9f },
    { "u47_prox", 0.5f }, { "u47_body", 0.5f }, { "u47_pres", 0.15f },
    { "hw_drive", 0.3f }, { "hw_sat", 0.6f },
    { "rv_shim", 0.1f }, { "rv_thick", 0.5f },
    { "eq1_freq", 70.0f }, { "eq2_freq", 180.0f }, { "eq2_gain", 1.0f }, { "eq3_freq", 450.0f }, { "eq3_gain", -1.5f }, { "eq7_freq", 10000.0f }, { "eq7_gain", -1.0f },
    { "fet_in", 4.0f },
    { "la_pr", 0.42f }, { "la_gain", 4.5f }, { "la_color", 0.5f },
    { "ssl_lf_gain", 1.0f },
    { "mg_air", 1.5f }, { "mg_airf", 3.0f },
    { "rvb_on", 1.0f }, { "rvb_algo", 3.0f }, { "rvb_era", 0.0f }, { "rvb_mix", 0.2f }, { "rvb_decay", 1.5f }, { "rvb_lc", 180.0f }, { "rvb_hc", 7000.0f },
    { "tb_on", 1.0f }, { "tb_mix", 0.4f }, { "tb_warm", 0.7f },
};
inline const FactoryPreset* factoryPresets (int& n)
{
    #define MK_P(name, a) { name, a, (int) (sizeof (a) / sizeof (PresetValue)) }
    static const FactoryPreset p[] = {
        MK_P ("DEFAULT", kPreset0),
        MK_P ("CLEAN MODERN VOCAL", kPreset1),
        MK_P ("URBAN TRAP", kPreset2),
        MK_P ("DARK R&B", kPreset3),
        MK_P ("MELODIC RAP", kPreset4),
        MK_P ("ARGENTINE CUMBIA", kPreset5),
        MK_P ("POP VOCAL", kPreset6),
        MK_P ("HARD AUTOTUNE", kPreset7),
        MK_P ("NATURAL VOCAL", kPreset8),
        MK_P ("BRIGHT LEAD", kPreset9),
        MK_P ("WARM VOCAL", kPreset10) };
    #undef MK_P
    n = (int) (sizeof (p) / sizeof (p[0]));
    return p;
}
} // namespace mk
