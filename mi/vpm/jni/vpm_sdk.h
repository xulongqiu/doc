/*
 * Copyright (c) 2018 xiaomi.
 *
 * Unpublished copyright. All rights reserved. This material contains
 * proprietary information that should be used or copied only within
 * xiaomi, except with written permission of xiaomi.
 *
 * @file:    vpm_sdk.h
 * @brief:   definition of voice preprocess module
 * @author:  xulongqiu@xiaomi.com
 * @version: 1.4
 * @date:    2018-06-15 13:01:58
 */

#ifndef __VPM_SDK_H__
#define __VPM_SDK_H__

#if defined(__cplusplus)
extern "C"
{
#endif
#define VPM_SDK_VERSION 3

typedef unsigned long long vpm_time_stamp_t;

typedef enum {
    VPM_LOG_LVL_ERROR = 0,
    VPM_LOG_LVL_WARNING,
    VPM_LOG_LVL_INFO,
    VPM_LOG_LVL_DEBUG,
    VPM_LOG_LVL_TRACE,

    VPM_LOG_LVL_MAX
} vpm_log_lvl_t;

typedef enum {
    VPM_AUDIO_FORMAT_PCM_16_BIT = 0,
    VPM_AUDIO_FORMAT_PCM_8_BIT,
    VPM_AUDIO_FORMAT_PCM_24_BIT,
    VPM_AUDIO_FORMAT_PCM_32_BIT,
} vpm_audio_format_t;

typedef enum {
    VPM_EVENT_WAKE_NORMAL = 0,
    VPM_EVENT_WAKE_ONESHOT,
    VPM_EVENT_WAIT_ASR_TIMEOUT,
    VPM_EVENT_VAD_BEGIN,
    VPM_EVENT_VAD_MID,
    VPM_EVENT_VAD_END,
    VPM_EVENT_WAKE_SUSPECT,
} vpm_event_t;

typedef enum {
    VPM_STATUS_WAKEUP = 0,
    VPM_STATUS_UNWAKEUP,
    VPM_STATUS_ASR_PAUSE,
    VPM_STATUS_ASR_RESUME,

} vpm_status_t;

typedef enum {
    /**
    * @brief: just channel mix & resample
    */
    VPM_EFFECT_MODE_NONE = 0,
    /**
    * @brief: voice recognition
    */
    VPM_EFFECT_MODE_ASR,
    VPM_EFFECT_MODE_VOIP,
} vpm_effect_mode_t;

typedef enum {
    VPM_PARAS_TYPE_EFFECT_MODE = 0,
    VPM_PARAS_TYPE_WAIT_ASR_TIMEOUT,
    VPM_PARAS_TYPE_VAD_TIMEOUT,
    VPM_PARAS_TYPE_WAKEUP_DATA_SWITCH, //0 disable, 1 enable
    VPM_PARAS_TYPE_VAD_SWITCH, //0 disable, 1 enable
    VPM_PARAS_TYPE_PROCESSED_DATA_SWITCH, //0, disable, 1 enable
    VPM_PARAS_TYPE_VOIP_DATA_SWITCH, //0, disable, 1 enable
    VPM_PARAS_TYPE_ONESHOT_SWITCH, //0, disable, 1 enable
    VPM_PARAS_TYPE_ASR_LENGTH,   //length of asr
    VPM_PARAS_TYPE_WAKEUP_SENSIBILITY, // 0.0 - 1.0
    VPM_PARAS_TYPE_VOICE_WAKEUP_SWITCH, //0 disable, 1 enable
    VPM_PARAS_TYPE_DIALOG_MODE_SWITCH, //1 dialog mode
    VPM_PARAS_TYPE_MAX,
} vpm_paras_type_t;

typedef enum {
    VPM_CALLBACK_DATA_ALL = 0,
    VPM_CALLBACK_DATA_HEADER,
    VPM_CALLBACK_DATA_MIDDLE,
    VPM_CALLBACK_DATA_TAIL
} vpm_callback_data_type_t;

typedef struct paras_data_s {
    vpm_paras_type_t type;
    void* value;
} vpm_paras_t;

/**
 * @brief: specifies the input or output audio format to be used by the effect module
 */
typedef struct {
    unsigned int        samplingRate;
    unsigned int        channels;
    vpm_audio_format_t  format;
} vpm_audio_config_t;

typedef struct {
    /**
    * @brief: number of bytes in buffer
    */
    unsigned int size;
    /**
    * @brief: ms, timestamp of first frame
    */
    vpm_time_stamp_t start_time;
    union {
        /**
        * @brief: raw pointer to start of buffer, get buffer by vpm_get_buffer
        */
        void*            raw;
        unsigned int*    s32;
        unsigned short*  s16;
        unsigned char*   u8;
    };
} vpm_audio_buffer_t;

typedef struct callback_data_s {
    vpm_callback_data_type_t type;
    vpm_audio_buffer_t buffer;
    float angle;

    /**
    * @brief: just for wakeup, the score of wakup
    */
    float score;
} vpm_callback_data_t;

/**
 * @brief: is used to configure audio parameters and callback functions.
 */
typedef struct {

    /**
     * @brief : input auido format
     */
    vpm_audio_config_t   inputCfg;
    /**
     * @brief : target output format
     */
    vpm_audio_config_t   outputCfg;
    /**
     * @brief : channel index of reference
     */
    unsigned char ref_ch_index;
    /**
     * @brief : ms, pcm data before wakeup word
     */
    unsigned int  wakeup_prefix;
    /**
     * @brief : ms, pcm data after wakeup word
     */
    unsigned int  wakeup_suffix;
    /**
    * @brief : ms, how much time for waitting asr data after wakeup
    */
    unsigned int wait_asr_timeout;
    /**
     * @brief : ms, threshold time for judgment of vad end
     */
    unsigned int vad_timeout;
    /**
     * @brief : voice active detect switch, 0 disable, 1 enable
     */
    unsigned int vad_switch;
    /**
     * @brief : 0: do not send wakeup data to user, 1: send
     */
    unsigned int wakeup_data_switch;
    /**
     * @brief : 0: do not send processed data to user, 1: send
     */
    unsigned int processed_data_switch;
    /**
      * @brief : 0.0 ~ 1.0, do not send wakeup event when score < target_score
      */
    float target_score;
    /**
     * @brief : work mode, see vpm_effect_mode_t
     */
    vpm_effect_mode_t effect_mode;
    /**
     * @brief : config file path if needed, e.g., "/vendor/etc/vpm_cfg.cfg"
     */
    const char* cfg_file_path;
    /**
     * @brief : private data pointer
     */
    void* priv;

    /**
    * @brief log callback
    */
    void (*log_callback)(vpm_log_lvl_t lvl, const char* tag, const char* format, ...);

    /**
     * @brief notify user when a new event happen
     * @param cookie, vpm_effect_config_t->priv
     * @param event, see vpm_event_t
     */
    void (*event_callback)(const void* cookie, vpm_event_t event);
    /**
     * @brief send the wake up data to user
     * @param cookie, vpm_effect_config_t->priv
     * @param data, see vpm_callback_data_t
     * @param keyword_index: wakeup keyword index, ignore if just support one keyword
     */
    void (*wakeup_data_callback)(const void* cookie, const vpm_callback_data_t* data, const int keyword_index);
    /**
     * @brief asr data callback handler
     * @param cookie, vpm_effect_config_t->priv
     * @param data, see vpm_callback_data_t
     */
    void (*asr_data_callback)(const void* cookie, const vpm_callback_data_t* data);
    /**
     * @brief voip data callback handler
     * @param cookie, vpm_effect_config_t->priv
     * @param data, see vpm_callback_data_t
     */
    void (*voip_data_callback)(const void* cookie, const vpm_callback_data_t* data);
    /**
     * @brief send processed data to user
     * @param cookie, vpm_effect_config_t->priv
     * @param data, see vpm_callback_data_t
     */
    void (*processed_data_callback)(const void* cookie, const vpm_callback_data_t* data);
} vpm_effect_config_t;


/**
 * @brief Initialize voice preprocess module
 * @param config: see vpm_effect_config_t
 * @return 0 if successful, error code otherwise
 */
int vpm_init(const vpm_effect_config_t* config);

/**
 * @brief Start voice preprocess module
 * @return 0 if successful, error code otherwise
 */
int vpm_start();

/**
 * @brief Stop voice preprocess module
 * @return 0 if successful, error code otherwise
 */
int vpm_stop();

/**
 * @brief Release the sources of voice preprocess module
 * @return 0 if successful, error code otherwise
 */
int vpm_release();

/**
 * @brief set status, e.g., user cancle the wakeup
 * @param st: see vpm_status_t
 */
void vpm_set_status(vpm_status_t st);

/**
 * @brief get vpm status
 * @return see vpm_status_t
 */
vpm_status_t vpm_get_status(void);

/**
 * @brief send the record data to voice process module
 * @param input: record data buffer
 */
void vpm_process(vpm_audio_buffer_t* input);

/**
 * @brief set parameters
 * @param para: see vpm_paras_t
 * @return 0 if successfull, error code otherwise
 */
int vpm_set_paras(const vpm_paras_t* para);

/**
 * @brief get parameters
 * @param type: see vpm_paras_type_t
 * @param value:
 */
void vpm_get_paras(vpm_paras_type_t type, void* value);
#if VPM_SDK_VERSION > 1
/**
 * @brief get vpm sdk version index_sequence_for
 * @return: string of version info which contains factory info and version info, size < 128
 */
const char* vpm_get_version_info(void);
#endif
#if defined(__cplusplus)
}
#endif

#endif /*__VPM_SDK_H__*/

