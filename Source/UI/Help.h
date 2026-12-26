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
        { "dh_sens", "Qué tan fácil detecta sibilancias." }, { "dl_sens", "Qué tan fácil detecta sibilancias." }, { "rd_sens", "Más alto = reacciona también a pasajes suaves." },
        { "dh_range", "Reducción máxima de sibilancias." }, { "dl_range", "Reducción máxima de sibilancias." }, { "rd_range", "Cuánto puede subir o bajar el volumen." },
        { "dh_freq", "Zona de frecuencias donde se detectan las eses." }, { "dl_freq", "Zona de frecuencias donde se detectan las eses." },
        { "dh_thr", "Nivel desde el cual empieza a actuar." }, { "dl_thr", "Nivel desde el cual empieza a actuar." }, { "ny_thr", "Nivel desde el cual comprime." },
        { "rd_speed", "Qué tan rápido sube o baja el volumen." }, { "fet_att", "Qué tan rápido reacciona (1 = lento, 7 = ultrarrápido, como el original)." },
        { "fet_rel", "Qué tan rápido se recupera (1 = lento, 7 = rápido)." }, { "fet_in", "Cuánto empuja la señal al compresor (más = más compresión)." },
        { "fet_out", "Volumen de salida." }, { "la_gain", "Volumen de salida tras comprimir." }, { "ny_ratio", "Cuánto se comprime: mayor = más fuerte." },
        { "fet_ratio", "Cuánto se comprime: mayor = más fuerte." }, { "at_retune", "Qué tan rápido se corrige cada nota (0 ms = instantáneo)." },
        { "at_input", "Rango de tu voz. Auto sirve para casi todos." }, { "at_human", "Deja más naturalidad en notas largas." }, { "at_flex", "Deja pasar los deslices entre notas y corrige solo al llegar." },
        { "at_vib", "Cuánto del vibrato original se conserva." }, { "at_fcorr", "Evita el efecto \"ardilla\" al corregir." }, { "at_fshift", "Cambia el timbre sin mover la nota." },
        { "at_trans", "Sube o baja la voz en semitonos." }, { "at_key", "Tonalidad de la canción." }, { "at_scale", "Notas permitidas: mayor, menor, cromática o personalizada." },
        { "at_mode", "Natural: suave. Hard Tune: efecto evidente." }, { "rd_target", "Volumen al que intenta llevar la voz." }, { "rd_up", "Máximo que puede subir." },
        { "rd_down", "Máximo que puede bajar." }, { "rd_man", "Volumen fijo de la voz (fader manual)." }, { "hw_in", "Nivel que entra al preamp." }, { "hw_drive", "Cuánta saturación agrega." },
        { "hw_sat", "Carácter de la saturación." }, { "u47_prox", "Cercanía al micrófono: graves cálidos." }, { "u47_body", "Cuerpo en graves-medios." }, { "u47_pres", "Claridad en medios altos." },
        { "u47_color", "Coloración armónica de válvula." }, { "u47_amt", "Intensidad total del procesador." }, { "rv_shim", "Brillo sedoso en agudos." }, { "rv_thick", "Grosor y densidad." },
        { "rv_amt", "Intensidad total del procesador." }, { "fet_color", "Carácter analógico (saturación sutil)." }, { "la_color", "Carácter analógico (saturación sutil)." },
        { "la_pr", "Cuánto comprime (más = más compresión)." }, { "la_mode", "Compress: suave. Limit: más firme." }, { "mg_air", "Aire: brillo suave en agudos." }, { "mg_airf", "Desde dónde empieza el aire." },
        { "mg_sub", "Graves profundos." }, { "ssl_hpf_on", "Activa el corte de graves." }, { "ssl_hpf_freq", "Frecuencia del corte de graves." }, { "ssl_lpf_on", "Activa el corte de agudos." },
        { "ssl_lpf_freq", "Frecuencia del corte de agudos." }, { "ssl_hf_bell", "Campana en vez de estante." }, { "ssl_lf_bell", "Campana en vez de estante." },
        { "rvb_algo", "Tipo de espacio: sala, plate, hall o cámara." }, { "rvb_decay", "Duración de la cola." },
        { "rvb_pre", "Pausa antes de que empiece el eco." }, { "rvb_size", "Tamaño del espacio." }, { "rvb_hc", "Recorta agudos del efecto." },
        { "rvb_lc", "Recorta graves del efecto." }, { "rvb_mod", "Movimiento suave que evita sonido metálico." },
        { "rvb_era", "1970s: oscuro y con movimiento. 1980s: brillante y clásico. Now: limpio." }, { "rvb_attack", "Qué tan de golpe aparece la reverb." }, { "rvb_hifreq", "Desde dónde se apagan los agudos de la cola." }, { "rvb_hishelf", "Cuánto más rápido se apagan los agudos." }, { "rvb_bassfreq", "Hasta dónde llegan los graves de la cola." }, { "rvb_bassmult", "Graves más largos o más cortos que el resto." }, { "rvb_ediff", "Suaviza el comienzo de la reverb." }, { "rvb_ldiff", "Densidad de la cola." }, { "rvb_mrate", "Velocidad del movimiento." }, { "dly_mrate", "Velocidad del movimiento." },
        { "rvb_width", "Amplitud estéreo." }, { "dly_time", "Tiempo entre ecos." }, { "dly_sync", "Sincroniza con el tempo del proyecto." }, { "dly_div", "Figura rítmica del eco." },
        { "dly_fb", "Cantidad de repeticiones." }, { "dly_pp", "Alterna ecos izquierda/derecha." }, { "dly_analog", "Sonido cálido tipo cinta." }, { "dly_lofi", "Degrada el eco (efecto retro)." },
        { "dly_hp", "Recorta graves de los ecos." }, { "dly_lp", "Recorta agudos de los ecos." }, { "dly_mod", "Movimiento suave de los ecos." }, { "dly_width", "Amplitud estéreo." },
        { "ny_att", "Qué tan rápido reacciona." }, { "ny_rel", "Qué tan rápido se recupera." }, { "ny_knee", "Suavidad del inicio de la compresión." }, { "ny_makeup", "Compensa el volumen perdido." },
        { "ny_sat", "Saturación sutil." }, { "br_drive", "Fuerza del excitador de brillo." }, { "br_harm", "Armónicos agregados para dar claridad." }, { "br_midair", "Aire en medios altos." },
        { "br_hiair", "Aire en agudos extremos." }, { "br_eqamt", "Cuánto del EQ principal copia esta cadena." }, { "dbl_width", "Amplitud de las voces dobladas." }, { "dbl_detl", "Desafinación leve de la doble izquierda." },
        { "dbl_detr", "Desafinación leve de la doble derecha." }, { "dbl_dlyl", "Retraso de la doble izquierda." }, { "dbl_dlyr", "Retraso de la doble derecha." }, { "dbl_mod", "Movimiento natural de las dobles." },
        { "dbl_spread", "Separación izquierda-derecha." }, { "tb_drive", "Cuánto se empuja la válvula." }, { "tb_char", "Tráiodo cálido ← → pentodo agresivo." }, { "tb_harm", "Armónicos generados." },
        { "tb_warm", "Calidez en graves." }, { "tb_tone", "Más oscuro ← → más brillante." }, { "in_trim", "Nivel de entrada global." }, { "out_trim", "Nivel de salida global." },
        { "dh_att", "Qué tan rápido reacciona." }, { "dl_att", "Qué tan rápido reacciona." }, { "dh_rel", "Qué tan rápido se recupera." }, { "dl_rel", "Qué tan rápido se recupera." },
        { "dh_listen", "Escucha solo lo detectado para ajustar." }, { "dl_listen", "Escucha solo lo detectado para ajustar." },
        { "in_mode", "Si la voz sale de un solo lado, elegí Left o Right." }, { "gate_on", "Baja el ruido de la pieza cuando no cantás." }, { "gate_thr", "Nivel desde el que se abre la puerta de ruido." },
        { "out_safe", "Evita que la salida pase de 0 dB. A nivel normal no toca el sonido." } };
    auto it = byId.find (s.id); if (it != byId.end()) return it->second;
    const juce::String id (s.id), label (s.label);
    if (id.startsWith ("eq") && label.endsWith ("On")) return "Activa esta banda.";
    if (id.startsWith ("eq") && label.endsWith ("Type")) return "Campana, estante o filtro de corte.";
    if (id.startsWith ("eq") && label.endsWith ("Freq")) return "Frecuencia central de la banda.";
    if (id.startsWith ("eq") && label.endsWith ("Gain")) return "Cuánto sube o baja.";
    if (id.startsWith ("eq") && label.endsWith ("Q")) return "Ancho: más alto = más estrecho.";
    if (id.startsWith ("at_n")) return "Permite esta nota en la escala personalizada.";
    if (id.startsWith ("ssl_hf")) return "Agudos (brillo).";
    if (id.startsWith ("ssl_hmf")) return "Medios altos (presencia).";
    if (id.startsWith ("ssl_lmf")) return "Medios bajos (cuerpo).";
    if (id.startsWith ("ssl_lf")) return "Graves.";
    if (id.startsWith ("mg_")) return "Banda del ecualizador Maag.";
    if (label == "Mix") return "Cuánto efecto se mezcla con la voz.";
    if (label == "Output") return "Volumen de salida.";
    if (label == "Input") return "Nivel de entrada.";
    return "";
}
} // namespace ui
