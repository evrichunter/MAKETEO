// MAKETEO - short Spanish help shown as tooltips.
#pragma once
#include <juce_core/juce_core.h>
#include <map>
#include "../Params.h"

namespace ui
{
// short Spanish explanations; exact id first, then label
inline const char* describe (const mk::ParamSpec& s)
{
    static const std::map<juce::String, const char*> byId = {
        { "dh_sens", "Qu\xc3\xa9 tan f\xc3\xa1""cil detecta sibilancias." }, { "dl_sens", "Qu\xc3\xa9 tan f\xc3\xa1""cil detecta sibilancias." }, { "rd_sens", "M\xc3\xa1s alto = reacciona tambi\xc3\xa9n a pasajes suaves." },
        { "dh_range", "Reducci\xc3\xb3n m\xc3\xa1xima de sibilancias." }, { "dl_range", "Reducci\xc3\xb3n m\xc3\xa1xima de sibilancias." }, { "rd_range", "Cu\xc3\xa1nto puede subir o bajar el volumen." },
        { "dh_freq", "Zona de frecuencias donde se detectan las eses." }, { "dl_freq", "Zona de frecuencias donde se detectan las eses." },
        { "dh_thr", "Nivel desde el cual empieza a actuar." }, { "dl_thr", "Nivel desde el cual empieza a actuar." }, { "ny_thr", "Nivel desde el cual comprime." },
        { "rd_speed", "Qu\xc3\xa9 tan r\xc3\xa1pido sube o baja el volumen." }, { "fet_att", "Qu\xc3\xa9 tan r\xc3\xa1pido reacciona (1 = lento, 7 = ultrarr\xc3\xa1pido, como el original)." },
        { "fet_rel", "Qu\xc3\xa9 tan r\xc3\xa1pido se recupera (1 = lento, 7 = r\xc3\xa1pido)." }, { "fet_in", "Cu\xc3\xa1nto empuja la se\xc3\xb1""al al compresor (m\xc3\xa1s = m\xc3\xa1s compresi\xc3\xb3n)." },
        { "fet_out", "Volumen de salida." }, { "la_gain", "Volumen de salida tras comprimir." }, { "ny_ratio", "Cu\xc3\xa1nto se comprime: mayor = m\xc3\xa1s fuerte." },
        { "fet_ratio", "Cu\xc3\xa1nto se comprime: mayor = m\xc3\xa1s fuerte." }, { "at_retune", "Qu\xc3\xa9 tan r\xc3\xa1pido se corrige cada nota (0 ms = instant\xc3\xa1neo)." },
        { "at_input", "Rango de tu voz. Auto sirve para casi todos." }, { "at_human", "Deja m\xc3\xa1s naturalidad en notas largas." }, { "at_flex", "Deja pasar los deslices entre notas y corrige solo al llegar." },
        { "at_vib", "Cu\xc3\xa1nto del vibrato original se conserva." }, { "at_fcorr", "Evita el efecto \"ardilla\" al corregir." }, { "at_fshift", "Cambia el timbre sin mover la nota." },
        { "at_trans", "Sube o baja la voz en semitonos." }, { "at_key", "Tonalidad de la canci\xc3\xb3n." }, { "at_scale", "Notas permitidas: mayor, menor, crom\xc3\xa1tica o personalizada." },
        { "at_mode", "Natural: suave. Hard Tune: efecto evidente." }, { "rd_target", "Volumen al que intenta llevar la voz." }, { "rd_up", "M\xc3\xa1ximo que puede subir." },
        { "rd_down", "M\xc3\xa1ximo que puede bajar." }, { "rd_man", "Volumen fijo de la voz (fader manual)." }, { "hw_in", "Nivel que entra al preamp." }, { "hw_drive", "Cu\xc3\xa1nta saturaci\xc3\xb3n agrega." },
        { "hw_sat", "Car\xc3\xa1""cter de la saturaci\xc3\xb3n." }, { "u47_prox", "Cercan\xc3\xada al micr\xc3\xb3""fono: graves c\xc3\xa1lidos." }, { "u47_body", "Cuerpo en graves-medios." }, { "u47_pres", "Claridad en medios altos." },
        { "u47_color", "Coloraci\xc3\xb3n arm\xc3\xb3nica de v\xc3\xa1lvula." }, { "u47_amt", "Intensidad total del procesador." }, { "rv_shim", "Brillo sedoso en agudos." }, { "rv_thick", "Grosor y densidad." },
        { "rv_amt", "Intensidad total del procesador." }, { "fet_color", "Car\xc3\xa1""cter anal\xc3\xb3gico (saturaci\xc3\xb3n sutil)." }, { "la_color", "Car\xc3\xa1""cter anal\xc3\xb3gico (saturaci\xc3\xb3n sutil)." },
        { "la_pr", "Cu\xc3\xa1nto comprime (m\xc3\xa1s = m\xc3\xa1s compresi\xc3\xb3n)." }, { "la_mode", "Compress: suave. Limit: m\xc3\xa1s firme." }, { "mg_air", "Aire: brillo suave en agudos." }, { "mg_airf", "Desde d\xc3\xb3nde empieza el aire." },
        { "mg_sub", "Graves profundos." }, { "ssl_hpf_on", "Activa el corte de graves." }, { "ssl_hpf_freq", "Frecuencia del corte de graves." }, { "ssl_lpf_on", "Activa el corte de agudos." },
        { "ssl_lpf_freq", "Frecuencia del corte de agudos." }, { "ssl_hf_bell", "Campana en vez de estante." }, { "ssl_lf_bell", "Campana en vez de estante." },
        { "rvb_algo", "Tipo de espacio: sala, plate, hall o c\xc3\xa1mara." }, { "rvb_cmode", "Car\xc3\xa1""cter: neutro, oscuro, brillante o vintage." }, { "rvb_decay", "Duraci\xc3\xb3n de la cola." },
        { "rvb_pre", "Pausa antes de que empiece el eco." }, { "rvb_size", "Tama\xc3\xb1o del espacio." }, { "rvb_damp", "Absorci\xc3\xb3n de agudos en la cola." }, { "rvb_hc", "Recorta agudos del efecto." },
        { "rvb_lc", "Recorta graves del efecto." }, { "rvb_color", "M\xc3\xa1s oscuro \xe2\x86\x90 \xe2\x86\x92 m\xc3\xa1s brillante." }, { "rvb_mod", "Movimiento suave que evita sonido met\xc3\xa1lico." },
        { "rvb_width", "Amplitud est\xc3\xa9reo." }, { "dly_time", "Tiempo entre ecos." }, { "dly_sync", "Sincroniza con el tempo del proyecto." }, { "dly_div", "Figura r\xc3\xadtmica del eco." },
        { "dly_fb", "Cantidad de repeticiones." }, { "dly_pp", "Alterna ecos izquierda/derecha." }, { "dly_analog", "Sonido c\xc3\xa1lido tipo cinta." }, { "dly_lofi", "Degrada el eco (efecto retro)." },
        { "dly_hp", "Recorta graves de los ecos." }, { "dly_lp", "Recorta agudos de los ecos." }, { "dly_mod", "Movimiento suave de los ecos." }, { "dly_width", "Amplitud est\xc3\xa9reo." },
        { "ny_att", "Qu\xc3\xa9 tan r\xc3\xa1pido reacciona." }, { "ny_rel", "Qu\xc3\xa9 tan r\xc3\xa1pido se recupera." }, { "ny_knee", "Suavidad del inicio de la compresi\xc3\xb3n." }, { "ny_makeup", "Compensa el volumen perdido." },
        { "ny_sat", "Saturaci\xc3\xb3n sutil." }, { "br_drive", "Fuerza del excitador de brillo." }, { "br_harm", "Arm\xc3\xb3nicos agregados para dar claridad." }, { "br_midair", "Aire en medios altos." },
        { "br_hiair", "Aire en agudos extremos." }, { "br_eqamt", "Cu\xc3\xa1nto del EQ principal copia esta cadena." }, { "dbl_width", "Amplitud de las voces dobladas." }, { "dbl_detl", "Desafinaci\xc3\xb3n leve de la doble izquierda." },
        { "dbl_detr", "Desafinaci\xc3\xb3n leve de la doble derecha." }, { "dbl_dlyl", "Retraso de la doble izquierda." }, { "dbl_dlyr", "Retraso de la doble derecha." }, { "dbl_mod", "Movimiento natural de las dobles." },
        { "dbl_spread", "Separaci\xc3\xb3n izquierda-derecha." }, { "tb_drive", "Cu\xc3\xa1nto se empuja la v\xc3\xa1lvula." }, { "tb_char", "Tr\xc3\xa1iodo c\xc3\xa1lido \xe2\x86\x90 \xe2\x86\x92 pentodo agresivo." }, { "tb_harm", "Arm\xc3\xb3nicos generados." },
        { "tb_warm", "Calidez en graves." }, { "tb_tone", "M\xc3\xa1s oscuro \xe2\x86\x90 \xe2\x86\x92 m\xc3\xa1s brillante." }, { "in_trim", "Nivel de entrada global." }, { "out_trim", "Nivel de salida global." },
        { "dh_att", "Qu\xc3\xa9 tan r\xc3\xa1pido reacciona." }, { "dl_att", "Qu\xc3\xa9 tan r\xc3\xa1pido reacciona." }, { "dh_rel", "Qu\xc3\xa9 tan r\xc3\xa1pido se recupera." }, { "dl_rel", "Qu\xc3\xa9 tan r\xc3\xa1pido se recupera." },
        { "dh_listen", "Escucha solo lo detectado para ajustar." }, { "dl_listen", "Escucha solo lo detectado para ajustar." },
        { "in_mode", "Si la voz sale de un solo lado, eleg\xc3\xad Left o Right." }, { "gate_on", "Baja el ruido de la pieza cuando no cant\xc3\xa1s." }, { "gate_thr", "Nivel desde el que se abre la puerta de ruido." },
        { "out_safe", "Evita que la salida pase de 0 dB. A nivel normal no toca el sonido." } };
    auto it = byId.find (s.id); if (it != byId.end()) return it->second;
    const juce::String id (s.id), label (s.label);
    if (id.startsWith ("eq") && label.endsWith ("On")) return "Activa esta banda.";
    if (id.startsWith ("eq") && label.endsWith ("Type")) return "Campana, estante o filtro de corte.";
    if (id.startsWith ("eq") && label.endsWith ("Freq")) return "Frecuencia central de la banda.";
    if (id.startsWith ("eq") && label.endsWith ("Gain")) return "Cu\xc3\xa1nto sube o baja.";
    if (id.startsWith ("eq") && label.endsWith ("Q")) return "Ancho: m\xc3\xa1s alto = m\xc3\xa1s estrecho.";
    if (id.startsWith ("at_n")) return "Permite esta nota en la escala personalizada.";
    if (id.startsWith ("ssl_hf")) return "Agudos (brillo).";
    if (id.startsWith ("ssl_hmf")) return "Medios altos (presencia).";
    if (id.startsWith ("ssl_lmf")) return "Medios bajos (cuerpo).";
    if (id.startsWith ("ssl_lf")) return "Graves.";
    if (id.startsWith ("mg_")) return "Banda del ecualizador Maag.";
    if (label == "Mix") return "Cu\xc3\xa1nto efecto se mezcla con la voz.";
    if (label == "Output") return "Volumen de salida.";
    if (label == "Input") return "Nivel de entrada.";
    return "";
}
} // namespace ui
