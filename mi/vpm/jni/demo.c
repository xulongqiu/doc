#include <stdio.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <pthread.h>
#include <android/log.h>
#include "vpm_sdk.h"
#include "audiofile.h"

#define NDEBUG 0
#define LOG_TAG "MiVpmDemo"
#define LOG_DETAIL 1

#ifndef min
#define min(a,b)   (((a) < (b)) ? (a) : (b))
#endif

static const char* g_output_direcotry = "/sdcard/vpm/test";
#define AUDIO_FILE_SIZE (1024 * 1024 * 5) //10M, 5M frames

static bool g_vpm_stoped = true;
static pthread_mutex_t g_vpm_mtx = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_vpm_cond = PTHREAD_COND_INITIALIZER;
#if 1
#define vpm_demo_log(format, ...) do { __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, format, ##__VA_ARGS__); } while(0)
#else
static inline vpm_demo_log(const char* format, ...)
{
    char buffer[1024] = {0};
    va_list args;
    int ret = 0;

    va_start(args, format);
    vsnprintf((char* const)buffer, 1023, format, args);
    va_end(args);
    __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, "%s", buffer);
}
#endif
static uint64_t file_length(FILE* f)
{
    uint64_t len;

    fseek(f, 0, SEEK_END);
    len = ftell(f);
    fseek(f, 0, SEEK_SET);
    return len;
}

static char* file_read_buf(char* fn, int* n)
{
    FILE* file = fopen(fn, "rb");
    char* p = 0;
    int len;

    if (file) {
        len = file_length(file);
        p = (char*) malloc(len + 1);
        len = fread(p, 1, len, file);

        if (n) {
            *n = len;
        }

        fclose(file);
        p[len] = 0;
    }

    return p;
}

static void demo_log_cb(vpm_log_lvl_t lvl, const char* tag, const char* format, ...)
{
    char buffer[1024] = {0};
    va_list args;

    if (lvl > VPM_LOG_LVL_DEBUG) {
        return;
    }

    va_start(args, format);
    vsnprintf(buffer, 1023, format, args);
    va_end(args);
    __android_log_print(ANDROID_LOG_DEBUG, tag, "%s", buffer);
}

static void demo_event_handle(void* cookie, vpm_event_t event)
{
    const char* const msg2str[] = {
        "VPM_EVENT_WAKE_NORMAL",
        "VPM_EVENT_WAKE_ONESHOT",
        "VPM_EVENT_WAIT_ASR_TIMEOUT",
        "VPM_EVENT_VAD_BEGIN",
        "VPM_EVENT_VAD_MID",
        "VPM_EVENT_VAD_END",
    };

    if (event > VPM_EVENT_VAD_END) {
        return;
    }

    vpm_demo_log("cookie=%p, event[%d]=%s\n", cookie, event, msg2str[event]);
}

static void demo_wakeup_data_handle(void* cookie, const vpm_callback_data_t* data, int keyword_index)
{
    static struct wave_file* p_wf = NULL;
    static char* file_name[64] = {0};
    static file_cnt = 0;

    if (NULL == data || data->buffer.size <= 0) {
        vpm_demo_log("%s: error: data =%p, data->buffer.size=%d\n", __FUNCTION__, data, data == 0 ? 0 : data->buffer.size);
        return;
    }

    if (data->type == VPM_CALLBACK_DATA_ALL || data->type == VPM_CALLBACK_DATA_HEADER) {
        if (p_wf == NULL) {
            snprintf(file_name, 63, "%s/wakeup_%d.wav", g_output_direcotry, file_cnt++);
            p_wf = create_wav_file(16000, 1, file_name);
        }
    }

    if (p_wf != NULL) {
        write_wav_file(p_wf, data->buffer.raw, data->buffer.size >> 1);
    }

    if (data->type == VPM_CALLBACK_DATA_ALL || data->type == VPM_CALLBACK_DATA_TAIL) {
        if (p_wf != NULL) {
            release_wav_file(p_wf);
            p_wf = NULL;
        }
    }

#if LOG_DETAIL
    vpm_demo_log("%s: cookie=%p, data.size=%d, data.type=%d, data.score=%f, data.timestamp=%llu keyword_index=%d\n",
                 __FUNCTION__, cookie, data->buffer.size, data->type, data->score, data->buffer.start_time, keyword_index);
#endif
}

