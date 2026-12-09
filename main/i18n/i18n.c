#include "i18n.h"
#include "app_log.h"
#include "nvs.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#define NVS_NS   "i18n"
#define NVS_KEY  "lang"

/* English — fallback language for anything not yet translated. */
static const char *const s_en[] = {
    /* --- common --- */
    "ON", "OFF", "NO DATA", "CONNECTED", "LINKING",
    "TAP TO RETRY", "TAP TO SCAN",
    "WiFi adapter", "BLE adapter", "No adapter",
    "SCAN", "LINK", "ELM", "PIDS",

    /* --- settings --- */
    "SETTINGS", "Units", "Link", "Auto",
    "Centre", "Clock", "Profile", "Language",
    "RPM", "SPEED",
    "BATTERY CALIBRATION", "RESET", "DONE", "no reading yet",
    "Scanning", "Connecting", "ELM init",
    "PID discovery", "Ready", "Error", "Disconnected",

    /* --- dashboard --- */
    "Coolant", "Oil", "Battery",
    "%u FAULT",

    /* --- live data grid --- */
    "Throttle", "Load", "Intake",
    "Timing", "Fuel",

    "MAP", "MAF", "STFT", "LTFT", "O2 S1", "O2 S2",

    /* --- gyroscope --- */
    "Park the car on level ground,\nengine may run, don't move.",
    "START",
    "Calibration cleared.\nAssumes vertical mount.",
    "CALIBRATION", "CLOSE", "DELETE",
    "RESET", "CALIBRATE",
    "TILT", "G-FORCE",
    "Measuring...\nDon't move.",
    "Calibrated.\nAuto-heals on forward driving.", "DONE",
    "Movement detected.\nTry again when parked.", "RETRY",
    "No sensor", "Not calibrated", "Stopped",
    "Speed compensation on",
    "TILT %d°  MAX %d°/%d°", "MAX %.2f g",
    "PITCH", "G-LONG",
    "ROLL", "G-LAT",

    /* --- home --- */
    "Select mode", "Vehicle data", "Navigation", "Acceleration",
    "Switching...",

    /* --- splash --- */
    "SMART VEHICLE SYSTEM", "OBD  |  NAV  |  SENSOR",

    /* --- clock --- */
    "CLOCK NOT SET", "Pair the phone in NAV mode",
    "SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT",
    "JAN", "FEB", "MAR", "APR", "MAY", "JUN",
    "JUL", "AUG", "SEP", "OCT", "NOV", "DEC",

    /* --- DTC --- */
    "STORED+", "STORED", "PENDING",
    "CRITICAL", "INFO", "WARNING",
    "SCANNING", "DELETING", "READY", "NO RESPONSE",
    "CLEARED", "ERROR", "MIL ON", "CLEAN", "FAULT",
    "Scanning ECU, please wait", "Clearing codes...", "ECU no response - try again",
    "Could not clear: ignition ON, engine OFF",
    "Tap TARA to scan", "No adapter",
    "From history  •  Scan #%u", "Not connected",
    "MIL %s", "Checking %u/%u", "MIL for %ld km", "Clear for %ld km",
    "FROZEN DATA (at fault)\n", "RPM %.0f rpm   ", "Speed %.0f %s",
    "Coolant %.0f%s   ", "Load %%%.0f   ", "MAP %.0f kPa",
    "\nFuel trim K %+.0f%%  U %+.0f%%", "%s  •  %s  •  %s%s", "  •  GM/Daewoo",
    "Possible cause: %s", "Not in table: group description", "Seen in %u scan(s), first #%u",
    "No stored fault", "%u scans  •  %u clears (last #%u)", "%u scans  •  %u distinct codes",
    "  •  cleared",
    "%u hits  •  #%u%s",
    "Clear fault codes?", "Ignition ON, engine OFF.\nFrozen data and readiness monitors are also reset; don't clear right before inspection.",
    "Clear fault history?", "All fault history stored on device is permanently deleted. Faults in the car are not affected.",
    "FAULT HISTORY", "CLEAR HISTORY", "CANCEL", "CLEAR",
    "CLOSE", "SCAN", "No stored fault code", "CLEAR",

    /* --- navigation --- */
    "STRAIGHT AHEAD", "TURN LEFT", "TURN RIGHT", "KEEP LEFT",
    "KEEP RIGHT", "U-TURN", "ROUNDABOUT", "ARRIVAL",
    "ARRIVAL", "REMAINING", "SPEED", "MENU",
    "Phone not connected", "Waiting for AURA Bridge app", "No route",
    "Start navigation on phone",
    "No connection", "Data stale", "Phone connected", "Phone connected - DEMO",
    "TRAFFIC", "heavy", "CAUTION",
    "MENU",
    "OBD connection closing",

    /* --- map / trip --- */
    "all", "ALL", "Waiting for map",
    "ROUTE", "Recorded once route starts", "DURATION", "AVG SPEED",
    "%u min", "%u h %02u min",

    /* --- roll --- */
    "MENU", "NO SIGNAL", "Accuracy ~%.1f %s",
    "phone GPS", "ECU speed", "Awaiting GPS fix", "Waiting for phone or OBD",
    "GPS %d sats",
    "GPS off", "%.1f Hz", "%.1f Hz", "OBD %d",
    "Pitch %.1f°", "Recording to phone", "Phone connected", "Waiting for phone",
};

