#include "dtc_db.h"
#include "i18n.h"
#include <stddef.h>
#include <stdbool.h>

/*
 * Türkçe DTC veritabanı — 2005 Chevrolet/Daewoo Kalos 1.4 (T200, F14S3 8V /
 * F14D3 16V) odaklı.
 *
 * Kaynaklar:
 *  - SAE J2012 / ISO 15031-6 genel P0xxx tanımları
 *  - GM servis kılavuzu, 2004 Chevrolet Aveo (T200) DTC dizini — Kalos ile
 *    aynı GM-Daewoo ECU ailesi (P1xxx üretici kodları buradan)
 *  - troublecodes.net/daewoo, Aveo/Kalos forumları (tipik nedenler)
 *
 * Not: EGR (P0401, P14xx), rölanti motoru (P151x) ve IMT (P0660) kodları
 * yalnız ilgili donanımı olan motorlarda (çoğunlukla 16V) görülür.
 * Fontta yalnız ASCII + Türkçe harfler var: başka özel karakter kullanma.
 */

/*
 * Turkish is the source language; English and Chinese translations are
 * attached to every row. code/sev and Turkish strings are fixed.
 */

typedef struct {
    uint16_t code;
    uint8_t  sev;
    const char *desc_tr;
    const char *hint_tr;
    const char *desc_en;
    const char *hint_en;
    const char *desc_zh;
    const char *hint_zh;
} dtc_row_t;

#define I DTC_SEV_INFO
#define W DTC_SEV_WARN
#define C DTC_SEV_CRIT

