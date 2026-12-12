#pragma once

#include <stdint.h>
#include <stddef.h>

/*
 * i18n — runtime internationalization for the AURA UI.
 *
 * The firmware shows user-visible text (screen titles, labels, DTC
 * descriptions, clock day/month names, nav maneuvers, ...) in any of three
 * languages. The active language is selected at runtime (Settings tile) and
 * persisted in NVS; "en" is the fallback for anything not yet translated.
 *
 * Strings are passed to lv_label_set_text_* via T(key). Formatted strings
 * go through TF(buf, size, key, ...). Both resolve against the current
 * language on each call, so a runtime language switch takes effect on the
 * next refresh tick without rebuilding the screen trees.
 */

typedef enum {
    I18N_LANG_EN = 0,
    I18N_LANG_TR = 1,
    I18N_LANG_ZH = 2,
    I18N_LANG_COUNT
} i18n_lang_t;

void i18n_init(void);

uint32_t i18n_lang_epoch(void);   /* increments on every language change */

const char *i18n_lang_name(i18n_lang_t lang);   /* "English" / "Türkçe" / "中文" */
const char *i18n_lang_short(i18n_lang_t lang);  /* "EN" / "TR" / "ZH" */
i18n_lang_t i18n_get_lang(void);
void i18n_set_lang(i18n_lang_t lang);          /* persists to NVS */

enum i18n_key {
    /* --- common ------------------------------------------------------ */
    I18N_ON, I18N_OFF, I18N_NO_DATA, I18N_CONNECTED, I18N_LINKING,
    I18N_TAP_RETRY, I18N_TAP_SCAN,
    I18N_ADAPTER_WIFI, I18N_ADAPTER_BLE, I18N_ADAPTER_NONE,
    I18N_STAGE_SCAN, I18N_STAGE_LINK, I18N_STAGE_ELM, I18N_STAGE_PIDS,

    /* --- settings ---------------------------------------------------- */
    I18N_SET_SETTINGS, I18N_SET_UNITS, I18N_SET_LINK, I18N_SET_AUTO,
    I18N_SET_CENTRE, I18N_SET_CLOCK, I18N_SET_PROFILE, I18N_SET_LANGUAGE,
    I18N_SET_RPM, I18N_SET_SPEED,
    I18N_SET_BATTERY_CAL, I18N_SET_RESET, I18N_SET_DONE, I18N_SET_NO_READING,
    I18N_STATE_SCANNING, I18N_STATE_CONNECTING, I18N_STATE_ELM,
    I18N_STATE_PIDS, I18N_STATE_READY, I18N_STATE_ERROR, I18N_STATE_DISCONNECTED,

    /* --- dashboard --------------------------------------------------- */
    I18N_DASH_COOLANT, I18N_DASH_OIL, I18N_DASH_BATTERY,
    I18N_DASH_DTC_BADGE,

    /* --- live data grid --------------------------------------------- */
    I18N_GRID_THROTTLE, I18N_GRID_LOAD, I18N_GRID_INTAKE,
    I18N_GRID_TIMING, I18N_GRID_FUEL,
    I18N_GRID_MAP, I18N_GRID_MAF, I18N_GRID_STFT, I18N_GRID_LTFT,
    I18N_GRID_O2_S1, I18N_GRID_O2_S2,

    /* --- gyroscope --- */
    I18N_GYRO_PARK, I18N_GYRO_START, I18N_GYRO_CLEARED,
    I18N_GYRO_CALIBRATION, I18N_GYRO_CLOSE, I18N_GYRO_DELETE,
    I18N_GYRO_RESET, I18N_GYRO_CALIBRATE,
    I18N_GYRO_MODE_TILT, I18N_GYRO_MODE_G,
    I18N_GYRO_MEASURING,
    I18N_GYRO_DONE, I18N_GYRO_DONE_BTN,
    I18N_GYRO_MOVED, I18N_GYRO_RETRY_BTN,
    I18N_GYRO_SENSOR_NONE, I18N_GYRO_NOT_CAL, I18N_GYRO_HOLDING,
    I18N_GYRO_SPEED_COMP,
    I18N_GYRO_TILT_FMT, I18N_GYRO_PEAK_FMT,
    I18N_GYRO_NAME_L_TILT, I18N_GYRO_NAME_L_G,
    I18N_GYRO_NAME_R_TILT, I18N_GYRO_NAME_R_G,
    /* --- home ---------------------------------------------------------- */
    I18N_HOME_SUB, I18N_HOME_OBD_SUB, I18N_HOME_NAV_SUB, I18N_HOME_ROLL_SUB,
    I18N_SWITCHING,

    /* --- splash -------------------------------------------------------- */
    I18N_SPLASH_TITLE, I18N_SPLASH_SUB,

    /* --- clock ---------------------------------------------------------- */
    I18N_CLOCK_NOT_SET, I18N_CLOCK_HINT,
    I18N_DAY_0, I18N_DAY_1, I18N_DAY_2, I18N_DAY_3, I18N_DAY_4, I18N_DAY_5, I18N_DAY_6,
    I18N_MON_0, I18N_MON_1, I18N_MON_2, I18N_MON_3, I18N_MON_4, I18N_MON_5,
    I18N_MON_6, I18N_MON_7, I18N_MON_8, I18N_MON_9, I18N_MON_10, I18N_MON_11,