static const char *const s_tr[] = {
    /* --- common --- */
    "AÇIK", "KAPALI", "VERİ YOK", "BAĞLI", "BAĞLANIYOR",
    "TEKRAR DENE", "TARA",
    "WiFi adaptörü", "BLE adaptörü", "Adaptör bağlı değil",
    "TARA", "BAĞLANTI", "ELM", "PID",

    /* --- settings --- */
    "AYARLAR", "Birimler", "Bağlantı", "Otomatik",
    "Orta", "Saat", "Profil", "Dil",
    "DEVİR", "HIZ",
    "AKÜ KALİBRASYONU", "SIFIRLA", "TAMAM", "henüz okuma yok",
    "Taranıyor", "Bağlanıyor", "ELM başlangıcı",
    "PID taraması", "Hazır", "Hata", "Bağlantı yok",

    /* --- dashboard --- */
    "Su", "Yağ", "Akü",
    "%u ARIZA",

    /* --- live data grid --- */
    "Gaz kelebeği", "Yük", "Emme",
    "Zamanlama", "Yakıt",

    "MAP", "MAF", "STFT", "LTFT", "O2 S1", "O2 S2",

    /* --- gyroscope --- */
    "Aracı düz zemine park edin,\nmotor çalışabilir, kıpırdamayın.",
    "BAŞLAT",
    "Kalibrasyon silindi.\nDikey montaj varsayılıyor.",
    "KALİBRASYON", "KAPAT", "SİL",
    "SIFIRLA", "KALİBRE",
    "EĞİM", "G-METRE",
    "Ölçülüyor...\nKıpırdamayın.",
    "Kalibre edildi.\nİleri yön sürüşte otomatik\niyileştirilir.", "TAMAM",
    "Hareket algılandı.\nAraç dururken tekrar deneyin.", "TEKRAR",
    "Sensör yok", "Kalibre edilmedi", "Duruyor",
    "Hız telafisi açık",
    "EĞİM %d°  MAKS %d°/%d°", "MAKS %.2f g",
    "PITCH", "G-DİKEY",
    "ROLL", "G-YANAL",

    /* --- home --- */
    "Mod seçin", "Araç verisi", "Navigasyon", "Hızlanma",
    "Geçiliyor...",

    /* --- splash --- */
    "AKILLI ARAÇ SİSTEMİ", "OBD  |  NAV  |  SENSÖR",

    /* --- clock --- */
    "SAAT AYARLANMADI", "NAV modunda telefonu bağlayın",
    "PAZAR", "PAZARTESİ", "SALI", "ÇARŞAMBA", "PERŞEMBE", "CUMA", "CUMARTESİ",
    "OCAK", "ŞUBAT", "MART", "NİSAN", "MAYIS", "HAZİRAN",
    "TEMMUZ", "AĞUSTOS", "EYLÜL", "EKİM", "KASIM", "ARALIK",

    /* --- DTC --- */
    "KAYITLI+", "KAYITLI", "BEKLEYEN",
    "KRİTİK", "BİLGİ", "UYARI",
    "TARAMA", "SİLME", "HAZIR", "YANIT YOK",
    "SİLİNDİ", "HATA", "MIL AÇIK", "TEMİZ", "ARIZA",
    "ECU taranıyor, lütfen bekleyin", "Kodlar siliniyor...", "ECU yanıt vermedi - tekrar dene",
    "Silinemedi: kontak açık, motor kapalı olmalı",
    "Taramak için TARA'ya dokun", "Adaptör bağlı değil",
    "Kayıttan  •  Tarama #%u", "Bağlantı yok",
    "MIL %s", "Hazırlık %u/%u", "MIL ile %ld km", "Silmeden beri %ld km",
    "DONMUŞ VERİ (arıza anı)\n", "Devir %.0f rpm   ", "Hız %.0f %s",
    "Su %.0f%s   ", "Yük %%%.0f   ", "MAP %.0f kPa",
    "\nYakıt düzeltme K %+.0f%%  U %+.0f%%", "%s  •  %s  •  %s%s", "  •  GM/Daewoo",
    "Olası neden: %s", "Kod tabloda yok: grup açıklaması", "Kayıt: %u taramada görüldü, ilk #%u",
    "Kayıtlı arıza yok", "%u tarama  •  %u silme (son #%u)", "%u tarama  •  %u farklı kod",
    "  •  silindi",
    "%u kez  •  #%u%s",
    "Arıza kodları silinsin mi?", "Kontak AÇIK, motor KAPALI olmalı.\nDonmuş veri ve hazırlık monitörleri de sıfırlanır; muayeneden hemen önce silmeyin.",
    "Arıza kaydı silinsin mi?", "Cihazda saklanan tüm arıza geçmişi kalıcı olarak silinir. Araçtaki kodlar etkilenmez.",
    "ARIZA GEÇMİŞİ", "KAYDI SİL", "VAZGEÇ", "SİL",
    "KAPAT", "TARA", "  Kayıtlı arıza kodu yok", "SİL",

    /* --- navigation --- */
    "DÜZ DEVAM", "SOLA DÖN", "SAĞA DÖN", "HAFİF SOLA",
    "HAFİF SAĞA", "U DÖNÜŞÜ", "DÖNEL KAVŞAK", "VARIŞ",
    "VARIŞ", "KALAN", "HIZ", "MENÜ",
    "Telefon bağlı değil", "AURA Köprü uygulaması bekleniyor", "Rota yok",
    "Telefonda navigasyonu başlatın",
    "Bağlantı yok", "Veri eski", "Telefon bağlı", "Telefon bağlı - DEMO",
    "TRAFİK", "yoğun", "DİKKAT",
    "MENÜ",
    "OBD bağlantısı kapatılıyor",

    /* --- map / trip --- */
    "tümü", "TÜMÜ", "Harita bekleniyor",
    "ROTA", "Rota başlayınca kaydedilir", "SÜRE", "ORT. HIZ",
    "%u dk", "%u sa %02u dk",

    /* --- roll --- */
    "MENÜ", "SİNYAL YOK", "doğruluk ~%.1f %s",
    "telefon GPS", "ECU hızı", "GPS fix bekleniyor", "Telefon veya OBD bekleniyor",
    "GPS %d uydu",
    "GPS yok", "%.1f Hz", "%.1f Hz", "OBD %d",
    "Eğim %.1f°", "Telefona kaydediliyor", "Telefon bağlı", "Telefon bekleniyor",
};

