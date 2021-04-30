/* 
 * Copyright (c) 2018 xiaomi.
 * 
 * Unpublished copyright. All rights reserved. This material contains
 * proprietary information that should be used or copied only within
 * xiaomi, except with written permission of xiaomi.
 * 
 * @file:    vpm_sdk.c
 * @brief:   implement of voice preprocess module 
 * @author:  xulongqiu@xiaomi.com
 * @version: 1.0
 * @date:    2018-06-08 10:30:54
 */
#define LOG_NDEBUG 0
#define LOG_TAG "VpmSdk"

#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<string.h>
#include<pthread.h>
#include<stdarg.h>
#include<sys/time.h>
#include<sys/signal.h>
#include<unistd.h>
#include "vpm_sdk.h"

unsigned long g_vpm_audio_size = 0;
const vpm_effect_config_t* g_cfg;

#define vpm_log(lvl, fmt, ...) \
    do { \
        if (g_cfg && g_cfg->log_callback) { \
            g_cfg->log_callback(lvl, LOG_TAG, fmt, ##__VA_ARGS__); \
        } \
    }while(0)

/**
 * @brief: vpm_thread 
 *
 * @param arg
 *
 * @return 
 */
void* vpm_thread(void* arg)
{
    int ret = 0;
    pthread_t tid = pthread_self();
    vpm_effect_config_t* cfg = (vpm_effect_config_t*)arg;
    int pkg_cnt = 0;
    vpm_callback_data_t cb_data;
    struct timeval tv;
    struct timezone tz;

    memset(&cb_data, 0, sizeof(vpm_callback_data_t));

    if (!cfg) {
        return (void*)0;
    }

    vpm_log(VPM_LOG_LVL_DEBUG, "Thread vpm_thread(%lu) start run\n", tid);

    while (1) {
        //send wakeup data
        if (g_vpm_audio_size / 1000 != pkg_cnt) {
            vpm_log(VPM_LOG_LVL_DEBUG, "g_vpm_audio_size=%lu, pkg_cnt=%d\n", g_vpm_audio_size, pkg_cnt);

            if (cfg->event_callback) {
                cfg->event_callback((void*)cfg, VPM_EVENT_WAKE_ONESHOT);
            }

            if (cfg->wakeup_data_callback) {
                gettimeofday(&tv, &tz);
                cb_data.type = VPM_CALLBACK_DATA_ALL;
                cb_data.score = 0.97;
                cb_data.buffer.size = 1000;
                cb_data.buffer.start_time = tv.tv_sec * 1000LL + tv.tv_usec / 1000;
                cb_data.buffer.raw = malloc(cb_data.buffer.size);

                if (cb_data.buffer.raw) {
                    cfg->wakeup_data_callback((void*)cfg, &cb_data, 0);
                    free(cb_data.buffer.raw);
                    cb_data.buffer.raw = NULL;
                }
            }

            pkg_cnt = g_vpm_audio_size / 1000L;

            //send asr data
            if ((pkg_cnt % 3) == 0) {
                if (cfg->event_callback) {
                    cfg->event_callback((void*)cfg, VPM_EVENT_VAD_BEGIN);
                }

                if (cfg->asr_data_callback) {
                    gettimeofday(&tv, &tz);
                    cb_data.type = VPM_CALLBACK_DATA_ALL;
                    cb_data.score = 0;
                    cb_data.buffer.size = 3000;
                    cb_data.buffer.start_time = tv.tv_sec * 1000LL + tv.tv_usec / 1000;
                    cb_data.buffer.raw = malloc(cb_data.buffer.size);

                    if (cb_data.buffer.raw) {
                        cfg->asr_data_callback((void*)cfg, &cb_data);
                        free(cb_data.buffer.raw);
                        cb_data.buffer.raw = NULL;
                    }
                }
            }
        }
        sleep(10);
    }

    vpm_log(VPM_LOG_LVL_DEBUG, "Thread vpm_thread(%lu) exit\n", tid);
    return (void*)0;
}

int vpm_init(const vpm_effect_config_t* config)
{
    int ret = 0;
    pthread_t tid_vpm;

    if (NULL == config) {
        return -1;
    }

    g_cfg = config;
    ret = pthread_create(&tid_vpm, NULL, vpm_thread, (void*)config);

    if (ret) {
        vpm_log(VPM_LOG_LVL_DEBUG, "pthead_create tid_vpm error=%d\n", ret);
        return -1;
    }

    vpm_log(VPM_LOG_LVL_DEBUG, "vpm_init: config=%p\n", config);
    return 0;
}

int vpm_start()
{
    vpm_log(VPM_LOG_LVL_DEBUG, "vpm_start\n");
    return 0;
}

int vpm_stop()
{
    vpm_log(VPM_LOG_LVL_DEBUG, "vpm_stop\n");
    return 0;
}

int vpm_release()
{
    vpm_log(VPM_LOG_LVL_DEBUG, "vpm_release\n");
    return 0;
}

void vpm_set_status(vpm_status_t st)
{
    if (st != VPM_STATUS_WAKEUP && st != VPM_STATUS_UNWAKEUP) {
        vpm_log(VPM_LOG_LVL_DEBUG, " vpm_set_status: error, st=%d\n", st);
    }

    vpm_log(VPM_LOG_LVL_DEBUG, "vpm_set_status\n");
}

vpm_status_t vpm_get_status(void) 
{
    vpm_log(VPM_LOG_LVL_DEBUG, "vpm_get_status\n");

    return VPM_STATUS_UNWAKEUP;    
}

void vpm_process(vpm_audio_buffer_t* input)
{
    if (NULL == input) {
        return;
    }

    g_vpm_audio_size += input->size;
    vpm_log(VPM_LOG_LVL_DEBUG, " vpm_process, size=%lu, timestamp=%llu\n", input->size, input->start_time);
    
    return;
}

int vpm_set_paras(const vpm_paras_t* para)
{
    if(!para) {
        return -1;
    }
    vpm_log(VPM_LOG_LVL_DEBUG, " vpm_set_paras.type=%d, value=%d\n", para->type, para->value);
    return 0;
}

void vpm_get_paras(vpm_paras_type_t type, void* value)
{
    int val = 5;

    *(int*)value = val;
    vpm_log(VPM_LOG_LVL_DEBUG, "vpm_get_paras: type = %d, value= %d\n", type, *(int*)value);
}

const char* vpm_get_version_info(void) 
{
    return "xiaomi.vpm.sdk.demo.1.2.20180713";
}