static void demo_asr_data_handle(void* cookie, const vpm_callback_data_t* data)
{
    static struct wave_file* p_wf = NULL;
    static char* file_name[64] = {0};
    static file_cnt = 0;

    if (NULL == data || data->buffer.size <= 0) {
        vpm_demo_log("%s: error: data =%p, data->buffer.size=%d\n", __FUNCTION__, data, data == 0 ? 0 : data->buffer.size);
        return;
    }

    if (data->type == VPM_CALLBACK_DATA_ALL || data->type == VPM_CALLBACK_DATA_HEADER) {
        if (p_wf == NULL) {
            snprintf(file_name, 63, "%s/asr_%d.wav", g_output_direcotry, file_cnt++);
            p_wf = create_wav_file(16000, 1, file_name);
        }
    }

    if (p_wf != NULL) {
        write_wav_file(p_wf, data->buffer.raw, data->buffer.size >> 1);
    }

    if (data->type == VPM_CALLBACK_DATA_ALL || data->type == VPM_CALLBACK_DATA_TAIL) {
        if (p_wf != NULL) {
            release_wav_file(p_wf);
            p_wf = NULL;
        }
    }

#if LOG_DETAIL
    vpm_demo_log("%s: cookie=%p, data.size=%d, data.type=%d, data.timestamp=%llu\n",
                 __FUNCTION__, cookie, data->buffer.size, data->type, data->buffer.start_time);
#endif
}

static void demo_voip_data_handle(void* cookie, const vpm_callback_data_t* data)
{
    if (NULL == data || data->buffer.size <= 0) {
        vpm_demo_log("%s: error: data =%p, data->buffer.size=%d\n", __FUNCTION__, data, data == 0 ? 0 : data->buffer.size);
        return;
    }

    vpm_demo_log("%s: cookie=%p, data.size=%d, data.type=%d, data.timestamp=%lld",
                 __FUNCTION__, cookie, data->buffer.size, data->type, data->buffer.start_time);

}

static struct wave_file* processed_p_wf = NULL;
static void demo_processed_data_handle(void* cookie, const vpm_callback_data_t* data)
{
    char* file_name[64] = {0};
    static file_cnt = 0;

    if (NULL == data || data->buffer.size == 0) {
        vpm_demo_log("%s: error: data=NULL\n", __FUNCTION__);
        return;
    }

    if (processed_p_wf == NULL) {
        snprintf(file_name, 63, "%s/processed_%d.wav", g_output_direcotry, file_cnt++);
        processed_p_wf = create_wav_file(16000, 1, file_name);
    }

    if (processed_p_wf != NULL) {
        write_wav_file(processed_p_wf, data->buffer.raw, data->buffer.size >> 1);
    }

#if LOG_DETAIL
    vpm_demo_log("%s: cookie=%p, data.size=%d, data.type=%d, data.timestamp=%llu\n",
                 __FUNCTION__, cookie, data->buffer.size, data->type, data->buffer.start_time);
#endif
}

static int setStatus(vpm_status_t st)
{
    vpm_set_status(st);
    return 0;
}

static int setParas(int type, int value)
{
    vpm_paras_t para;
    para.type = (vpm_paras_type_t)type;
    para.value = (void*)&value;
    return vpm_set_paras(&para);
}


static int singintCnt = 0;
static void _sigint_handler(int sig)
{
    singintCnt = sig;
    vpm_demo_log("user interrupt, singintCnt =%d\n", singintCnt);
}