static const char *const s_zh[] = {
    /* --- common --- */
    "开", "关", "无数据", "已连接", "连接中",
    "点按重试", "点按扫描",
    "WiFi 适配器", "BLE 适配器", "未连接适配器",
    "扫描", "连接", "ELM", "PID",

    /* --- settings --- */
    "设置", "单位", "连接", "自动",
    "中心", "时钟", "程序", "语言",
    "转速", "速度",
    "电池校准", "复位", "完成", "暂无读数",
    "扫描中", "连接中", "ELM 初始化",
    "PID 发现", "就绪", "错误", "未连接",

    /* --- dashboard --- */
    "冷却液", "机油", "电池",
    "%u 故障",

    /* --- live data grid --- */
    "节气门", "负载", "进气",
    "点火正时", "燃油",

    "MAP", "MAF", "STFT", "LTFT", "O2 S1", "O2 S2",

    /* --- gyroscope --- */
    "将车辆停在平地上，\n发动机可运转，请勿移动。",
    "开始",
    "校准已清除。\n假定为垂直安装。",
    "校准", "关闭", "删除",
    "复位", "校准",
    "倾斜", "加速度",
    "测量中...\n请勿移动。",
    "已校准。\n前进时自动修复。", "完成",
    "检测到移动。\n停车时重试。", "重试",
    "无传感器", "未校准", "停止",
    "速度补偿已开",
    "倾斜 %d°  最大 %d°/%d°", "最大 %.2f g",
    "俯仰", "纵向g",
    "翻滚", "侧向g",

    /* --- home --- */
    "选择模式", "车辆数据", "导航", "加速",
    "切换中...",

    /* --- splash --- */
    "智能车辆系统", "OBD  |  NAV  |  传感器",

    /* --- clock --- */
    "未设置时钟", "在导航模式下连接手机",
    "星期日", "星期一", "星期二", "星期三", "星期四", "星期五", "星期六",
    "1月", "2月", "3月", "4月", "5月", "6月",
    "7月", "8月", "9月", "10月", "11月", "12月",

    /* --- DTC --- */
    "已记录+", "已记录", "待处理",
    "严重", "提示", "警告",
    "扫描中", "删除中", "就绪", "无响应",
    "已清除", "错误", "故障灯亮", "清洁", "故障",
    "正在扫描ECU，请稍候", "正在清除代码...", "ECU 无响应 - 请重试",
    "无法清除：点火开，发动机关",
    "点击 TARA 扫描", "未连接适配器",
    "来自历史  •  扫描 #%u", "未连接",
    "故障灯 %s", "自检 %u/%u", "故障灯 %ld km", "清除后 %ld km",
    "冻结数据（故障时）\n", "转速 %.0f rpm   ", "速度 %.0f %s",
    "冷却液 %.0f%s   ", "负载 %%%.0f   ", "MAP %.0f kPa",
    "\n燃油修正 K %+.0f%%  U %+.0f%%", "%s  •  %s  •  %s%s", "  •  GM/Daewoo",
    "可能原因：%s", "未在表中：组描述", "已在 %u 次扫描中出现，首次 #%u",
    "无已记录故障", "%u 次扫描  •  %u 次清除（最后 #%u）", "%u 次扫描  •  %u 个不同代码",
    "  •  已清除",
    "%u 次  •  #%u%s",
    "清除故障代码？", "点火开，发动机关。\n冻结数据和自检监测器也将重置；请勿在检查前立即清除。",
    "清除故障历史记录？", "设备上的所有故障历史记录将被永久删除，车载代码不受影响。",
    "故障历史", "清除记录", "取消", "删除",
    "关闭", "扫描", "  无已记录故障代码", "删除",

    /* --- navigation --- */
    "直行", "左转", "右转", "偏左",
    "偏右", "U 转弯", "环形交叉路口", "到达",
    "到达", "剩余", "速度", "菜单",
    "手机未连接", "等待 AURA 桥接应用", "无路线",
    "请在手机上启动导航",
    "无连接", "数据过期", "手机已连接", "手机已连接 - 演示",
    "交通", "拥堵", "注意",
    "菜单",
    "OBD 连接关闭中",

    /* --- map / trip --- */
    "全部", "全部", "等待地图",
    "路线", "路线开始后记录", "时长", "平均速度",
    "%u 分钟", "%u 小时 %02u 分钟",

    /* --- roll --- */
    "菜单", "无信号", "精度 ~%.1f %s",
    "手机 GPS", "ECU 速度", "等待 GPS 定位", "等待手机或 OBD",
    "GPS %d 颗卫星",
    "GPS 无效", "%.1f Hz", "%.1f Hz", "OBD %d",
    "俯仰 %.1f°", "正在记录到手机", "手机已连接", "等待手机",
};

