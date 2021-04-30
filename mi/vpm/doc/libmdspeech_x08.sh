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

proj_base_dir=~/work_source/projs_src/x08a/vendor/mi/frameworks/av/vpm

cp ./sdk/libmdspeech.so ${proj_base_dir}/libs/lib/mi_x08a/${1}/
cp ./sdk/libiotdcm.so ${proj_base_dir}/libs/lib/mi_x08a/${1}/
cp ./sdk/mdspeech.conf ${proj_base_dir}/config/mi_x08a/${1}/mdspeech/
cp ./sdk/mdspeech.h ${proj_base_dir}/include/