    /* --- DTC screen --------------------------------------------------- */
    I18N_DTC_STORED_PLUS, I18N_DTC_STORED, I18N_DTC_PENDING,
    I18N_DTC_CRIT, I18N_DTC_INFO, I18N_DTC_WARN,
    I18N_DTC_SCANNING, I18N_DTC_DELETING, I18N_DTC_READY, I18N_DTC_NO_RESPONSE,
    I18N_DTC_CLEARED, I18N_DTC_ERROR, I18N_DTC_MIL_ON, I18N_DTC_CLEAN, I18N_DTC_FAULT,
    I18N_DTC_ECU_SCANNING, I18N_DTC_DELETING_FMT, I18N_DTC_NO_RESPONSE_FMT,
    I18N_DTC_CANNOT_CLEAR, I18N_DTC_TAP_SCAN, I18N_DTC_NO_ADAPTER,
    I18N_DTC_HIST_FMT, I18N_DTC_NOT_CONNECTED,
    I18N_DTC_MIL_STATUS, I18N_DTC_READY_FMT, I18N_DTC_KM_MIL_FMT, I18N_DTC_KM_CLEAR_FMT,
    I18N_DTC_FROZEN_HDR, I18N_DTC_FROZEN_RPM, I18N_DTC_FROZEN_SPEED,
    I18N_DTC_FROZEN_COOLANT, I18N_DTC_FROZEN_LOAD, I18N_DTC_FROZEN_MAP,
    I18N_DTC_FROZEN_FT, I18N_DTC_DETAIL_FMT, I18N_DTC_DETAIL_OEM,
    I18N_DTC_POSSIBLE_CAUSE, I18N_DTC_GROUP_FALLBACK, I18N_DTC_HISTORY_FMT,
    I18N_DTC_HISTORY_EMPTY, I18N_DTC_HISTORY_FMT2, I18N_DTC_HISTORY_FMT3,
    I18N_DTC_HISTORY_CLEARED, I18N_DTC_HISTORY_HITS,
    I18N_DTC_CONFIRM_CLEAR, I18N_DTC_CONFIRM_CLEAR_BODY,
    I18N_DTC_CONFIRM_ERASE, I18N_DTC_CONFIRM_ERASE_BODY,
    I18N_DTC_HISTORY_TITLE, I18N_DTC_CLEAR_HISTORY, I18N_DTC_CANCEL, I18N_DTC_CLEAR,
    I18N_DTC_CLOSE, I18N_DTC_SCAN_BTN, I18N_DTC_EMPTY, I18N_DTC_CLEAR_BTN,

    /* --- navigation ---------------------------------------------------- */
    I18N_NAV_STRAIGHT, I18N_NAV_LEFT, I18N_NAV_RIGHT, I18N_NAV_SLIGHT_LEFT,
    I18N_NAV_SLIGHT_RIGHT, I18N_NAV_UTURN, I18N_NAV_ROUNDABOUT, I18N_NAV_ARRIVAL,
    I18N_NAV_ETA, I18N_NAV_REMAIN, I18N_NAV_SPEED, I18N_NAV_MENU,
    I18N_NAV_NO_PHONE, I18N_NAV_NO_PHONE_SUB, I18N_NAV_NO_ROUTE, I18N_NAV_NO_ROUTE_SUB,
    I18N_NAV_NO_LINK, I18N_NAV_STALE, I18N_NAV_CONNECTED, I18N_NAV_CONNECTED_DEMO,
    I18N_NAV_TRAFFIC, I18N_NAV_CONGESTED, I18N_NAV_CAUTION,
    I18N_NAV_MENU_LABEL, I18N_NAV_SWITCHING_SUB,

    /* --- navigation: map / trip ---------------------------------------- */
    I18N_MAP_ALL, I18N_MAP_ALL_CAP, I18N_MAP_WAITING,
    I18N_TRIP_TITLE, I18N_TRIP_EMPTY, I18N_TRIP_DURATION, I18N_TRIP_AVG,
    I18N_TRIP_DUR_FMT, I18N_TRIP_DUR_HR_FMT,

    /* --- ROLL ----------------------------------------------------------- */
    I18N_ROLL_MENU, I18N_ROLL_NO_SIGNAL, I18N_ROLL_ACC_FMT,
    I18N_ROLL_PHONE_GPS, I18N_ROLL_ECU_SPEED, I18N_ROLL_GPS_FIX_WAIT,
    I18N_ROLL_PHONE_OR_OBD_WAIT, I18N_ROLL_GPS_SATS,
    I18N_ROLL_GPS_OFF, I18N_ROLL_GPS_FREQ, I18N_ROLL_OBD_FREQ, I18N_ROLL_OBD_SPEED,
    I18N_ROLL_IMU_PITCH, I18N_ROLL_REC_PHONE, I18N_ROLL_REC_LINKED, I18N_ROLL_REC_WAIT,

    I18N_KEY_COUNT
};

#define T(key)  i18n_str(key)
#define TF(buf, size, key, ...)  i18n_snprintf((buf), (size), (key), __VA_ARGS__)

const char *i18n_str(enum i18n_key key);
int i18n_snprintf(char *buf, size_t size, enum i18n_key key, ...);
