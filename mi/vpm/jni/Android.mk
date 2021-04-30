LOCAL_PATH:= $(call my-dir)
TARGET_PLATFORM := android-27
TARGET_ARCH_ABI := armeabi-v7a

include $(CLEAR_VARS)
LOCAL_SRC_FILES:= \
	vpm_sdk.c 

LOCAL_LDLIBS := \
	-llog		\

LOCAL_C_INCLUDES :=

LOCAL_MODULE_TAGS := optional
LOCAL_MODULE := vpm
LOCAL_MODULE_FILENAME := libvpm
include $(BUILD_SHARED_LIBRARY)

#include $(CLEAR_VARS)
#LOCAL_SRC_FILES:= \
	libs/libvpm.so 

#LOCAL_MODULE_TAGS := optional
#LOCAL_MODULE := vpm
#LOCAL_MODULE_FILENAME := libvpm
#include $(PREBUILT_SHARED_LIBRARY)



include $(CLEAR_VARS)

ifeq ($(MI_AUDIO_SUPPORT),yes)
  LOCAL_CFLAGS += -DMI_AUDIO_SUPPORT
endif

LOCAL_SRC_FILES:= \
	demo.c  \
	audiofile.c 

#LOCAL_LDFLAGS:= \
	-L ./

LOCAL_LDLIBS := \
	-llog		\

LOCAL_STATIC_LIBRARIES := \


LOCAL_SHARED_LIBRARIES := \
	libvpm \

LOCAL_MODULE := MiVpm

LOCAL_C_INCLUDES :=  $(LOCAL_PATH)/include

include $(BUILD_EXECUTABLE)

