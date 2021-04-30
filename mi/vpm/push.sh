#########################################################################
# File Name: push.sh
# Author: xulongqiu
# mail: xulongqiu@xiaomi.com
# Created Time: 2018-07-30 11:46:09
#########################################################################
#!/bin/bash

adb remount
if [ $# -ge 1 ] && [ $1 = "first" ]; then
    adb shell mkdir -p "/sdcard/vpm/test"
    adb push res/wakeup_asr_test.wav /sdcard/vpm/
    adb push libs/armeabi-v7a/libvpm.so /system/lib/
fi
adb push libs/armeabi-v7a/MiVpm /system/bin