static void* sendDataThread(void* arg)
{
    vpm_audio_buffer_t input;
    int len;
    int step, pos, n;
    struct WavFile* wav_file;
    char file_name[64] = {0};

    const char* fn = (char*)arg;
    const char* const data = file_read_buf(fn, &len);

    if (!data) {
        vpm_demo_log("data read fail\n");
    }

    pos = 44;
    step = 32 * 20 * 3; //20ms
    
    snprintf(file_name, 63, "%s/vpm_process_before.wav", g_output_direcotry);
    wav_file = create_wav_file(16000, 3, file_name);
    while (singintCnt == 0) {
        if (g_vpm_stoped) {
            vpm_demo_log("sendDataThread, stop ...\n");
            pthread_mutex_lock(&g_vpm_mtx);
            pthread_cond_wait(&g_vpm_cond, &g_vpm_mtx);
            pthread_mutex_unlock(&g_vpm_mtx);
            vpm_demo_log("sendDataThread, start ...\n");
        }

        n = min(step, len - pos);
        input.raw = (void*)(data + pos);
        input.size = n;
        vpm_process(&input);
        pos += n;
        if(wav_file) {
            write_wav_file(wav_file, input.raw, input.size / 6);
        }
        if (pos >= len) {
            pos = 44;
            if(wav_file) {
                release_wav_file(wav_file);
                wav_file = NULL;
            }
            printf("exhaust all the data, exit sendDataThread, pls. exit test program\n");
            break;
        }

        usleep(20 * 1000);
    }

    free(data);
}