static const dtc_row_t s_rows[] = {
    /* ---- P00xx: hava/yakıt ölçümü, emisyon ---- */
    { 0x0010, W, "Eksantrik ayar aktüatörü devresi (Bank 1)", NULL, "Camshaft adjustment actuator circuit (Bank 1)", NULL, "凸轮轴调节执行器电路（第一缸排）", NULL },
    { 0x0011, W, "Eksantrik zamanlaması aşırı avans (Bank 1)", "Yağ seviyesi/kalitesi, OCV valfi", "Excessive camshaft timing advance (Bank 1)", "Oil level/quality, OCV valve", "凸轮轴定时过度推进（第一缸排）", "机油量/机油质量，OCV阀" },
    { 0x0016, C, "Krank - eksantrik pozisyon uyumsuzluğu", "Triger kayışı atlamış olabilir", "Camshaft/crankshaft position correlation error", "Timing belt may have jumped", "凸轮轴/曲轴位置相关性错误", "正时皮带可能跳齿" },
    { 0x0030, W, "Ön O2 sensörü ısıtıcı kontrol devresi", "Lambda ısıtıcısı / soket", "Front O2 sensor heater control circuit", "Lambda heater / connector", "前氧传感器加热器控制电路", "氧传感器加热器 / 插座" },
    { 0x0036, W, "Arka O2 sensörü ısıtıcı kontrol devresi", "Lambda ısıtıcısı / soket", "Rear O2 sensor heater control circuit", "Lambda heater / connector", "后氧传感器加热器控制电路", "氧传感器加热器 / 插座" },
    { 0x0068, W, "MAP/MAF - gaz kelebeği konumu uyumsuz", "Emme tarafında vakum kaçağı", "MAP/MAF - throttle position correlation", "Vacuum leak on intake side", "MAP/MAF 与节气门位置不匹配", "进气侧真空泄漏" },

    /* ---- P01xx: yakıt ve hava ölçümü ---- */
    { 0x0100, W, "Hava kütle (MAF) sensörü devresi", NULL, "Mass air flow (MAF) sensor circuit", NULL, "空气质量（MAF）传感器电路", NULL },
    { 0x0101, W, "Hava kütle (MAF) sensörü aralık/performans", "Kirli MAF, hava filtresi", "Mass air flow (MAF) sensor range/performance", "Dirty MAF, air filter", "空气质量（MAF）传感器范围/性能", "MAF脏污、空气滤清器" },
    { 0x0102, W, "Hava kütle (MAF) sensörü düşük giriş", NULL, "Mass air flow (MAF) sensor low input", NULL, "空气质量（MAF）传感器输入低", NULL },
    { 0x0103, W, "Hava kütle (MAF) sensörü yüksek giriş", NULL, "Mass air flow (MAF) sensor high input", NULL, "空气质量（MAF）传感器输入高", NULL },
    { 0x0105, W, "Manifold basınç (MAP) sensörü devresi", "MAP soketi / kablo", "Manifold absolute pressure (MAP) sensor circuit", "MAP connector / wiring", "进气歧管绝对压力（MAP）传感器电路", "MAP插座 / 线束" },
    { 0x0106, W, "MAP sensörü aralık/performans hatası", "Vakum hortumu çatlak/kaçak", "MAP sensor range/performance fault", "Cracked/leaking vacuum hose", "MAP传感器范围/性能故障", "真空管路开裂/泄漏" },
    { 0x0107, W, "MAP sensörü devresi düşük voltaj", "MAP soketi, 5V besleme", "MAP sensor circuit low voltage", "MAP connector, 5V supply", "MAP传感器电路低电压", "MAP插座、5V供电" },
    { 0x0108, W, "MAP sensörü devresi yüksek voltaj", "MAP şase hattı kopuk", "MAP sensor circuit high voltage", "MAP ground line open", "MAP传感器电路高电压", "MAP接地线断开" },
    { 0x0110, W, "Emme havası sıcaklık (IAT) sensörü devresi", NULL, "Intake air temperature (IAT) sensor circuit", NULL, "进气温度（IAT）传感器电路", NULL },
    { 0x0112, W, "Emme havası sıcaklık sensörü düşük voltaj", "IAT kablosu kısa devre", "Intake air temperature sensor low voltage", "IAT wiring short circuit", "进气温度传感器低电压", "IAT线束短路" },
    { 0x0113, W, "Emme havası sıcaklık sensörü yüksek voltaj", "IAT soketi çıkmış/kopuk", "Intake air temperature sensor high voltage", "IAT connector unplugged/open", "进气温度传感器高电压", "IAT插座松动/断开" },
    { 0x0115, W, "Motor suyu sıcaklık (ECT) sensörü devresi", "Hararet müşiri / soket", "Engine coolant temperature (ECT) sensor circuit", "Coolant temperature sender / connector", "发动机冷却液温度（ECT）传感器电路", "水温传感器 / 插座" },
    { 0x0116, W, "Motor suyu sıcaklık sensörü performans", "Termostat açık kalıyor olabilir", "Engine coolant temperature sensor performance", "Thermostat may remain open", "发动机冷却液温度传感器性能", "节温器可能处于打开状态" },
    { 0x0117, W, "Motor suyu sıcaklık sensörü düşük voltaj", "Hararet müşiri kısa devre", "Engine coolant temperature sensor low voltage", "Coolant sender short circuit", "发动机冷却液温度传感器低电压", "水温传感器短路" },
    { 0x0118, W, "Motor suyu sıcaklık sensörü yüksek voltaj", "Hararet müşiri soketi/kablo", "Engine coolant temperature sensor high voltage", "Coolant sender connector/wiring", "发动机冷却液温度传感器高电压", "水温传感器插座/线束" },
    { 0x0120, W, "Gaz kelebeği konum (TPS) sensörü devresi", NULL, "Throttle position (TPS) sensor circuit", NULL, "节气门位置（TPS）传感器电路", NULL },
    { 0x0121, W, "Gaz kelebeği sensörü aralık/performans", "TPS aşınması, kirli kelebek", "Throttle position sensor range/performance", "TPS wear, dirty throttle body", "节气门传感器范围/性能", "TPS磨损、节气门体脏污" },
    { 0x0122, W, "Gaz kelebeği sensörü düşük voltaj", "TPS soketi / 5V besleme", "Throttle position sensor low voltage", "TPS connector / 5V supply", "节气门传感器低电压", "TPS插座 / 5V供电" },
    { 0x0123, W, "Gaz kelebeği sensörü yüksek voltaj", "TPS şase hattı", "Throttle position sensor high voltage", "TPS ground line", "节气门传感器高电压", "TPS接地线" },
    { 0x0125, I, "Kapalı devre yakıt kontrolü için sıcaklık yetersiz", "Termostat açık kalıyor", "Coolant temperature insufficient for closed-loop fuel control", "Thermostat stuck open", "冷却液温度不足以进行闭环燃油控制", "节温器处于打开状态" },
    { 0x0128, W, "Termostat: motor suyu ısınmıyor", "Termostat açık kalmış", "Thermostat: engine coolant not warming up", "Thermostat stuck open", "节温器：发动机冷却液未升温", "节温器处于打开状态" },
    { 0x0130, W, "Ön O2 sensörü (B1S1) devre arızası", "Lambda sondası / kablo", "Front O2 sensor (B1S1) circuit fault", "Lambda sensor / wiring", "前氧传感器（B1S1）电路故障", "氧传感器 / 线束" },
    { 0x0131, W, "Ön O2 sensörü (B1S1) düşük voltaj", "Egzoz kaçağı veya sensör", "Front O2 sensor (B1S1) low voltage", "Exhaust leak or sensor", "前氧传感器（B1S1）低电压", "排气泄漏或传感器" },
    { 0x0132, W, "Ön O2 sensörü (B1S1) yüksek voltaj", "Sensör kısa devre, zengin karışım", "Front O2 sensor (B1S1) high voltage", "Sensor short circuit, rich mixture", "前氧传感器（B1S1）高电压", "传感器短路、混合气过浓" },
    { 0x0133, W, "Ön O2 sensörü (B1S1) yavaş tepki", "Yaşlanmış lambda sondası", "Front O2 sensor (B1S1) slow response", "Aged lambda sensor", "前氧传感器（B1S1）响应缓慢", "氧传感器老化" },
    { 0x0134, W, "Ön O2 sensörü (B1S1) aktivite yok", "Sensör ölü veya kablo kopuk", "Front O2 sensor (B1S1) no activity", "Dead sensor or open wiring", "前氧传感器（B1S1）无活性", "传感器失效或线束断开" },
    { 0x0135, W, "Ön O2 sensörü (B1S1) ısıtıcı devresi", "Lambda ısıtıcısı yanmış", "Front O2 sensor (B1S1) heater circuit", "Lambda heater blown", "前氧传感器（B1S1）加热器电路", "氧传感器加热器损坏" },
    { 0x0136, W, "Arka O2 sensörü (B1S2) devre arızası", NULL, "Rear O2 sensor (B1S2) circuit fault", NULL, "后氧传感器（B1S2）电路故障", NULL },
    { 0x0137, W, "Arka O2 sensörü (B1S2) düşük voltaj", "Egzoz kaçağı veya sensör", "Rear O2 sensor (B1S2) low voltage", "Exhaust leak or sensor", "后氧传感器（B1S2）低电压", "排气泄漏或传感器" },
    { 0x0138, W, "Arka O2 sensörü (B1S2) yüksek voltaj", NULL, "Rear O2 sensor (B1S2) high voltage", NULL, "后氧传感器（B1S2）高电压", NULL },
    { 0x0140, W, "Arka O2 sensörü (B1S2) aktivite yok", "Sensör ölü veya kablo kopuk", "Rear O2 sensor (B1S2) no activity", "Dead sensor or open wiring", "后氧传感器（B1S2）无活性", "传感器失效或线束断开" },
    { 0x0141, W, "Arka O2 sensörü (B1S2) ısıtıcı devresi", "Lambda ısıtıcısı yanmış", "Rear O2 sensor (B1S2) heater circuit", "Lambda heater blown", "后氧传感器（B1S2）加热器电路", "氧传感器加热器损坏" },
    { 0x0170, W, "Yakıt düzeltme arızası (Bank 1)", NULL, "Fuel trim fault (Bank 1)", NULL, "燃油修正故障（第一缸排）", NULL },
    { 0x0171, W, "Karışım çok fakir (Bank 1)", "Vakum kaçağı, MAP hortumu, yakıt basıncı", "Mixture too lean (Bank 1)", "Vacuum leak, MAP hose, fuel pressure", "混合气过稀（第一缸排）", "真空泄漏、MAP管路、燃油压力" },
    { 0x0172, W, "Karışım çok zengin (Bank 1)", "Enjektör kaçırma, lambda, MAP", "Mixture too rich (Bank 1)", "Injector leakage, lambda, MAP", "混合气过浓（第一缸排）", "喷油器泄漏、氧传感器、MAP" },
    { 0x0174, W, "Karışım çok fakir (Bank 2)", NULL, "Mixture too lean (Bank 2)", NULL, "混合气过稀（第二缸排）", NULL },
    { 0x0175, W, "Karışım çok zengin (Bank 2)", NULL, "Mixture too rich (Bank 2)", NULL, "混合气过浓（第二缸排）", NULL },
    { 0x0180, W, "Yakıt sıcaklık sensörü devresi", NULL, "Fuel temperature sensor circuit", NULL, "燃油温度传感器电路", NULL },
    { 0x0190, W, "Yakıt basınç sensörü devresi", NULL, "Fuel pressure sensor circuit", NULL, "燃油压力传感器电路", NULL },

    /* ---- P02xx: enjektör devresi ---- */
    { 0x0200, W, "Enjektör devresi arızası", NULL, "Injector circuit fault", NULL, "喷油器电路故障", NULL },
    { 0x0201, W, "1. silindir enjektör devresi", "Enjektör bobini / soket", "Cylinder 1 injector circuit", "Injector coil / connector", "第1缸喷油器电路", "喷油器线圈 / 插座" },
    { 0x0202, W, "2. silindir enjektör devresi", "Enjektör bobini / soket", "Cylinder 2 injector circuit", "Injector coil / connector", "第2缸喷油器电路", "喷油器线圈 / 插座" },
    { 0x0203, W, "3. silindir enjektör devresi", "Enjektör bobini / soket", "Cylinder 3 injector circuit", "Injector coil / connector", "第3缸喷油器电路", "喷油器线圈 / 插座" },
    { 0x0204, W, "4. silindir enjektör devresi", "Enjektör bobini / soket", "Cylinder 4 injector circuit", "Injector coil / connector", "第4缸喷油器电路", "喷油器线圈 / 插座" },
    { 0x0217, C, "Motor aşırı ısınma durumu", "Hemen dur: su eksik, fan, termostat", "Engine overheat condition", "Stop immediately: coolant, fan, thermostat", "发动机过热状态", "立即停车：冷却液、风扇、节温器" },
    { 0x0219, W, "Motor aşırı devir durumu", NULL, "Engine over-rev condition", NULL, "发动机超速状态", NULL },
    { 0x0230, C, "Yakıt pompası rölesi/birincil devre", "Yakıt pompası rölesi, sigorta", "Fuel pump relay/primary circuit", "Fuel pump relay, fuse", "燃油泵继电器/主电路", "燃油泵继电器、保险丝" },
    { 0x0261, W, "1. silindir enjektör devresi düşük", NULL, "Cylinder 1 injector circuit low", NULL, "第1缸喷油器电路低", NULL },
    { 0x0262, W, "1. silindir enjektör devresi yüksek", NULL, "Cylinder 1 injector circuit high", NULL, "第1缸喷油器电路高", NULL },
    { 0x0264, W, "2. silindir enjektör devresi düşük", NULL, "Cylinder 2 injector circuit low", NULL, "第2缸喷油器电路低", NULL },
    { 0x0265, W, "2. silindir enjektör devresi yüksek", NULL, "Cylinder 2 injector circuit high", NULL, "第2缸喷油器电路高", NULL },
    { 0x0267, W, "3. silindir enjektör devresi düşük", NULL, "Cylinder 3 injector circuit low", NULL, "第3缸喷油器电路低", NULL },
    { 0x0268, W, "3. silindir enjektör devresi yüksek", NULL, "Cylinder 3 injector circuit high", NULL, "第3缸喷油器电路高", NULL },
    { 0x0270, W, "4. silindir enjektör devresi düşük", NULL, "Cylinder 4 injector circuit low", NULL, "第4缸喷油器电路低", NULL },
    { 0x0271, W, "4. silindir enjektör devresi yüksek", NULL, "Cylinder 4 injector circuit high", NULL, "第4缸喷油器电路高", NULL },

    /* ---- P03xx: ateşleme / tekleme ---- */
    { 0x0300, C, "Rastgele / çoklu silindir teklemesi", "Buji kablosu, DIS bobin, bujiler", "Random / multiple cylinder misfire", "Spark plug wire, DIS coil, spark plugs", "随机/多缸断火", "火花塞线束、DIS线圈、火花塞" },
    { 0x0301, C, "1. silindirde tekleme algılandı", "Buji kablosu / buji / bobin A", "Misfire detected in cylinder 1", "Spark plug wire / spark plug / coil A", "第1缸断火", "火花塞线束 / 火花塞 / 线圈A" },
    { 0x0302, C, "2. silindirde tekleme algılandı", "Buji kablosu / buji / bobin B", "Misfire detected in cylinder 2", "Spark plug wire / spark plug / coil B", "第2缸断火", "火花塞线束 / 火花塞 / 线圈B" },
    { 0x0303, C, "3. silindirde tekleme algılandı", "Buji kablosu / buji / bobin B", "Misfire detected in cylinder 3", "Spark plug wire / spark plug / coil B", "第3缸断火", "火花塞线束 / 火花塞 / 线圈B" },
    { 0x0304, C, "4. silindirde tekleme algılandı", "Buji kablosu / buji / bobin A", "Misfire detected in cylinder 4", "Spark plug wire / spark plug / coil A", "第4缸断火", "火花塞线束 / 火花塞 / 线圈A" },
    { 0x0321, W, "Distribütör/devir giriş devresi performans", NULL, "Distributor/speed input circuit performance", NULL, "分电器/车速输入电路性能", NULL },
    { 0x0325, W, "Vuruntu sensörü devresi", "Vuruntu sensörü / soket", "Knock sensor circuit", "Knock sensor / connector", "爆震传感器电路", "爆震传感器 / 插座" },
    { 0x0326, W, "Vuruntu sensörü aralık/performans", "Sensör sıkma torku, soket", "Knock sensor range/performance", "Sensor torque, connector", "爆震传感器范围/性能", "传感器扭矩、插座" },
    { 0x0327, W, "Vuruntu sensörü düşük giriş", "Sensör soketi çıkmış", "Knock sensor low input", "Sensor connector unplugged", "爆震传感器输入低", "传感器插座松动" },
    { 0x0328, W, "Vuruntu sensörü yüksek giriş", NULL, "Knock sensor high input", NULL, "爆震传感器输入高", NULL },
    { 0x0335, C, "Krank mili konum (CKP) sensörü devresi", "Krank sensörü: motor stop edebilir", "Crankshaft position (CKP) sensor circuit", "Crank sensor: engine may stall", "曲轴位置（CKP）传感器电路", "曲轴传感器：发动机可能熄火" },
    { 0x0336, C, "Krank sensörü aralık/performans", "Sensör boşluğu, tetik dişlisi", "Crank sensor range/performance", "Sensor gap, trigger wheel", "曲轴传感器范围/性能", "传感器间隙、触发齿轮" },
    { 0x0337, C, "Krank sensörü düşük giriş", NULL, "Crank sensor low input", NULL, "曲轴传感器输入低", NULL },
    { 0x0338, C, "Krank sensörü yüksek giriş", NULL, "Crank sensor high input", NULL, "曲轴传感器输入高", NULL },
    { 0x0340, W, "Eksantrik mili konum (CMP) sensörü devresi", "CMP sensörü / soket", "Camshaft position (CMP) sensor circuit", "CMP sensor / connector", "凸轮轴位置（CMP）传感器电路", "CMP传感器 / 插座" },
    { 0x0341, W, "Eksantrik sensörü aralık/performans", "Triger ayarı kontrol edilmeli", "Camshaft sensor range/performance", "Check timing set", "凸轮轴传感器范围/性能", "检查正时设定" },
    { 0x0342, W, "Eksantrik sensörü düşük giriş", NULL, "Camshaft sensor low input", NULL, "凸轮轴传感器输入低", NULL },
    { 0x0343, W, "Eksantrik sensörü yüksek giriş", NULL, "Camshaft sensor high input", NULL, "凸轮轴传感器输入高", NULL },
    { 0x0351, W, "Ateşleme bobini A devresi (silindir 1-4)", "DIS bobin arızası", "Ignition coil A circuit (cylinders 1-4)", "DIS coil fault", "点火线圈A电路（1-4缸）", "DIS线圈故障" },
    { 0x0352, W, "Ateşleme bobini B devresi (silindir 2-3)", "DIS bobin arızası", "Ignition coil B circuit (cylinders 2-3)", "DIS coil fault", "点火线圈B电路（2-3缸）", "DIS线圈故障" },

    /* ---- P04xx: yardımcı emisyon kontrolü ---- */
    { 0x0400, W, "EGR akış arızası", NULL, "EGR flow fault", NULL, "废气再循环（EGR）流量故障", NULL },
    { 0x0401, W, "EGR akışı yetersiz", "EGR valfi karbonlanmış", "EGR flow insufficient", "EGR valve carboned up", "EGR流量不足", "EGR阀积碳" },
    { 0x0402, W, "EGR akışı aşırı", "EGR valfi açık kalmış", "EGR flow excessive", "EGR valve stuck open", "EGR流量过大", "EGR阀卡在打开状态" },
    { 0x0403, W, "EGR selenoid devresi", NULL, "EGR solenoid circuit", NULL, "EGR电磁阀电路", NULL },
    { 0x0404, W, "EGR aralık/performans", NULL, "EGR range/performance", NULL, "EGR范围/性能", NULL },
    { 0x0405, W, "EGR konum sensörü düşük", NULL, "EGR position sensor low", NULL, "EGR位置传感器低", NULL },
    { 0x0406, W, "EGR konum sensörü yüksek", NULL, "EGR position sensor high", NULL, "EGR位置传感器高", NULL },
    { 0x0410, W, "Sekonder hava enjeksiyon sistemi", NULL, "Secondary air injection system", NULL, "二次空气注入系统", NULL },
    { 0x0420, W, "Katalizör verimi eşik altında (Bank 1)", "Katalizör ömrü bitmiş, arka lambda", "Catalyst efficiency below threshold (Bank 1)", "Catalyst end of life, rear lambda", "催化转化器效率低于阈值（第一缸排）", "催化转化器寿命已尽、后氧传感器" },
    { 0x0421, W, "Isınma katalizörü verimi düşük (Bank 1)", NULL, "Heated catalyst efficiency low (Bank 1)", NULL, "加热催化转化器效率低（第一缸排）", NULL },
    { 0x0440, W, "Buhar emisyon (EVAP) sistemi arızası", "Yakıt depo kapağı", "Fuel vapor emission (EVAP) system fault", "Fuel tank cap", "燃油蒸汽排放（EVAP）系统故障", "燃油箱盖" },
    { 0x0441, W, "EVAP sistemi hatalı tahliye akışı", "Kanister valfi", "EVAP system incorrect purge flow", "Canister valve", "EVAP系统废气排放流量异常", "碳罐阀" },
    { 0x0442, W, "EVAP sistemi küçük kaçak", "Depo kapağı contası", "EVAP system small leak", "Tank cap gasket", "EVAP系统小泄漏", "油箱盖密封圈" },
    { 0x0443, W, "Kanister tahliye valfi devresi", "Kanister valfi / soket", "Canister purge valve circuit", "Canister valve / connector", "碳罐排放阀电路", "碳罐阀 / 插座" },
    { 0x0444, W, "Kanister tahliye valfi devresi açık", "Kanister valfi soketi", "Canister purge valve circuit open", "Canister valve connector", "碳罐排放阀电路开路", "碳罐阀插座" },
    { 0x0445, W, "Kanister tahliye valfi devresi kısa", NULL, "Canister purge valve circuit short", NULL, "碳罐排放阀电路短路", NULL },
    { 0x0446, W, "EVAP havalandırma kontrol devresi", NULL, "EVAP vent control circuit", NULL, "EVAP通风控制电路", NULL },
    { 0x0455, W, "EVAP sistemi büyük kaçak", "Depo kapağı açık/gevşek", "EVAP system large leak", "Tank cap open/loose", "EVAP系统大泄漏", "油箱盖开启/松动" },
    { 0x0460, I, "Yakıt seviye sensörü devresi", "Depo şamandırası", "Fuel level sensor circuit", "Tank float", "燃油量传感器电路", "油箱浮子" },
    { 0x0461, I, "Yakıt seviye sensörü aralık/performans", "Depo şamandırası", "Fuel level sensor range/performance", "Tank float", "燃油量传感器范围/性能", "油箱浮子" },
    { 0x0462, I, "Yakıt seviye sensörü düşük giriş", NULL, "Fuel level sensor low input", NULL, "燃油量传感器输入低", NULL },
    { 0x0463, I, "Yakıt seviye sensörü yüksek giriş", NULL, "Fuel level sensor high input", NULL, "燃油量传感器输入高", NULL },
    { 0x0480, W, "Radyatör fanı rölesi 1 kontrol devresi", "Fan rölesi / sigorta", "Radiator fan relay 1 control circuit", "Fan relay / fuse", "散热器风扇继电器1控制电路", "风扇继电器 / 保险丝" },
    { 0x0481, W, "Radyatör fanı rölesi 2 kontrol devresi", "Fan rölesi / sigorta", "Radiator fan relay 2 control circuit", "Fan relay / fuse", "散热器风扇继电器2控制电路", "风扇继电器 / 保险丝" },
    { 0x0482, W, "Radyatör fanı rölesi 3 kontrol devresi", NULL, "Radiator fan relay 3 control circuit", NULL, "散热器风扇继电器3控制电路", NULL },

    /* ---- P05xx: hız, rölanti, yardımcı girişler ---- */
    { 0x0500, W, "Araç hız sensörü (VSS) arızası", "Şanzıman hız sensörü / kablo", "Vehicle speed sensor (VSS) fault", "Transmission speed sensor / wiring", "车速传感器（VSS）故障", "变速箱车速传感器 / 线束" },
    { 0x0501, W, "Araç hız sensörü aralık/performans", NULL, "Vehicle speed sensor range/performance", NULL, "车速传感器范围/性能", NULL },
    { 0x0502, W, "Araç hız sensörü düşük giriş", NULL, "Vehicle speed sensor low input", NULL, "车速传感器输入低", NULL },
    { 0x0505, W, "Rölanti kontrol sistemi arızası", "Rölanti motoru (IAC), kirli kelebek", "Idle speed control system fault", "Idle speed motor (IAC), dirty throttle", "怠速控制系统故障", "怠速电机（IAC）、节气门脏污" },
    { 0x0506, W, "Rölanti devri beklenenden düşük", "Kirli kelebek gövdesi / IAC", "Idle speed below expected", "Dirty throttle body / IAC", "怠速低于预期", "节气门体脏污 / IAC" },
    { 0x0507, W, "Rölanti devri beklenenden yüksek", "Vakum kaçağı / IAC", "Idle speed above expected", "Vacuum leak / IAC", "怠速高于预期", "真空泄漏 / IAC" },
    { 0x0520, C, "Yağ basınç sensörü/müşiri devresi", "Yağ seviyesini hemen kontrol et", "Oil pressure sensor/sender circuit", "Check oil level immediately", "机油压力传感器/变送器电路", "立即检查机油量" },
    { 0x0521, C, "Yağ basıncı aralık/performans", "Yağ seviyesi / yağ pompası", "Oil pressure range/performance", "Oil level / oil pump", "机油压力范围/性能", "机油量 / 机油泵" },
    { 0x0522, C, "Yağ basınç sensörü düşük voltaj", NULL, "Oil pressure sensor low voltage", NULL, "机油压力传感器低电压", NULL },
    { 0x0523, W, "Yağ basınç sensörü yüksek voltaj", NULL, "Oil pressure sensor high voltage", NULL, "机油压力传感器高电压", NULL },
    { 0x0530, I, "Klima gaz basınç sensörü devresi", NULL, "A/C refrigerant pressure sensor circuit", NULL, "空调制冷剂压力传感器电路", NULL },
    { 0x0532, I, "Klima gaz basınç sensörü düşük", "Klima gazı eksik / sensör", "A/C refrigerant pressure sensor low", "Low refrigerant / sensor", "空调制冷剂压力传感器低", "制冷剂不足 / 传感器" },
    { 0x0533, I, "Klima gaz basınç sensörü yüksek", "Sensör / kondenser tıkalı", "A/C refrigerant pressure sensor high", "Sensor / clogged condenser", "空调制冷剂压力传感器高", "传感器 / 冷凝器堵塞" },
    { 0x0560, W, "Sistem voltajı arızası", "Akü / şarj sistemi", "System voltage fault", "Battery / charging system", "系统电压故障", "电池 / 充电系统" },
    { 0x0562, W, "Sistem voltajı düşük", "Alternatör / akü / kutup başı", "System voltage low", "Alternator / battery / terminal", "系统电压低", "发电机 / 电池 / 端子" },
    { 0x0563, W, "Sistem voltajı yüksek", "Alternatör konjektörü (regülatör)", "System voltage high", "Alternator regulator (control unit)", "系统电压高", "发电机调压器" },

    /* ---- P06xx: ECU ve çıkış devreleri ---- */
    { 0x0600, W, "Seri iletişim hattı arızası", NULL, "Serial communication line fault", NULL, "串行通信线路故障", NULL },
    { 0x0601, C, "ECU hafıza (ROM) toplam kontrol hatası", "Motor beyni arızası", "ECU memory (ROM) checksum fault", "Engine ECU fault", "ECU内存（ROM）校验和错误", "发动机ECU故障" },
    { 0x0602, C, "ECU programlama hatası", "ECU yazılımı", "ECU programming fault", "ECU firmware", "ECU编程错误", "ECU固件" },
    { 0x0603, W, "ECU canlı hafıza (KAM) hatası", "Akü söküldüyse normal olabilir", "ECU live memory (KAM) fault", "Normal after battery disconnect", "ECU活性内存（KAM）故障", "电池断开后可能属正常" },
    { 0x0604, C, "ECU RAM hatası", "Motor beyni arızası", "ECU RAM fault", "Engine ECU fault", "ECU RAM故障", "发动机ECU故障" },
    { 0x0605, C, "ECU ROM hatası", "Motor beyni arızası", "ECU ROM fault", "Engine ECU fault", "ECU ROM故障", "发动机ECU故障" },
    { 0x0606, C, "ECU işlemci arızası", "Motor beyni arızası", "ECU processor fault", "Engine ECU fault", "ECU处理器故障", "发动机ECU故障" },
    { 0x0645, I, "Klima kompresör rölesi kontrol devresi", NULL, "A/C compressor relay control circuit", NULL, "空调压缩机继电器控制电路", NULL },
    { 0x0650, I, "Arıza lambası (MIL) kontrol devresi", "Gösterge / kablo", "Malfunction indicator (MIL) control circuit", "Gauge / wiring", "故障指示灯（MIL）控制电路", "仪表 / 线束" },
    { 0x0654, I, "Motor devri çıkış sinyali devresi", "Devir saati kablosu", "Engine speed output signal circuit", "Tachometer wiring", "发动机转速输出信号电路", "转速表线束" },
    { 0x0660, W, "Emme manifoldu ayar valfi (IMT) devresi", "IMT valfi (16V motor)", "Intake manifold temperature (IMT) valve circuit", "IMT valve (16V engine)", "进气歧管温度（IMT）阀电路", "IMT阀（16V发动机）" },

    /* ---- P07xx: otomatik şanzıman (Kalos AT) ---- */
    { 0x0700, W, "Şanzıman kontrol sistemi arızası", "Şanzıman beyninde kod var", "Transmission control system fault", "Code in transmission ECU", "变速箱控制系统故障", "变速箱ECU中有故障码" },
    { 0x0705, W, "Vites konum (PRNDL) sensörü devresi", NULL, "Gear position (PRNDL) sensor circuit", NULL, "档位位置（PRNDL）传感器电路", NULL },
    { 0x0710, W, "Şanzıman yağ sıcaklık sensörü devresi", NULL, "Transmission fluid temperature sensor circuit", NULL, "变速箱油温传感器电路", NULL },
    { 0x0715, W, "Şanzıman giriş mili hız sensörü", NULL, "Transmission input shaft speed sensor", NULL, "变速箱输入轴转速传感器", NULL },
    { 0x0720, W, "Şanzıman çıkış mili hız sensörü", NULL, "Transmission output shaft speed sensor", NULL, "变速箱输出轴转速传感器", NULL },
    { 0x0730, W, "Yanlış dişli oranı", "Şanzıman yağı / kavrama", "Incorrect gear ratio", "Transmission fluid / clutch", "档位比错误", "变速箱油 / 离合器" },
    { 0x0740, W, "Tork konvertörü kilitleme devresi", NULL, "Torque converter clutch circuit", NULL, "扭矩转换器锁止电路", NULL },
    { 0x0750, W, "Vites selenoidi A arızası", NULL, "Gear solenoid A fault", NULL, "档位电磁阀A故障", NULL },
    { 0x0755, W, "Vites selenoidi B arızası", NULL, "Gear solenoid B fault", NULL, "档位电磁阀B故障", NULL },

    /* ---- P1xxx: GM-Daewoo (Aveo/Kalos T200) üretici kodları ---- */
    { 0x1106, W, "MAP sensörü devresi aralıklı yüksek voltaj", "MAP soketi / kablo teması", "MAP sensor circuit intermittent high voltage", "MAP connector / wiring contact", "MAP传感器电路间歇高电压", "MAP插座 / 线束接触" },
    { 0x1107, W, "MAP sensörü devresi aralıklı düşük voltaj", "MAP soketi / kablo teması", "MAP sensor circuit intermittent low voltage", "MAP connector / wiring contact", "MAP传感器电路间歇低电压", "MAP插座 / 线束接触" },
    { 0x1111, W, "Emme havası sıcaklık sensörü aralıklı yüksek", "IAT soketi gevşek", "Intake air temperature sensor intermittent high", "Loose IAT connector", "进气温度传感器间歇高", "IAT插座松动" },
    { 0x1112, W, "Emme havası sıcaklık sensörü aralıklı düşük", "IAT kablosu kısa devre", "Intake air temperature sensor intermittent low", "IAT wiring short circuit", "进气温度传感器间歇低", "IAT线束短路" },
    { 0x1114, W, "Hararet sensörü devresi aralıklı düşük", "Hararet müşiri / soket", "Coolant sensor circuit intermittent low", "Coolant sender / connector", "冷却液传感器电路间歇低", "水温传感器 / 插座" },
    { 0x1115, W, "Hararet sensörü devresi aralıklı yüksek", "Hararet müşiri / soket", "Coolant sensor circuit intermittent high", "Coolant sender / connector", "冷却液传感器电路间歇高", "水温传感器 / 插座" },
    { 0x1121, W, "Gaz kelebeği sensörü aralıklı yüksek voltaj", "TPS aşınması", "Throttle position sensor intermittent high voltage", "TPS wear", "节气门传感器间歇高电压", "TPS磨损" },
    { 0x1122, W, "Gaz kelebeği sensörü aralıklı düşük voltaj", "TPS aşınması", "Throttle position sensor intermittent low voltage", "TPS wear", "节气门传感器间歇低电压", "TPS磨损" },
    { 0x1133, W, "Ön O2 sensörü yetersiz zengin/fakir geçiş", "Yaşlanmış lambda sondası", "Front O2 sensor insufficient rich/lean switching", "Aged lambda sensor", "前氧传感器贫富气切换不足", "氧传感器老化" },
    { 0x1134, W, "Ön O2 sensörü geçiş süresi oranı hatalı", "Yavaş lambda sondası", "Front O2 sensor switching time ratio fault", "Slow lambda sensor", "前氧传感器切换时间比错误", "氧传感器响应慢" },
    { 0x1167, W, "Yakıt kesmede ön O2 sensörü yüksek voltaj", "Enjektör kaçırma / lambda", "Front O2 sensor high voltage at fuel cut", "Injector leakage / lambda", "燃油切断时前氧传感器高电压", "喷油器泄漏 / 氧传感器" },
    { 0x1171, W, "Tam gazda ön O2 sensörü düşük (fakir)", "Yakıt pompası / filtre zayıf", "Front O2 sensor low (lean) at wide-open throttle", "Weak fuel pump / filter", "全开节气门时前氧传感器低（偏贫）", "燃油泵 / 滤清器弱" },
    { 0x1230, C, "Yakıt pompası rölesi devresi düşük voltaj", "Röle / kablo arızası", "Fuel pump relay circuit low voltage", "Relay / wiring fault", "燃油泵继电器电路低电压", "继电器 / 线束故障" },
    { 0x1231, C, "Yakıt pompası rölesi devresi yüksek voltaj", "Röle arızası", "Fuel pump relay circuit high voltage", "Relay fault", "燃油泵继电器电路高电压", "继电器故障" },
    { 0x1320, W, "Krank sensörü varyasyonu öğrenilmedi", "Krank öğrenme prosedürü gerekli", "Crank sensor variation not learned", "Crank learning procedure required", "曲轴传感器变化未学习", "需要执行曲轴学习程序" },
    { 0x1321, W, "Krank tetik dişlisi performans hatası", "Dişli hasarı / sensör boşluğu", "Crank trigger wheel performance fault", "Tooth damage / sensor gap", "曲轴触发齿轮性能故障", "齿轮损坏 / 传感器间隙" },
    { 0x1336, W, "Krank sistemi varyasyonu öğrenilmedi", "ECU/sensör değişimi sonrası öğrenme", "Crank system variation not learned", "Learning after ECU/sensor change", "曲轴系统变化未学习", "ECU/传感器更换后需重新学习" },
    { 0x1380, I, "Tekleme algılandı, bozuk yol verisi yok", "ABS sinyali yok", "Misfire detected, no ABS data", "No ABS signal", "检测到断火，无ABS数据", "无ABS信号" },
    { 0x1385, I, "Teker hız sensörü devresi (bozuk yol)", "ABS sensörü / kablo", "Wheel speed sensor circuit (no ABS data)", "ABS sensor / wiring", "轮速传感器电路（无ABS数据）", "ABS传感器 / 线束" },
    { 0x1391, I, "Bozuk yol sensörü performans hatası", NULL, "Wheel speed sensor performance fault", NULL, "轮速传感器性能故障", NULL },
    { 0x1402, W, "EGR akışı yetersiz", "EGR valfi karbonlanma", "EGR flow insufficient", "EGR valve carbon buildup", "EGR流量不足", "EGR阀积碳" },
    { 0x1403, W, "EGR selenoid kontrol devresi arızası", "EGR soketi / valf", "EGR solenoid control circuit fault", "EGR connector / valve", "EGR电磁阀控制电路故障", "EGR插座 / 阀" },
    { 0x1404, W, "EGR kapalı konum performans hatası", "EGR valfi açık kalmış", "EGR closed position performance fault", "EGR valve stuck open", "EGR关闭位置性能故障", "EGR阀卡在打开状态" },
    { 0x1504, W, "Şanzıman beyni iletişim performansı", "Yalnız otomatik vites", "Transmission ECU communication performance", "Automatic transmission only", "变速箱ECU通信性能", "仅自动变速箱" },
    { 0x1511, W, "Rölanti kontrol motoru devresi arızası", "Rölanti motoru / soket", "Idle speed control motor circuit fault", "Idle motor / connector", "怠速控制电机电路故障", "怠速电机 / 插座" },
    { 0x1512, W, "Rölanti kontrol sistemi arızası", "Kirli kelebek / rölanti motoru", "Idle speed control system fault", "Dirty throttle / idle motor", "怠速控制系统故障", "节气门脏污 / 怠速电机" },
    { 0x1513, W, "Rölanti kontrol sistemi performans hatası", "Kelebek temizliği + adaptasyon", "Idle speed control system performance fault", "Throttle cleaning + adaptation", "怠速控制系统性能故障", "节气门清洁 + 适应" },
    { 0x1601, W, "Şanzıman beyniyle iletişim kayıp", "Yalnız otomatik vites", "Transmission ECU communication lost", "Automatic transmission only", "变速箱ECU通信丢失", "仅自动变速箱" },
    { 0x1607, W, "ECU kontak kapalı zamanlayıcı hatası", "ECU iç arızası", "ECU key-off timer fault", "Internal ECU fault", "ECU点火关闭定时器故障", "ECU内部故障" },
    { 0x1610, W, "Ana röle devresi yüksek voltaj", "Ana röle arızası", "Main relay circuit high voltage", "Main relay fault", "主继电器电路高电压", "主继电器故障" },
    { 0x1611, W, "Ana röle devresi düşük voltaj", "Ana röle / sigorta", "Main relay circuit low voltage", "Main relay / fuse", "主继电器电路低电压", "主继电器 / 保险丝" },
    { 0x1626, C, "İmmobilizer yakıt izin sinyali alınmadı", "Anahtar çipi / anten halkası", "Immobilizer fuel enable signal not received", "Key chip / antenna ring", "无法接收防盗锁燃油使能信号", "钥匙芯片 / 天线环" },
    { 0x1628, C, "İmmobilizer iletişimi yok", "İmmobilizer modülü / kablo", "Immobilizer communication lost", "Immobilizer module / wiring", "防盗锁通信中断", "防盗锁模块 / 线束" },
    { 0x1629, W, "İmmobilizer yakıt izin sinyali hatalı", "Anahtar programlama", "Immobilizer fuel enable signal fault", "Key programming", "防盗锁燃油使能信号错误", "钥匙编程" },
    { 0x1631, C, "İmmobilizerden geçersiz veri alındı", "Kodlanmamış anahtar / ECU", "Invalid data from immobilizer", "Unprogrammed key / ECU", "防盗锁返回无效数据", "未编程钥匙 / ECU" },
    { 0x1650, I, "Servis lambası (SVS) devresi yüksek voltaj", "Gösterge / kablo", "Service lamp (SVS) circuit high voltage", "Gauge / wiring", "服务灯（SVS）电路高电压", "仪表 / 线束" },
    { 0x1651, I, "Servis lambası (SVS) devresi düşük voltaj", "Gösterge / kablo", "Service lamp (SVS) circuit low voltage", "Gauge / wiring", "服务灯（SVS）电路低电压", "仪表 / 线束" },
    { 0x1655, C, "ECU iç performans hatası", "Motor beyni arızası", "ECU internal performance fault", "Engine ECU fault", "ECU内部性能故障", "发动机ECU故障" },
    { 0x1660, I, "Arıza lambası devresi yüksek voltaj", "Gösterge / kablo", "Malfunction indicator circuit high voltage", "Gauge / wiring", "故障指示灯电路高电压", "仪表 / 线束" },
    { 0x1661, I, "Arıza lambası devresi düşük voltaj", "Gösterge / kablo", "Malfunction indicator circuit low voltage", "Gauge / wiring", "故障指示灯电路低电压", "仪表 / 线束" },

    /* ---- P2xxx: genel (yeni nesil) ---- */
    { 0x2096, W, "Katalizör sonrası yakıt düzeltme çok fakir", "Egzoz kaçağı, arka lambda", "Post-catalyst fuel trim too lean", "Exhaust leak, rear lambda", "催化转化器后燃油修正过稀", "排气泄漏、后氧传感器" },
    { 0x2097, W, "Katalizör sonrası yakıt düzeltme çok zengin", NULL, "Post-catalyst fuel trim too rich", NULL, "催化转化器后燃油修正过浓", NULL },
    { 0x2177, W, "Rölanti dışında karışım çok fakir", "Vakum kaçağı / yakıt basıncı", "Mixture too lean outside idle", "Vacuum leak / fuel pressure", "非怠速时混合气过稀", "真空泄漏 / 燃油压力" },
    { 0x2187, W, "Rölantide karışım çok fakir", "Vakum kaçağı, PCV hortumu", "Mixture too lean at idle", "Vacuum leak, PCV hose", "怠速时混合气过稀", "真空泄漏、PCV管路" },
    { 0x2188, W, "Rölantide karışım çok zengin", NULL, "Mixture too rich at idle", NULL, "怠速时混合气过浓", NULL },
    { 0x2195, W, "Ön O2 sensörü sürekli fakir gösteriyor", NULL, "Front O2 sensor permanently lean", NULL, "前氧传感器持续偏贫", NULL },
    { 0x2196, W, "Ön O2 sensörü sürekli zengin gösteriyor", NULL, "Front O2 sensor permanently rich", NULL, "前氧传感器持续偏浓", NULL },
};

