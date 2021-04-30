shell=bash
pwd=$(shell pwd)

############### compile section ###############
NDK_HOME=~/tools/android-ndk-r17b
TOOLCHAINS=$(NDK_HOME)/toolchains/arm-linux-androideabi-4.9/prebuilt/linux-x86_64
PLATFORM=${NDK_HOME}/platforms/android-26/arch-arm
CXX_STL=$(NDK_HOME)/sources/cxx-stl/gnu-libstdc++
ANDROID_LIB=$(NDK_HOME)/sources/android

CC=${TOOLCHAINS}/bin/arm-linux-androideabi-gcc
CXX=${TOOLCHAINS}/bin/arm-linux-androideabi-g++
AS=${TOOLCHAINS}/bin/arm-linux-androideabi-as
AR=${TOOLCHAINS}/bin/arm-linux-androideabi-ar
STRIP=$(TOOLCHAINS)/bin/arm-linux-androideabi-strip


ANDROID_INC= -I $(CXX_STL)/4.9/include -I ${NDK_HOME}/sysroot/usr/include -I ${NDK_HOME}/sysroot/usr/include/arm-linux-androideabi 
INC =  -I . ${ANDROID_INC} -I ../include

CFLAGS +=--sysroot=${PLATFORM} $(INC) -O3 -pie -fPIE
NDK_LFLAGS=-L $(NDK_HOME)/sources/cxx-stl/gnu-libstdc++/4.9/libs/armeabi-v7a
NDK_LFLAGS += -L ~/tools/android-ndk-r17b/platforms/android-26/arch-arm/usr/lib
LFLAGS=--sysroot=${PLATFORM} ${NDK_LFLAGS} -L ../libs/armeabi-v7a -lvpm 

all:
	$(shell ln -s  ${PLATFORM}/usr/lib/crtend_android.o  crtend_android.o)
	$(shell ln -s  ${PLATFORM}/usr/lib/crtbegin_dynamic.o crtbegin_dynamic.o)
	$(CC) $(CFLAGS) -o MiVpmDemo demo.c audiofile.c $(LFLAGS)
	rm crtend_android.o crtbegin_dynamic.o
clean:
	-rm *.o
	-rm a.out MiVpmDemo