int main(int argc, char* argv[])
{
    vpm_effect_config_t vpm_cfg;
    pthread_t tid;
    char cmd[64], str1[64], str2[64];

    if (argc < 3) {
        vpm_demo_log("Usage: %s config_file in_wav_file [out_wav_file]\n", argv[0]);
        return 0;
    }

    if (access(argv[1], F_OK) != 0) {
        vpm_demo_log("config file: %s, no access permission or doesn't exist\n", argv[1]);
        return 0;
    }

    if (access(argv[2], F_OK) != 0) {
        vpm_demo_log("input wav file: %s, no access permission or doesn't exist\n", argv[2]);
        return 0;
    }

    if (argc > 3 && access(argv[3], F_OK) == 0) {
        if (access(argv[3], F_OK) != 0) {
            vpm_demo_log("output wav directory: %s, no access permission or doesn't exist\n", argv[3]);
            return 0;
        } else {
            g_output_direcotry = argv[3];
        }
    }

    vpm_cfg.inputCfg.samplingRate = 16000;
    vpm_cfg.inputCfg.channels = 3;
    vpm_cfg.inputCfg.format = VPM_AUDIO_FORMAT_PCM_16_BIT;
    vpm_cfg.outputCfg.samplingRate = 16000;
    vpm_cfg.outputCfg.channels = 1;
    vpm_cfg.outputCfg.format = VPM_AUDIO_FORMAT_PCM_16_BIT;
    /*
     * ref_ch_index 从0开始 2代表的是第三声道
     */
    vpm_cfg.ref_ch_index = 2;
    vpm_cfg.wakeup_prefix = 200;
    vpm_cfg.wakeup_suffix = 200;
    vpm_cfg.wait_asr_timeout = 3000;
    /*
     * vad_timeout 推荐值 400ms
     */
    vpm_cfg.vad_timeout = 400;
    vpm_cfg.vad_switch = 1;
    vpm_cfg.wakeup_data_switch = 1;
    vpm_cfg.processed_data_switch = 0;
    /*
     * taget_score 目前未生效，待下一版本提交
     */
    vpm_cfg.target_score = 0.3;
    vpm_cfg.effect_mode = VPM_EFFECT_MODE_ASR;
    vpm_cfg.cfg_file_path = argv[1];
    vpm_cfg.priv = (void*)&vpm_cfg;
    vpm_demo_log("cookie=%p\n", vpm_cfg.priv);
    vpm_cfg.log_callback = demo_log_cb;
    vpm_cfg.event_callback = demo_event_handle;
    vpm_cfg.wakeup_data_callback = demo_wakeup_data_handle;
    vpm_cfg.asr_data_callback = demo_asr_data_handle;
    vpm_cfg.voip_data_callback = demo_voip_data_handle;
    vpm_cfg.voip_data_callback = demo_processed_data_handle;

    vpm_demo_log("\nstart init ....\n");

    if (0 != vpm_init((const vpm_effect_config_t*)&vpm_cfg)) {
        exit(1);
    }

    vpm_demo_log("\nend init ...., version=%s\n", vpm_get_version_info());
    pthread_create(&tid, NULL, sendDataThread, (void*)argv[2]);

    signal(SIGINT, _sigint_handler);

    do {
        memset(cmd, 0, sizeof(cmd));
        fprintf(stderr, "cmd=start|stop|wakeup|unwakeup|disvad|envad|diswuw|enwuw|pause|resume|asrtimeout,ms|vadtimeout,ms|exit\n");
        scanf("%s", cmd);
        fprintf(stderr, "cmd:%s\n", cmd);

        if (strcmp(cmd, "start") == 0) {
            pthread_mutex_lock(&g_vpm_mtx);
            vpm_start();
            g_vpm_stoped = false;
            pthread_cond_signal(&g_vpm_cond);
            pthread_mutex_unlock(&g_vpm_mtx);
        } else if (strcmp((const char*)cmd, "stop") == 0) {
            pthread_mutex_unlock(&g_vpm_mtx);
            vpm_stop();
            g_vpm_stoped = true;
            pthread_mutex_unlock(&g_vpm_mtx);
        } else if (strcmp((const char*)cmd, "wakeup") == 0) {
            setStatus(VPM_STATUS_WAKEUP);
        } else if (strcmp((const char*)cmd, "unwakeup") == 0) {
            setStatus(VPM_STATUS_UNWAKEUP);
        } else if (strcmp((const char*)cmd, "disvad") == 0) {
            vpm_stop();
            setParas(VPM_PARAS_TYPE_VAD_SWITCH, 0);
            vpm_start();
        } else if (strcmp((const char*)cmd, "envad") == 0) {
            vpm_stop();
            setParas(VPM_PARAS_TYPE_VAD_SWITCH, 1);
            vpm_start();
        } else if (strcmp((const char*)cmd, "diswuw") == 0) {
            setParas(VPM_PARAS_TYPE_WAKEUP_DATA_SWITCH, 0);
        } else if (strcmp((const char*)cmd, "enWuw") == 0) {
            setParas(VPM_PARAS_TYPE_WAKEUP_DATA_SWITCH, 1);
        } else if (strcmp((const char*)cmd, "pause") == 0) {
            setStatus(VPM_STATUS_ASR_PAUSE);
        } else if (strcmp((const char*)cmd, "resume") == 0) {
            setStatus(VPM_STATUS_ASR_RESUME);
        } else if (strcmp((const char*)cmd, "exit") == 0) {
            singintCnt = 5;
            break;
        } else {
            sscanf(cmd, "%[^,],%[^,]", str1, str2);
            fprintf(stderr, "str1:%s, str2:%s\n", str1, str2);

            if (strcmp((const char*)str1, "asrtimeout") == 0) {
                setParas(VPM_PARAS_TYPE_WAIT_ASR_TIMEOUT, atoi(str2));
            } else if (strcmp((const char*)str1, "vadtimeout") == 0) {
                setParas(VPM_PARAS_TYPE_VAD_TIMEOUT, atoi(str2));
            }
        }
    } while (singintCnt == 0);

    /*
     * 阻塞接口，当所有数据处理完成后vpm_stop才会返回
     */
    vpm_stop();
    pthread_join(tid, NULL);
    vpm_release();

    if (processed_p_wf != NULL) {
        release_wav_file(processed_p_wf);
    }

    return 0;
}