#undef I
#undef W
#undef C

static const struct {
    uint16_t lo, hi;
    const char *system_tr;
    const char *system_en;
    const char *system_zh;
    const char *desc_tr;
    const char *desc_en;
    const char *desc_zh;
} s_groups[] = {
    { 0x0000, 0x00FF, "Yakıt/Hava", "Fuel/Air", "燃油/空气", "Yakıt-hava ölçümü ve yardımcı emisyon", "Fuel-air measurement and supplemental emission", "燃油-空气测量及辅助排放" },
    { 0x0100, 0x01FF, "Yakıt/Hava", "Fuel/Air", "燃油/空气", "Yakıt ve hava ölçümü arızası", "Fuel and air measurement fault", "燃油和空气测量故障" },
    { 0x0200, 0x02FF, "Yakıt", "Fuel", "燃油", "Yakıt / enjektör devresi arızası", "Fuel / injector circuit fault", "燃油 / 喷油器电路故障" },
    { 0x0300, 0x03FF, "Ateşleme", "Ignition", "点火", "Ateşleme sistemi veya tekleme arızası", "Ignition system or misfire fault", "点火系统或断火故障" },
    { 0x0400, 0x04FF, "Emisyon", "Emission", "排放", "Yardımcı emisyon kontrol arızası", "Supplemental emission control fault", "辅助排放控制故障" },
    { 0x0500, 0x05FF, "Rölanti/Hız", "Idle/Speed", "怠速/车速", "Araç hızı, rölanti veya yardımcı giriş", "Vehicle speed, idle or auxiliary input", "车速、怠速或辅助输入" },
    { 0x0600, 0x06FF, "ECU", "ECU", "ECU", "Motor beyni veya çıkış devresi arızası", "Engine ECU or output circuit fault", "发动机ECU或输出电路故障" },
    { 0x0700, 0x09FF, "Şanzıman", "Transmission", "变速箱", "Şanzıman arızası", "Transmission fault", "变速箱故障" },
    { 0x1000, 0x1FFF, "Üretici", "OEM", "厂商", "GM/Daewoo üreticiye özel motor kodu", "GM/Daewoo OEM-specific engine code", "GM/Daewoo厂商专用发动机码" },
    { 0x2000, 0x2FFF, "Motor", "Engine", "发动机", "Yakıt/hava veya emisyon arızası (genel)", "Fuel/air or emission fault (general)", "燃油/空气或排放故障（通用）" },
    { 0x3000, 0x3FFF, "Motor", "Engine", "发动机", "Motor kontrol arızası (üretici/genel)", "Engine control fault (OEM/general)", "发动机控制故障（厂商/通用）" },
};

