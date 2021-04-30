#########################################################################
# File Name: libvpm.sh
# Author: xulongqiu
# mail: xulongqiu@xiaomi.com
# Created Time: 2018-10-23 17:27:26
#########################################################################
#!/bin/bash
if [ $# -ne 1 ]; then
    echo "Usage: $0 current|stable"
    exit 0
fi

if [ $1 != "current" ] && [ $1 != "stable" ]; then
    echo "Usage: $0 current|stable"
    exit 0
fi
proj_base_dir=~/work_code/projs_src/lx04/vendor/mi/frameworks/av/vpm
cp ./hobot_speech_sdk/libvpm.so ${proj_base_dir}/libs/lib/mi_lx04/$1/libvpm_hobot.so
rm ${proj_base_dir}/config/mi_lx04/$1/hrsc -rf
cp -r ./hobot_speech_sdk/hrsc ${proj_base_dir}/config/mi_lx04/$1/