static const char *const *const s_tbl[I18N_LANG_COUNT] = { s_en, s_tr, s_zh };

static i18n_lang_t s_lang = I18N_LANG_ZH;
static uint32_t s_epoch;

const char *i18n_lang_name(i18n_lang_t lang)
{
    switch (lang) {
    case I18N_LANG_EN: return "English";
    case I18N_LANG_TR: return "Türkçe";
    case I18N_LANG_ZH: return "中文";
    default:           return "?";
    }
}

const char *i18n_lang_short(i18n_lang_t lang)
{
    switch (lang) {
    case I18N_LANG_EN: return "EN";
    case I18N_LANG_TR: return "TR";
    case I18N_LANG_ZH: return "ZH";
    default:           return "?";
    }
}

i18n_lang_t i18n_get_lang(void)
{
    return s_lang;
}

uint32_t i18n_lang_epoch(void)
{
    return s_epoch;
}

void i18n_set_lang(i18n_lang_t lang)
{
    if (lang == s_lang) {
        return;
    }
    s_lang = lang;
    s_epoch++;
    nvs_handle_t h;
    if (nvs_open(NVS_NS, NVS_READWRITE, &h) == ESP_OK) {
        nvs_set_i16(h, NVS_KEY, (int16_t)lang);
        nvs_commit(h);
        nvs_close(h);
    }
    app_log_info("i18n", "language -> %s", i18n_lang_short(lang));
}

void i18n_init(void)
{
    nvs_handle_t h;
    if (nvs_open(NVS_NS, NVS_READONLY, &h) == ESP_OK) {
        int16_t v;
        if (nvs_get_i16(h, NVS_KEY, &v) == ESP_OK &&
            v >= 0 && v < I18N_LANG_COUNT) {
            s_lang = (i18n_lang_t)v;
        }
        nvs_close(h);
    }
}

const char *i18n_str(enum i18n_key key)
{
    if ((int)key < 0 || (int)key >= I18N_KEY_COUNT) {
        return "?";
    }
    return s_tbl[s_lang][key];
}

int i18n_snprintf(char *buf, size_t size, enum i18n_key key, ...)
{
    va_list ap;
    va_start(ap, key);
    int r = vsnprintf(buf, size, s_tbl[s_lang][key], ap);
    va_end(ap);
    return r;
}