static const char *pick_tr_en_zh(const char *tr, const char *en, const char *zh)
{
    switch (i18n_get_lang()) {
    case I18N_LANG_EN: return en;
    case I18N_LANG_ZH: return zh;
    default:           return tr;
    }
}

static const char *row_system(uint16_t code)
{
    for (size_t i = 0; i < sizeof(s_groups) / sizeof(s_groups[0]); i++) {
        if (code >= s_groups[i].lo && code <= s_groups[i].hi) {
            return pick_tr_en_zh(s_groups[i].system_tr, s_groups[i].system_en, s_groups[i].system_zh);
        }
    }
    return pick_tr_en_zh("Motor", "Engine", "发动机");
}

void dtc_db_lookup(uint16_t code, dtc_info_t *out)
{
    uint16_t num = code & 0x3FFF;
    unsigned sys = code >> 14;   /* 0=P 1=C 2=B 3=U */

    out->hint = NULL;
    out->known = false;
    out->sev = DTC_SEV_WARN;
    out->oem = (num & 0x3000) == 0x1000 || (num & 0x3000) == 0x3000;

    if (sys == 0) {
        for (size_t i = 0; i < sizeof(s_rows) / sizeof(s_rows[0]); i++) {
            if (s_rows[i].code == num) {
                out->desc = pick_tr_en_zh(s_rows[i].desc_tr, s_rows[i].desc_en, s_rows[i].desc_zh);
                if (s_rows[i].hint_tr != NULL) {
                    out->hint = pick_tr_en_zh(s_rows[i].hint_tr, s_rows[i].hint_en, s_rows[i].hint_zh);
                }
                out->sev = (dtc_sev_t)s_rows[i].sev;
                out->system = row_system(num);
                out->known = true;
                return;
            }
        }
        out->system = row_system(num);
        out->desc = pick_tr_en_zh("Motor kontrol arızası (genel)", "Engine control fault (general)", "发动机控制故障（通用）");
        for (size_t i = 0; i < sizeof(s_groups) / sizeof(s_groups[0]); i++) {
            if (num >= s_groups[i].lo && num <= s_groups[i].hi) {
                out->desc = pick_tr_en_zh(s_groups[i].desc_tr, s_groups[i].desc_en, s_groups[i].desc_zh);
                break;
            }
        }
        return;
    }

    switch (sys) {
    case 1:
        out->system = pick_tr_en_zh("Şasi", "Chassis", "底盘");
        out->desc = pick_tr_en_zh("Şasi arızası (ABS / fren / direksiyon)", "Chassis fault (ABS / brakes / steering)", "底盘故障（ABS / 制动 / 转向）");
        out->hint = pick_tr_en_zh("ABS beyni ile detaylı tarama gerekli", "Full scan with the ABS module required", "需要使用ABS模块进行详细扫描");
        break;
    case 2:
        out->system = pick_tr_en_zh("Gövde", "Body", "车身");
        out->desc = pick_tr_en_zh("Gövde arızası (hava yastığı / klima / konfor)", "Body fault (airbag / climate / comfort)", "车身故障（气囊 / 空调 / 舒适）");
        out->hint = pick_tr_en_zh("Hava yastığı ise servise götür", "If it is the airbag, take it to a service shop", "如果是气囊，请送到服务点");
        break;
    default:
        out->system = pick_tr_en_zh("Ağ", "Network", "网络");
        out->desc = pick_tr_en_zh("Modüller arası iletişim arızası", "Inter-module communication fault", "模块间通信故障");
        out->hint = pick_tr_en_zh("Soket, şase ve akü voltajını kontrol et", "Check connectors, grounds and battery voltage", "检查插座、接地和电池电压");
        break;
    }
}
