// MAKETEO - parameter table: the single source of truth for DSP, host parameters, GUI and docs (hand-edited).
// IDs are permanent: never rename or reuse one, DAW projects and user presets depend on them.
#pragma once
namespace mk
{
enum Group { G_IO, G_AT, G_RD, G_HW, G_U47, G_RV, G_EQ, G_DH, G_DL, G_FET, G_LA, G_SSL, G_MG, G_RVB, G_DLY, G_NY, G_BR, G_DBL, G_TB, G_COUNT };
enum ParamKind { K_FLOAT, K_BOOL, K_CHOICE };
enum Mapping { M_LIN, M_LOG };
struct ParamSpec
{
    const char* id; const char* label; ParamKind kind; float lo, hi, def; Mapping map; const char* unit;
    Group group; bool primary; const char* choices;
};
#define MK_PARAMS(F_, B_, C_) \
    F_(IN_TRIM,"in_trim","Input",-24.0f,24.0f,0.0f,M_LIN,"dB",G_IO,1) \
    F_(OUT_TRIM,"out_trim","Output",-24.0f,24.0f,0.0f,M_LIN,"dB",G_IO,1) \
    C_(IN_MODE,"in_mode","Input Channel","Stereo|Left|Right|Sum",0,G_IO,1) \
    B_(GATE_ON,"gate_on","Gate",0,G_IO,1) \
    F_(GATE_THR,"gate_thr","Gate Threshold",-80.0f,-20.0f,-52.0f,M_LIN,"dB",G_IO,1) \
    B_(OUT_SAFE,"out_safe","Output Safety",1,G_IO,1) \
    B_(AT_BYP,"at_byp","Bypass",0,G_AT,1) \
    C_(AT_KEY,"at_key","Key","C|C#|D|D#|E|F|F#|G|G#|A|A#|B",0,G_AT,1) \
    C_(AT_SCALE,"at_scale","Scale","Chromatic|Major|Minor|Custom",0,G_AT,1) \
    C_(AT_MODE,"at_mode","Mode","Natural|Hard Tune",0,G_AT,1) \
    F_(AT_RETUNE,"at_retune","Retune Speed",0.0f,400.0f,25.0f,M_LIN,"ms",G_AT,1) \
    F_(AT_HUMAN,"at_human","Humanize",0.0f,1.0f,0.3f,M_LIN,"%",G_AT,1) \
    F_(AT_FLEX,"at_flex","Flex Tune",0.0f,1.0f,0.0f,M_LIN,"%",G_AT,1) \
    F_(AT_VIB,"at_vib","Natural Vibrato",0.0f,1.0f,0.7f,M_LIN,"%",G_AT,0) \
    B_(AT_FCORR,"at_fcorr","Formant Correction",0,G_AT,0) \
    F_(AT_FSHIFT,"at_fshift","Formant Shift",-12.0f,12.0f,0.0f,M_LIN,"st",G_AT,0) \
    F_(AT_TRANS,"at_trans","Transpose",-12.0f,12.0f,0.0f,M_LIN,"st",G_AT,0) \
    C_(AT_INPUT,"at_input","Input Type","Soprano|Alto / Tenor|Low Male|Auto",3,G_AT,0) \
    B_(AT_N0,"at_n0","Custom C",1,G_AT,0) \
    B_(AT_N1,"at_n1","Custom C#",0,G_AT,0) \
    B_(AT_N2,"at_n2","Custom D",1,G_AT,0) \
    B_(AT_N3,"at_n3","Custom D#",0,G_AT,0) \
    B_(AT_N4,"at_n4","Custom E",1,G_AT,0) \
    B_(AT_N5,"at_n5","Custom F",1,G_AT,0) \
    B_(AT_N6,"at_n6","Custom F#",0,G_AT,0) \
    B_(AT_N7,"at_n7","Custom G",1,G_AT,0) \
    B_(AT_N8,"at_n8","Custom G#",0,G_AT,0) \
    B_(AT_N9,"at_n9","Custom A",1,G_AT,0) \
    B_(AT_N10,"at_n10","Custom A#",0,G_AT,0) \
    B_(AT_N11,"at_n11","Custom B",1,G_AT,0) \
    B_(RD_BYP,"rd_byp","Bypass",0,G_RD,1) \
    F_(RD_TARGET,"rd_target","Target Level",-36.0f,-6.0f,-18.0f,M_LIN,"dB",G_RD,1) \
    F_(RD_SENS,"rd_sens","Sensitivity",0.0f,1.0f,0.5f,M_LIN,"%",G_RD,1) \
    F_(RD_SPEED,"rd_speed","Speed",20.0f,1000.0f,250.0f,M_LOG,"ms",G_RD,1) \
    F_(RD_RANGE,"rd_range","Range",0.0f,18.0f,9.0f,M_LIN,"dB",G_RD,1) \
    F_(RD_UP,"rd_up","Upward Gain",0.0f,12.0f,6.0f,M_LIN,"dB",G_RD,0) \
    F_(RD_DOWN,"rd_down","Downward Gain",0.0f,12.0f,6.0f,M_LIN,"dB",G_RD,0) \
    F_(RD_MAN,"rd_man","Manual Gain",-12.0f,12.0f,0.0f,M_LIN,"dB",G_RD,1) \
    B_(HW_BYP,"hw_byp","Bypass",0,G_HW,1) \
    F_(HW_IN,"hw_in","Input",-12.0f,12.0f,0.0f,M_LIN,"dB",G_HW,1) \
    F_(HW_DRIVE,"hw_drive","Drive",0.0f,1.0f,0.25f,M_LIN,"%",G_HW,1) \
    F_(HW_SAT,"hw_sat","Saturation",0.0f,1.0f,0.3f,M_LIN,"%",G_HW,1) \
    F_(HW_OUT,"hw_out","Output",-12.0f,12.0f,0.0f,M_LIN,"dB",G_HW,1) \
    B_(U47_BYP,"u47_byp","Bypass",0,G_U47,1) \
    F_(U47_PROX,"u47_prox","Proximity",0.0f,1.0f,0.3f,M_LIN,"%",G_U47,1) \
    F_(U47_BODY,"u47_body","Body",0.0f,1.0f,0.3f,M_LIN,"%",G_U47,1) \
    F_(U47_PRES,"u47_pres","Presence",0.0f,1.0f,0.3f,M_LIN,"%",G_U47,1) \
    F_(U47_COLOR,"u47_color","Color",0.0f,1.0f,0.3f,M_LIN,"%",G_U47,1) \
    F_(U47_AMT,"u47_amt","Intensity",0.0f,1.0f,1.0f,M_LIN,"%",G_U47,1) \
    B_(RV_BYP,"rv_byp","Bypass",0,G_RV,1) \
    F_(RV_SHIM,"rv_shim","Shimmer",0.0f,1.0f,0.3f,M_LIN,"%",G_RV,1) \
    F_(RV_THICK,"rv_thick","Thickness",0.0f,1.0f,0.3f,M_LIN,"%",G_RV,1) \
    F_(RV_AMT,"rv_amt","Intensity",0.0f,1.0f,0.7f,M_LIN,"%",G_RV,1) \
    B_(EQ_BYP,"eq_byp","Bypass",0,G_EQ,1) \
    B_(EQ1_ON,"eq1_on","Band 1 On",1,G_EQ,0) \
    C_(EQ1_TYPE,"eq1_type","Band 1 Type","Bell|Low Shelf|High Shelf|High Pass|Low Pass|Notch",3,G_EQ,0) \
    F_(EQ1_FREQ,"eq1_freq","Band 1 Freq",20.0f,20000.0f,80.0f,M_LOG,"Hz",G_EQ,0) \
    F_(EQ1_GAIN,"eq1_gain","Band 1 Gain",-24.0f,24.0f,0.0f,M_LIN,"dB",G_EQ,0) \
    F_(EQ1_Q,"eq1_q","Band 1 Q",0.1f,18.0f,0.71f,M_LOG,"",G_EQ,0) \
    B_(EQ2_ON,"eq2_on","Band 2 On",1,G_EQ,0) \
    C_(EQ2_TYPE,"eq2_type","Band 2 Type","Bell|Low Shelf|High Shelf|High Pass|Low Pass|Notch",1,G_EQ,0) \
    F_(EQ2_FREQ,"eq2_freq","Band 2 Freq",20.0f,20000.0f,200.0f,M_LOG,"Hz",G_EQ,0) \
    F_(EQ2_GAIN,"eq2_gain","Band 2 Gain",-24.0f,24.0f,0.0f,M_LIN,"dB",G_EQ,0) \
    F_(EQ2_Q,"eq2_q","Band 2 Q",0.1f,18.0f,1.0f,M_LOG,"",G_EQ,0) \
    B_(EQ3_ON,"eq3_on","Band 3 On",1,G_EQ,0) \
    C_(EQ3_TYPE,"eq3_type","Band 3 Type","Bell|Low Shelf|High Shelf|High Pass|Low Pass|Notch",0,G_EQ,0) \
    F_(EQ3_FREQ,"eq3_freq","Band 3 Freq",20.0f,20000.0f,450.0f,M_LOG,"Hz",G_EQ,0) \
    F_(EQ3_GAIN,"eq3_gain","Band 3 Gain",-24.0f,24.0f,0.0f,M_LIN,"dB",G_EQ,0) \
    F_(EQ3_Q,"eq3_q","Band 3 Q",0.1f,18.0f,1.0f,M_LOG,"",G_EQ,0) \
    B_(EQ4_ON,"eq4_on","Band 4 On",1,G_EQ,0) \
    C_(EQ4_TYPE,"eq4_type","Band 4 Type","Bell|Low Shelf|High Shelf|High Pass|Low Pass|Notch",0,G_EQ,0) \
    F_(EQ4_FREQ,"eq4_freq","Band 4 Freq",20.0f,20000.0f,1000.0f,M_LOG,"Hz",G_EQ,0) \
    F_(EQ4_GAIN,"eq4_gain","Band 4 Gain",-24.0f,24.0f,0.0f,M_LIN,"dB",G_EQ,0) \
    F_(EQ4_Q,"eq4_q","Band 4 Q",0.1f,18.0f,1.0f,M_LOG,"",G_EQ,0) \
    B_(EQ5_ON,"eq5_on","Band 5 On",1,G_EQ,0) \
    C_(EQ5_TYPE,"eq5_type","Band 5 Type","Bell|Low Shelf|High Shelf|High Pass|Low Pass|Notch",0,G_EQ,0) \
    F_(EQ5_FREQ,"eq5_freq","Band 5 Freq",20.0f,20000.0f,3000.0f,M_LOG,"Hz",G_EQ,0) \
    F_(EQ5_GAIN,"eq5_gain","Band 5 Gain",-24.0f,24.0f,0.0f,M_LIN,"dB",G_EQ,0) \
    F_(EQ5_Q,"eq5_q","Band 5 Q",0.1f,18.0f,1.0f,M_LOG,"",G_EQ,0) \
    B_(EQ6_ON,"eq6_on","Band 6 On",1,G_EQ,0) \
    C_(EQ6_TYPE,"eq6_type","Band 6 Type","Bell|Low Shelf|High Shelf|High Pass|Low Pass|Notch",0,G_EQ,0) \
    F_(EQ6_FREQ,"eq6_freq","Band 6 Freq",20.0f,20000.0f,6000.0f,M_LOG,"Hz",G_EQ,0) \
    F_(EQ6_GAIN,"eq6_gain","Band 6 Gain",-24.0f,24.0f,0.0f,M_LIN,"dB",G_EQ,0) \
    F_(EQ6_Q,"eq6_q","Band 6 Q",0.1f,18.0f,1.0f,M_LOG,"",G_EQ,0) \
    B_(EQ7_ON,"eq7_on","Band 7 On",1,G_EQ,0) \
    C_(EQ7_TYPE,"eq7_type","Band 7 Type","Bell|Low Shelf|High Shelf|High Pass|Low Pass|Notch",2,G_EQ,0) \
    F_(EQ7_FREQ,"eq7_freq","Band 7 Freq",20.0f,20000.0f,10000.0f,M_LOG,"Hz",G_EQ,0) \
    F_(EQ7_GAIN,"eq7_gain","Band 7 Gain",-24.0f,24.0f,0.0f,M_LIN,"dB",G_EQ,0) \
    F_(EQ7_Q,"eq7_q","Band 7 Q",0.1f,18.0f,1.0f,M_LOG,"",G_EQ,0) \
    B_(EQ8_ON,"eq8_on","Band 8 On",0,G_EQ,0) \
    C_(EQ8_TYPE,"eq8_type","Band 8 Type","Bell|Low Shelf|High Shelf|High Pass|Low Pass|Notch",4,G_EQ,0) \
    F_(EQ8_FREQ,"eq8_freq","Band 8 Freq",20.0f,20000.0f,18000.0f,M_LOG,"Hz",G_EQ,0) \
    F_(EQ8_GAIN,"eq8_gain","Band 8 Gain",-24.0f,24.0f,0.0f,M_LIN,"dB",G_EQ,0) \
    F_(EQ8_Q,"eq8_q","Band 8 Q",0.1f,18.0f,0.71f,M_LOG,"",G_EQ,0) \
    B_(DH_BYP,"dh_byp","Bypass",0,G_DH,1) \
    F_(DH_FREQ,"dh_freq","Frequency",3000.0f,12000.0f,7000.0f,M_LOG,"Hz",G_DH,1) \
    F_(DH_THR,"dh_thr","Threshold",-60.0f,0.0f,-32.0f,M_LIN,"dB",G_DH,1) \
    F_(DH_RANGE,"dh_range","Range",0.0f,12.0f,5.0f,M_LIN,"dB",G_DH,1) \
    F_(DH_SENS,"dh_sens","Sensitivity",0.0f,1.0f,0.5f,M_LIN,"%",G_DH,1) \
    F_(DH_ATT,"dh_att","Attack",0.1f,20.0f,1.0f,M_LOG,"ms",G_DH,0) \
    F_(DH_REL,"dh_rel","Release",10.0f,400.0f,60.0f,M_LOG,"ms",G_DH,0) \
    B_(DH_LISTEN,"dh_listen","Listen",0,G_DH,1) \
    B_(DL_BYP,"dl_byp","Bypass",0,G_DL,1) \
    F_(DL_FREQ,"dl_freq","Frequency",1500.0f,7000.0f,3800.0f,M_LOG,"Hz",G_DL,1) \
    F_(DL_THR,"dl_thr","Threshold",-60.0f,0.0f,-32.0f,M_LIN,"dB",G_DL,1) \
    F_(DL_RANGE,"dl_range","Range",0.0f,12.0f,5.0f,M_LIN,"dB",G_DL,1) \
    F_(DL_SENS,"dl_sens","Sensitivity",0.0f,1.0f,0.5f,M_LIN,"%",G_DL,1) \
    F_(DL_ATT,"dl_att","Attack",0.1f,20.0f,1.0f,M_LOG,"ms",G_DL,0) \
    F_(DL_REL,"dl_rel","Release",10.0f,400.0f,60.0f,M_LOG,"ms",G_DL,0) \
    B_(DL_LISTEN,"dl_listen","Listen",0,G_DL,1) \
    B_(FET_BYP,"fet_byp","Bypass",0,G_FET,1) \
    F_(FET_IN,"fet_in","Input",0.0f,36.0f,6.0f,M_LIN,"dB",G_FET,1) \
    F_(FET_OUT,"fet_out","Output",-24.0f,12.0f,0.0f,M_LIN,"dB",G_FET,1) \
    F_(FET_ATT,"fet_att","Attack",0.0f,1.0f,0.35f,M_LIN,"",G_FET,1) \
    F_(FET_REL,"fet_rel","Release",0.0f,1.0f,0.8f,M_LIN,"",G_FET,1) \
    C_(FET_RATIO,"fet_ratio","Ratio","4:1|8:1|12:1|20:1",0,G_FET,1) \
    F_(FET_COLOR,"fet_color","Analog Color",0.0f,1.0f,0.3f,M_LIN,"%",G_FET,1) \
    B_(LA_BYP,"la_byp","Bypass",0,G_LA,1) \
    F_(LA_PR,"la_pr","Peak Reduction",0.0f,1.0f,0.35f,M_LIN,"%",G_LA,1) \
    F_(LA_GAIN,"la_gain","Gain",0.0f,30.0f,6.0f,M_LIN,"dB",G_LA,1) \
    C_(LA_MODE,"la_mode","Mode","Compress|Limit",0,G_LA,1) \
    F_(LA_COLOR,"la_color","Analog Color",0.0f,1.0f,0.3f,M_LIN,"%",G_LA,1) \
    B_(SSL_BYP,"ssl_byp","Bypass",0,G_SSL,1) \
    F_(SSL_HF_FREQ,"ssl_hf_freq","HF Freq",1500.0f,16000.0f,8000.0f,M_LOG,"Hz",G_SSL,1) \
    F_(SSL_HF_GAIN,"ssl_hf_gain","HF Gain",-15.0f,15.0f,0.0f,M_LIN,"dB",G_SSL,1) \
    B_(SSL_HF_BELL,"ssl_hf_bell","HF Bell",0,G_SSL,0) \
    F_(SSL_HMF_FREQ,"ssl_hmf_freq","HMF Freq",600.0f,7000.0f,3500.0f,M_LOG,"Hz",G_SSL,1) \
    F_(SSL_HMF_GAIN,"ssl_hmf_gain","HMF Gain",-15.0f,15.0f,0.0f,M_LIN,"dB",G_SSL,1) \
    F_(SSL_HMF_Q,"ssl_hmf_q","HMF Q",0.5f,2.5f,1.0f,M_LOG,"",G_SSL,0) \
    F_(SSL_LMF_FREQ,"ssl_lmf_freq","LMF Freq",200.0f,2500.0f,800.0f,M_LOG,"Hz",G_SSL,1) \
    F_(SSL_LMF_GAIN,"ssl_lmf_gain","LMF Gain",-15.0f,15.0f,0.0f,M_LIN,"dB",G_SSL,1) \
    F_(SSL_LMF_Q,"ssl_lmf_q","LMF Q",0.5f,2.5f,1.0f,M_LOG,"",G_SSL,0) \
    F_(SSL_LF_FREQ,"ssl_lf_freq","LF Freq",30.0f,450.0f,100.0f,M_LOG,"Hz",G_SSL,1) \
    F_(SSL_LF_GAIN,"ssl_lf_gain","LF Gain",-15.0f,15.0f,0.0f,M_LIN,"dB",G_SSL,1) \
    B_(SSL_LF_BELL,"ssl_lf_bell","LF Bell",0,G_SSL,0) \
    B_(SSL_HPF_ON,"ssl_hpf_on","High Pass On",0,G_SSL,0) \
    F_(SSL_HPF_FREQ,"ssl_hpf_freq","High Pass",16.0f,350.0f,60.0f,M_LOG,"Hz",G_SSL,0) \
    B_(SSL_LPF_ON,"ssl_lpf_on","Low Pass On",0,G_SSL,0) \
    F_(SSL_LPF_FREQ,"ssl_lpf_freq","Low Pass",3000.0f,22000.0f,18000.0f,M_LOG,"Hz",G_SSL,0) \
    B_(MG_BYP,"mg_byp","Bypass",0,G_MG,1) \
    F_(MG_SUB,"mg_sub","Sub",0.0f,10.0f,0.0f,M_LIN,"dB",G_MG,1) \
    F_(MG_40,"mg_40","40 Hz",-10.0f,10.0f,0.0f,M_LIN,"dB",G_MG,1) \
    F_(MG_160,"mg_160","160 Hz",-10.0f,10.0f,0.0f,M_LIN,"dB",G_MG,1) \
    F_(MG_650,"mg_650","650 Hz",-10.0f,10.0f,0.0f,M_LIN,"dB",G_MG,1) \
    F_(MG_2K5,"mg_2k5","2.5 kHz",-10.0f,10.0f,0.0f,M_LIN,"dB",G_MG,1) \
    F_(MG_5K,"mg_5k","5 kHz",-10.0f,10.0f,0.0f,M_LIN,"dB",G_MG,1) \
    F_(MG_AIR,"mg_air","Air Band",0.0f,10.0f,0.0f,M_LIN,"dB",G_MG,1) \
    C_(MG_AIRF,"mg_airf","Air Freq","2.5 kHz|5 kHz|10 kHz|20 kHz|40 kHz",2,G_MG,1) \
    F_(MG_OUT,"mg_out","Output",-12.0f,12.0f,0.0f,M_LIN,"dB",G_MG,1) \
    B_(RVB_ON,"rvb_on","On",0,G_RVB,1) \
    F_(RVB_MIX,"rvb_mix","Mix",0.0f,1.0f,0.25f,M_LIN,"%",G_RVB,1) \
    C_(RVB_ALGO,"rvb_algo","Mode","Room|Plate|Hall|Chamber|Bright Hall|Ambience|Sanctuary|Smooth Plate",1,G_RVB,1) \
    C_(RVB_ERA,"rvb_era","Color","1970s|1980s|Now",1,G_RVB,1) \
    F_(RVB_DECAY,"rvb_decay","Decay",0.2f,10.0f,1.8f,M_LOG,"s",G_RVB,1) \
    F_(RVB_PRE,"rvb_pre","Pre-Delay",0.0f,250.0f,20.0f,M_LIN,"ms",G_RVB,1) \
    F_(RVB_SIZE,"rvb_size","Size",0.5f,2.0f,1.0f,M_LOG,"x",G_RVB,0) \
    F_(RVB_ATTACK,"rvb_attack","Attack",0.0f,1.0f,0.2f,M_LIN,"%",G_RVB,0) \
    F_(RVB_HIFREQ,"rvb_hifreq","High Freq",1000.0f,16000.0f,5000.0f,M_LOG,"Hz",G_RVB,0) \
    F_(RVB_HISHELF,"rvb_hishelf","High Shelf",-24.0f,0.0f,-6.0f,M_LIN,"dB",G_RVB,0) \
    F_(RVB_BASSFREQ,"rvb_bassfreq","Bass Freq",100.0f,2000.0f,300.0f,M_LOG,"Hz",G_RVB,0) \
    F_(RVB_BASSMULT,"rvb_bassmult","Bass Mult",0.25f,4.0f,0.9f,M_LOG,"x",G_RVB,0) \
    F_(RVB_EDIFF,"rvb_ediff","Early Diffusion",0.0f,1.0f,1.0f,M_LIN,"%",G_RVB,0) \
    F_(RVB_LDIFF,"rvb_ldiff","Late Diffusion",0.0f,1.0f,1.0f,M_LIN,"%",G_RVB,0) \
    F_(RVB_MRATE,"rvb_mrate","Mod Rate",0.1f,5.0f,0.7f,M_LOG,"Hz",G_RVB,0) \
    F_(RVB_MOD,"rvb_mod","Mod Depth",0.0f,1.0f,0.3f,M_LIN,"%",G_RVB,0) \
    F_(RVB_HC,"rvb_hc","High Cut",1000.0f,20000.0f,12000.0f,M_LOG,"Hz",G_RVB,0) \
    F_(RVB_LC,"rvb_lc","Low Cut",20.0f,1000.0f,120.0f,M_LOG,"Hz",G_RVB,0) \
    F_(RVB_WIDTH,"rvb_width","Width",0.0f,2.0f,1.0f,M_LIN,"%",G_RVB,0) \
    F_(RVB_OUT,"rvb_out","Output",-24.0f,12.0f,0.0f,M_LIN,"dB",G_RVB,0) \
    B_(DLY_ON,"dly_on","On",0,G_DLY,1) \
    F_(DLY_MIX,"dly_mix","Mix",0.0f,1.0f,0.25f,M_LIN,"%",G_DLY,1) \
    F_(DLY_TIME,"dly_time","Time",1.0f,2000.0f,375.0f,M_LOG,"ms",G_DLY,1) \
    B_(DLY_SYNC,"dly_sync","BPM Sync",1,G_DLY,1) \
    C_(DLY_DIV,"dly_div","Division","1/2|1/4|1/4D|1/4T|1/8|1/8D|1/8T|1/16",4,G_DLY,1) \
    F_(DLY_FB,"dly_fb","Feedback",0.0f,0.95f,0.35f,M_LIN,"%",G_DLY,1) \
    B_(DLY_PP,"dly_pp","Ping Pong",1,G_DLY,1) \
    B_(DLY_ANALOG,"dly_analog","Analog",1,G_DLY,0) \
    F_(DLY_LOFI,"dly_lofi","Lo-Fi",0.0f,1.0f,0.0f,M_LIN,"%",G_DLY,0) \
    F_(DLY_HP,"dly_hp","High Pass",20.0f,2000.0f,150.0f,M_LOG,"Hz",G_DLY,0) \
    F_(DLY_LP,"dly_lp","Low Pass",1000.0f,20000.0f,6000.0f,M_LOG,"Hz",G_DLY,0) \
    F_(DLY_MOD,"dly_mod","Modulation",0.0f,1.0f,0.2f,M_LIN,"%",G_DLY,0) \
    F_(DLY_MRATE,"dly_mrate","Mod Rate",0.1f,5.0f,0.5f,M_LOG,"Hz",G_DLY,0) \
    F_(DLY_WIDTH,"dly_width","Stereo Width",0.0f,2.0f,1.0f,M_LIN,"%",G_DLY,0) \
    F_(DLY_OUT,"dly_out","Output",-24.0f,12.0f,0.0f,M_LIN,"dB",G_DLY,0) \
    B_(NY_ON,"ny_on","On",0,G_NY,1) \
    F_(NY_MIX,"ny_mix","Mix",0.0f,1.0f,0.25f,M_LIN,"%",G_NY,1) \
    F_(NY_THR,"ny_thr","Threshold",-60.0f,0.0f,-30.0f,M_LIN,"dB",G_NY,1) \
    F_(NY_RATIO,"ny_ratio","Ratio",2.0f,20.0f,10.0f,M_LOG,"x",G_NY,1) \
    F_(NY_ATT,"ny_att","Attack",0.1f,50.0f,2.0f,M_LOG,"ms",G_NY,1) \
    F_(NY_REL,"ny_rel","Release",10.0f,500.0f,80.0f,M_LOG,"ms",G_NY,1) \
    F_(NY_KNEE,"ny_knee","Knee",0.0f,24.0f,6.0f,M_LIN,"dB",G_NY,0) \
    F_(NY_MAKEUP,"ny_makeup","Makeup Gain",0.0f,24.0f,6.0f,M_LIN,"dB",G_NY,1) \
    F_(NY_SAT,"ny_sat","Saturation",0.0f,1.0f,0.2f,M_LIN,"%",G_NY,0) \
    F_(NY_OUT,"ny_out","Output",-24.0f,12.0f,0.0f,M_LIN,"dB",G_NY,0) \
    B_(BR_ON,"br_on","On",0,G_BR,1) \
    F_(BR_MIX,"br_mix","Mix",0.0f,1.0f,0.25f,M_LIN,"%",G_BR,1) \
    F_(BR_DRIVE,"br_drive","Exciter Drive",0.0f,1.0f,0.4f,M_LIN,"%",G_BR,1) \
    F_(BR_HARM,"br_harm","Harmonic Enhancement",0.0f,1.0f,0.4f,M_LIN,"%",G_BR,1) \
    F_(BR_MIDAIR,"br_midair","Mid Air",0.0f,1.0f,0.3f,M_LIN,"%",G_BR,1) \
    F_(BR_HIAIR,"br_hiair","High Air",0.0f,1.0f,0.4f,M_LIN,"%",G_BR,1) \
    F_(BR_EQAMT,"br_eqamt","EQ Amount",0.0f,1.0f,1.0f,M_LIN,"%",G_BR,1) \
    F_(BR_OUT,"br_out","Output",-24.0f,12.0f,0.0f,M_LIN,"dB",G_BR,0) \
    B_(DBL_ON,"dbl_on","On",0,G_DBL,1) \
    F_(DBL_MIX,"dbl_mix","Mix",0.0f,1.0f,0.25f,M_LIN,"%",G_DBL,1) \
    F_(DBL_WIDTH,"dbl_width","Width",0.0f,2.0f,1.0f,M_LIN,"%",G_DBL,1) \
    F_(DBL_DETL,"dbl_detl","Detune Left",-30.0f,30.0f,-8.0f,M_LIN,"ct",G_DBL,1) \
    F_(DBL_DETR,"dbl_detr","Detune Right",-30.0f,30.0f,8.0f,M_LIN,"ct",G_DBL,1) \
    F_(DBL_DLYL,"dbl_dlyl","Delay Left",5.0f,50.0f,17.0f,M_LIN,"ms",G_DBL,1) \
    F_(DBL_DLYR,"dbl_dlyr","Delay Right",5.0f,50.0f,24.0f,M_LIN,"ms",G_DBL,1) \
    F_(DBL_MOD,"dbl_mod","Modulation",0.0f,1.0f,0.3f,M_LIN,"%",G_DBL,0) \
    F_(DBL_SPREAD,"dbl_spread","Stereo Spread",0.0f,1.0f,0.8f,M_LIN,"%",G_DBL,0) \
    F_(DBL_OUT,"dbl_out","Output",-24.0f,12.0f,0.0f,M_LIN,"dB",G_DBL,0) \
    B_(TB_ON,"tb_on","On",0,G_TB,1) \
    F_(TB_MIX,"tb_mix","Mix",0.0f,1.0f,0.25f,M_LIN,"%",G_TB,1) \
    F_(TB_DRIVE,"tb_drive","Drive",0.0f,1.0f,0.4f,M_LIN,"%",G_TB,1) \
    F_(TB_CHAR,"tb_char","Tube Character",0.0f,1.0f,0.4f,M_LIN,"%",G_TB,1) \
    F_(TB_HARM,"tb_harm","Harmonics",0.0f,1.0f,0.5f,M_LIN,"%",G_TB,1) \
    F_(TB_WARM,"tb_warm","Warmth",0.0f,1.0f,0.4f,M_LIN,"%",G_TB,1) \
    F_(TB_TONE,"tb_tone","Tone",-1.0f,1.0f,0.0f,M_LIN,"",G_TB,1) \
    F_(TB_OUT,"tb_out","Output",-24.0f,12.0f,0.0f,M_LIN,"dB",G_TB,0)

#define MK_ENUM_F(E, id, lab, lo, hi, def, map, unit, grp, prim) E,
#define MK_ENUM_B(E, id, lab, def, grp, prim) E,
#define MK_ENUM_C(E, id, lab, ch, def, grp, prim) E,
enum ParamIndex { MK_PARAMS(MK_ENUM_F, MK_ENUM_B, MK_ENUM_C) kNumParams };
#define MK_SPEC_F(E, id, lab, lo, hi, def, map, unit, grp, prim) { id, lab, K_FLOAT, lo, hi, def, map, unit, grp, prim != 0, nullptr },
#define MK_SPEC_B(E, id, lab, def, grp, prim) { id, lab, K_BOOL, 0.0f, 1.0f, (float) (def), M_LIN, "", grp, prim != 0, nullptr },
#define MK_SPEC_C(E, id, lab, ch, def, grp, prim) { id, lab, K_CHOICE, 0.0f, 0.0f, (float) (def), M_LIN, "", grp, prim != 0, ch },
inline const ParamSpec* paramSpecs()
{
    static const ParamSpec s[] = { MK_PARAMS(MK_SPEC_F, MK_SPEC_B, MK_SPEC_C) };
    return s;
}
// Settings that describe the song, the singer or the microphone. Loading a factory preset keeps them.
inline bool isSessionParam (int i)
{
    return i == AT_KEY || i == AT_SCALE || i == AT_INPUT || (i >= AT_N0 && i <= AT_N11) || i == IN_TRIM || i == OUT_TRIM || i == IN_MODE
        || i == GATE_ON || i == GATE_THR || i == OUT_SAFE;
}
} // namespace mk
